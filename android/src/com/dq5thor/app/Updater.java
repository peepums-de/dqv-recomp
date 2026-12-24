package com.dq5thor.app;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.TextView;
import android.widget.Toast;
import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.net.URLConnection;
import java.security.MessageDigest;
import java.util.Locale;
import org.json.JSONArray;
import org.json.JSONObject;

/**
 * Updates from the port's GitHub releases (as Dragon Quest Monsters
 * Recompiled's; the Windows build's: pc/host/update.cpp). At launch the
 * latest release is looked up, at most once every 6 hours, and offered when
 * it is newer than this app; Settings > General > Check for updates asks at
 * once. "Later" puts that version off until a newer one comes. The APK
 * downloads to the cache and is checked (its size, the SHA-256 GitHub lists,
 * that it is this app); then the system installer opens it, after Android's
 * "Install unknown apps" setting when that is still off. Android itself
 * refuses an APK not signed with this app's key.
 *
 * Test builds do not update themselves, unless files/update.txt holds the
 * address to ask (a test). No lambdas here: runtime/build_android.sh's dexer.
 */
final class Updater {
    private Updater() {}

    private static final String TAG = "DQV";
    private static final String LATEST = "https://api.github.com/repos/peepums-de/dqv-recomp/releases/latest";
    private static final String DOWNLOADS = "https://github.com/peepums-de/dqv-recomp/releases/download/";
    private static final long EVERY_MS = 6L * 60 * 60 * 1000;
    private static final long MAX_BYTES = 256L << 20;  // (a release is about 2 MB)
    private static final String PREFS = "updates", LAST_CHECK = "last_check", SKIPPED = "skipped";
    private static final int NOTE_LINES = 8, NOTE_CHARS = 140;

    private static final Handler main = new Handler(Looper.getMainLooper());
    // on the main thread only:
    private static boolean busy;             // a check or a download is running
    private static File ready;               // downloaded and checked, to be installed
    private static String readyVersion = "";
    private static boolean askedPermission;  // Android's "Install unknown apps" setting is open

    private static final class Release {
        String version = "", notes = "", url = "", sha256 = "";
        long size;
    }

    private interface Found { void on(Release r); }  // null: the check failed

    // ---------------------------------------------------------------- the parts

    /** Versions compared part by part as numbers ("v0.1.2"): is a newer than b? */
    static boolean newer(String a, String b) {
        int[] x = parts(a), y = parts(b);
        for (int i = 0; i < 3; i++) if (x[i] != y[i]) return x[i] > y[i];
        return false;
    }

    private static int[] parts(String v) {
        int[] p = new int[3];
        String[] s = plain(v).split("\\.");
        for (int i = 0; i < 3 && i < s.length; i++)
            for (int j = 0; j < s[i].length() && Character.isDigit(s[i].charAt(j)) && p[i] < 100000000; j++)
                p[i] = p[i] * 10 + (s[i].charAt(j) - '0');
        return p;
    }

    private static String plain(String tag) {
        return tag.startsWith("v") || tag.startsWith("V") ? tag.substring(1) : tag;
    }

    private static Release parse(String json) throws Exception {
        JSONObject o = new JSONObject(json);
        Release r = new Release();
        r.version = plain(o.getString("tag_name"));
        r.notes = o.isNull("body") ? "" : notes(o.optString("body", ""));
        JSONArray assets = o.optJSONArray("assets");
        for (int i = 0; assets != null && i < assets.length(); i++) {
            JSONObject a = assets.getJSONObject(i);
            if (!a.optString("name", "").toLowerCase(Locale.ROOT).endsWith(".apk")) continue;
            r.url = a.optString("browser_download_url", "");
            r.size = a.optLong("size", 0);
            String digest = a.optString("digest", "");
            if (digest.startsWith("sha256:")) r.sha256 = digest.substring(7);
            break;
        }
        return r;
    }

    /** The release's notes cut to a few plain lines (markdown's marks taken off) */
    private static String notes(String body) {
        StringBuilder s = new StringBuilder();
        int n = 0;
        for (String l : body.split("\n")) {
            l = l.trim();
            while (l.startsWith("#")) l = l.substring(1).trim();
            if (l.isEmpty()) continue;
            if (n++ == NOTE_LINES) return s.append("\n...").toString();
            if (l.startsWith("* ")) l = "- " + l.substring(2);
            l = l.replace("*", "").replace("`", "");
            if (l.length() > NOTE_CHARS) l = l.substring(0, NOTE_CHARS - 3) + "...";
            if (s.length() > 0) s.append('\n');
            s.append(l);
        }
        return s.toString();
    }

    private static String mb(long bytes) { return String.format(Locale.ROOT, "%.1f MB", bytes / 1048576.0); }

    private static String current(Context c) {
        try {
            String v = c.getPackageManager().getPackageInfo(c.getPackageName(), 0).versionName;
            return v != null ? v : "0";
        } catch (PackageManager.NameNotFoundException e) {
            return "0";
        }
    }

    private static boolean testBuild() { return MainActivity.nativeVersion().contains("test"); }

    /** files/update.txt's address on a test build, or null */
    private static String testUrl(Context c) {
        if (!testBuild()) return null;
        try (BufferedReader in = new BufferedReader(new FileReader(new File(c.getExternalFilesDir(null), "update.txt")))) {
            String l = in.readLine();
            return l == null || l.trim().isEmpty() ? null : l.trim();
        } catch (IOException e) {
            return null;
        }
    }

    private static boolean enabled(Context c) { return !testBuild() || testUrl(c) != null; }

    private static SharedPreferences prefs(Context c) { return c.getSharedPreferences(PREFS, Context.MODE_PRIVATE); }

    // ---------------------------------------------------------------- checking

    /** At launch: quiet unless there is a newer version not put off */
    static void checkAtLaunch(final Activity a) {
        if (busy || !enabled(a)) return;
        final SharedPreferences p = prefs(a);
        long now = System.currentTimeMillis(), last = p.getLong(LAST_CHECK, 0);
        if (last <= now && now - last < EVERY_MS) return;
        fetch(a, new Found() {
            @Override public void on(Release r) {
                if (r != null && newer(r.version, current(a)) && !r.version.equals(p.getString(SKIPPED, ""))) offer(a, r);
            }
        });
    }

    /** Settings > General > Check for updates */
    static void checkNow(final Activity a) {
        if (!enabled(a)) {
            say(a, "This is a test build: it does not update itself");
        } else if (busy) {
            say(a, "An update check or download is already running");
        } else if (ready != null && ready.isFile()) {
            askInstall(a);
        } else {
            say(a, "Looking for a newer version...");
            fetch(a, new Found() {
                @Override public void on(Release r) {
                    if (r == null) say(a, "Could not look for updates. Is the device online?");
                    else if (!newer(r.version, current(a))) say(a, "You have the latest version (" + current(a) + ")");
                    else offer(a, r);
                }
            });
        }
    }

    private static void say(Context c, String s) { Toast.makeText(c, s, Toast.LENGTH_LONG).show(); }

    private static boolean gone(Activity a) { return a.isFinishing() || a.isDestroyed(); }

    /** The latest release, on a thread of its own; found runs on the main thread */
    private static void fetch(final Activity a, final Found found) {
        busy = true;
        prefs(a).edit().putLong(LAST_CHECK, System.currentTimeMillis()).apply();
        final String test = testUrl(a), agent = agent(a);
        new Thread("update check") {
            @Override public void run() {
                Release r = null;
                try {
                    ByteArrayOutputStream out = new ByteArrayOutputStream();
                    copy(test != null ? test : LATEST, agent, out, 4 << 20, null);
                    r = parse(new String(out.toByteArray(), "UTF-8"));
                    // only from this project's releases, and only with a size and checksum to check it by
                    if ((test == null && !r.url.startsWith(DOWNLOADS)) || r.sha256.length() != 64 || r.size <= 0
                            || r.size > MAX_BYTES) {
                        Log.i(TAG, "update: " + r.version + " has no download for Android");
                        r.version = "0";
                    }
                } catch (Exception e) {
                    r = null;
                    Log.i(TAG, "update: the check failed: " + e);
                }
                final Release got = r;
                main.post(new Runnable() {
                    @Override public void run() {
                        busy = false;
                        Log.i(TAG, "update: this is " + current(a) + ", the latest is " + (got == null ? "unknown" : got.version));
                        if (!gone(a)) found.on(got);
                    }
                });
            }
        }.start();
    }

    private static String agent(Context c) { return "DQVRecompiled/" + current(c); }

    // ---------------------------------------------------------------- the download

    /** A running download: the bytes so far, and the wish to stop */
    private static final class Job {
        volatile long got;
        volatile boolean cancelled;
    }

    private static void copy(String url, String agent, OutputStream out, long limit, Job job) throws IOException {
        URLConnection c = new URL(url).openConnection();
        try {
            c.setConnectTimeout(15000);
            c.setReadTimeout(30000);
            c.setRequestProperty("User-Agent", agent);
            if (c instanceof HttpURLConnection) {  // (a test's may be a file)
                int status = ((HttpURLConnection) c).getResponseCode();
                if (status != 200) throw new IOException("the server answered " + status);
            }
            long got = 0;
            try (InputStream in = c.getInputStream()) {
                byte[] buf = new byte[1 << 16];
                for (int n; (n = in.read(buf)) > 0;) {
                    if (job != null && job.cancelled) throw new IOException("cancelled");
                    if ((got += n) > limit) throw new IOException("it is larger than it should be");
                    out.write(buf, 0, n);
                    if (job != null) job.got = got;
                }
            }
        } finally {
            if (c instanceof HttpURLConnection) ((HttpURLConnection) c).disconnect();
        }
    }

    private static AlertDialog.Builder dialog(Activity a, String title) {
        return new AlertDialog.Builder(a, android.R.style.Theme_DeviceDefault_Dialog_Alert).setTitle(title)
                .setCancelable(false);
    }

    private static void offer(final Activity a, final Release r) {
        String m = "Version " + r.version + " is out. You have " + current(a) + ". Download: " + mb(r.size) + ".";
        if (!r.notes.isEmpty()) m += "\n\n" + r.notes;
        dialog(a, "Update available").setMessage(m)
                .setPositiveButton("Update", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface d, int w) { download(a, r); }
                })
                .setNegativeButton("Later", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface d, int w) {
                        prefs(a).edit().putString(SKIPPED, r.version).apply();
                    }
                }).show();
    }

    private static void download(final Activity a, final Release r) {
        if (busy) return;
        busy = true;
        final Job job = new Job();
        int pad = Math.round(20 * a.getResources().getDisplayMetrics().density);
        LinearLayout box = new LinearLayout(a);
        box.setOrientation(LinearLayout.VERTICAL);
        box.setPadding(pad, pad / 2, pad, 0);
        final ProgressBar bar = new ProgressBar(a, null, android.R.attr.progressBarStyleHorizontal);
        bar.setMax(1000);
        box.addView(bar, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        final TextView text = new TextView(a);
        box.addView(text);
        final AlertDialog d = dialog(a, "Downloading version " + r.version).setView(box)
                .setNegativeButton("Cancel", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface x, int w) { job.cancelled = true; }
                }).show();
        final Runnable progress = new Runnable() {
            @Override public void run() {
                bar.setProgress((int) (job.got * 1000 / r.size));
                text.setText(mb(job.got) + " of " + mb(r.size));
                main.postDelayed(this, 200);
            }
        };
        progress.run();
        final File apk = new File(ApkProvider.dir(a), "dqv-" + r.version.replaceAll("[^0-9.]", "") + ".apk");
        final Context app = a.getApplicationContext();
        new Thread("update download") {
            @Override public void run() {
                String error = null;
                try {
                    fetchApk(app, r, apk, job);
                } catch (Exception e) {
                    error = String.valueOf(e.getMessage());
                    apk.delete();
                }
                Log.i(TAG, "update: download of " + r.version + ": " + (error == null ? "ok" : error));
                final String err = error;
                main.post(new Runnable() {
                    @Override public void run() {
                        busy = false;
                        main.removeCallbacks(progress);
                        if (err == null) {
                            ready = apk;
                            readyVersion = r.version;
                        }
                        if (gone(a)) return;
                        if (d.isShowing()) d.dismiss();
                        if (err == null) askInstall(a);
                        else if (!job.cancelled)
                            dialog(a, "Update").setMessage("The update could not be downloaded: " + err
                                    + ".\n\nNothing was changed.").setPositiveButton("OK", null).show();
                    }
                });
            }
        }.start();
    }

    private static void fetchApk(Context c, Release r, File apk, Job job) throws Exception {
        File dir = apk.getParentFile();
        File[] old = dir.listFiles();  // (earlier updates')
        if (old != null) for (File f : old) f.delete();
        if (!dir.isDirectory() && !dir.mkdirs()) throw new IOException("there is no room for it");
        final MessageDigest sha = MessageDigest.getInstance("SHA-256");
        try (OutputStream out = new java.security.DigestOutputStream(new FileOutputStream(apk), sha)) {
            copy(r.url, agent(c), out, r.size, job);
        }
        StringBuilder hex = new StringBuilder();
        for (byte b : sha.digest()) hex.append(String.format(Locale.ROOT, "%02x", b & 0xff));
        if (apk.length() != r.size) throw new IOException("it ended early");
        if (!hex.toString().equals(r.sha256)) throw new IOException("the file is damaged (its checksum is wrong)");
        PackageInfo info = c.getPackageManager().getPackageArchiveInfo(apk.getPath(), 0);
        if (info == null || !c.getPackageName().equals(info.packageName)) throw new IOException("the file is not this app");
    }

    // ---------------------------------------------------------------- the installer

    private static boolean mayInstall(Context c) {
        try {  // (PackageManager.canRequestPackageInstalls, Android 8: newer than the android.jar built with)
            return (Boolean) PackageManager.class.getMethod("canRequestPackageInstalls").invoke(c.getPackageManager());
        } catch (Exception e) {
            return true;
        }
    }

    private static void askInstall(final Activity a) {
        String m = "Version " + readyVersion + " is ready to install. Your saves and settings are kept.\n\n"
                + "The game closes: anything since your last save in the game is lost, so save first.";
        if (!mayInstall(a)) m += "\n\nAndroid will first ask you to allow this app to install apps: turn on "
                + "\"Allow from this source\", then come back.";
        dialog(a, "Install the update").setMessage(m)
                .setPositiveButton("Install", new DialogInterface.OnClickListener() {
                    @Override public void onClick(DialogInterface d, int w) { install(a); }
                })
                .setNegativeButton("Later", null).show();
    }

    private static void install(Activity a) {
        if (ready == null || !ready.isFile()) {
            ready = null;
            return;
        }
        try {
            if (!mayInstall(a)) {
                a.startActivity(new Intent("android.settings.MANAGE_UNKNOWN_APP_SOURCES",
                        Uri.parse("package:" + a.getPackageName())));
                askedPermission = true;
                return;
            }
            a.startActivity(new Intent(Intent.ACTION_VIEW).setDataAndType(ApkProvider.uriFor(ready), ApkProvider.MIME)
                    .addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_ACTIVITY_NEW_TASK));
        } catch (RuntimeException e) {
            Log.i(TAG, "update: " + e);
            say(a, "Could not open Android's installer");
        }
    }

    /** Back from the "Install unknown apps" setting: on to the installer if it was allowed */
    static void resumed(Activity a) {
        if (!askedPermission) return;
        askedPermission = false;
        if (mayInstall(a)) install(a);
    }
}
