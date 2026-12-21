package com.dq5thor.app;

import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.util.Log;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.HashMap;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * RetroAchievements (achievements.cpp): the web requests rcheevos makes,
 * sent from here (a thread takes them, a few more send them), the login
 * kept as a token (never the password), and the badge pictures for the HUD.
 */
final class Achievements {
    private static final String TAG = "DQ5RA";
    private static final String PREFS = "retroachievements";
    private static boolean running;
    private static String userAgent;
    private static final ExecutorService senders = Executors.newFixedThreadPool(3);
    private static final ExecutorService pictures = Executors.newSingleThreadExecutor();
    private static final HashMap<String, Bitmap> badges = new HashMap<>();

    private Achievements() {}

    /** The request thread, and the login kept from last time. Once, after nativeStart. */
    static synchronized void start(Context c) {
        if (running) return;
        running = true;
        // "DQVRecompiled/0.1.0 (Android 13) rcheevos/x.y" (achievements.h, ra::user_agent)
        userAgent = MainActivity.nativeRaUserAgent("Android " + android.os.Build.VERSION.RELEASE);
        final Context app = c.getApplicationContext();
        Thread t = new Thread(new Runnable() {
            @Override public void run() {
                while (true) {
                    final String[] r = MainActivity.nativeRaNextRequest();  // (a second at most)
                    String[] s = status();
                    if (s[0].equals("2") && !s[2].isEmpty()) remember(app, s[1], s[2]);
                    if (r == null) continue;
                    senders.execute(new Runnable() {
                        @Override public void run() { send(r); }
                    });
                }
            }
        }, "RA requests");
        t.setDaemon(true);
        t.start();
        SharedPreferences p = c.getSharedPreferences(PREFS, Context.MODE_PRIVATE);
        String user = p.getString("user", ""), token = p.getString("token", "");
        if (!user.isEmpty() && !token.isEmpty()) MainActivity.nativeRaLoginToken(user, token);
    }

    /** One request: GET, or POST with its form data; the answer back to rcheevos. */
    private static void send(String[] r) {
        int id = Integer.parseInt(r[0]);
        int status = -2;  // RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR: no connection, rcheevos retries
        byte[] body = null;
        HttpURLConnection h = null;
        try {
            h = (HttpURLConnection) new URL(r[1]).openConnection();
            h.setConnectTimeout(15000);
            h.setReadTimeout(30000);
            h.setRequestProperty("User-Agent", userAgent);
            if (!r[2].isEmpty()) {
                h.setDoOutput(true);
                h.setRequestMethod("POST");
                h.setRequestProperty("Content-Type",
                        r[3].isEmpty() ? "application/x-www-form-urlencoded" : r[3]);
                try (OutputStream o = h.getOutputStream()) {
                    o.write(r[2].getBytes(StandardCharsets.UTF_8));
                }
            }
            status = h.getResponseCode();
            InputStream in = status >= 400 ? h.getErrorStream() : h.getInputStream();
            body = in != null ? readAll(in) : new byte[0];
        } catch (Exception e) {
            Log.w(TAG, "request failed: " + e);
        } finally {
            if (h != null) h.disconnect();
        }
        MainActivity.nativeRaResponse(id, status, body);
    }

    private static byte[] readAll(InputStream in) throws java.io.IOException {
        ByteArrayOutputStream b = new ByteArrayOutputStream();
        byte[] buf = new byte[8192];
        int n;
        while ((n = in.read(buf)) > 0) b.write(buf, 0, n);
        in.close();
        return b.toByteArray();
    }

    /** The login state: {state, user name, token, message, game line}; state 0 out, 1 logging in, 2 in, 3 failed. */
    static String[] status() {
        String[] f = new String(MainActivity.nativeRaStatus(), StandardCharsets.UTF_8).split("\t", -1);
        return f.length >= 5 ? f : new String[] { "0", "", "", "", "" };
    }

    /** Keeps a successful login (its token) for the next start. */
    static void remember(Context c, String user, String token) {
        SharedPreferences p = c.getSharedPreferences(PREFS, Context.MODE_PRIVATE);
        if (user.equals(p.getString("user", "")) && token.equals(p.getString("token", ""))) return;
        p.edit().putString("user", user).putString("token", token).apply();
    }

    static void forget(Context c) {
        c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit().clear().apply();
        MainActivity.nativeRaLogout();
    }

    static String savedUser(Context c) {
        return c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).getString("user", "");
    }

    /** A badge picture, or null while it loads (then it is there on a later frame). */
    static Bitmap badge(final String url) {
        if (url == null || url.isEmpty()) return null;
        synchronized (badges) {
            if (badges.containsKey(url)) return badges.get(url);
            badges.put(url, null);
        }
        pictures.execute(new Runnable() {
            @Override public void run() {
                Bitmap b = null;
                HttpURLConnection h = null;
                try {
                    h = (HttpURLConnection) new URL(url).openConnection();
                    h.setConnectTimeout(15000);
                    h.setReadTimeout(30000);
                    h.setRequestProperty("User-Agent", userAgent);
                    byte[] d = readAll(h.getInputStream());
                    b = BitmapFactory.decodeByteArray(d, 0, d.length);
                } catch (Exception e) {
                    Log.w(TAG, "badge failed: " + e);
                } finally {
                    if (h != null) h.disconnect();
                }
                synchronized (badges) {
                    badges.put(url, b);
                }
            }
        });
        return null;
    }
}
