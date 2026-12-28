package com.dq5thor.app;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.graphics.Color;
import android.graphics.Typeface;
import android.hardware.input.InputManager;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.ParcelFileDescriptor;
import android.provider.OpenableColumns;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.File;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Locale;

/**
 * The first-run setup (docs/RELEASE.md 5.1), the Windows launcher's pages
 * (pc/host/launcher.cpp) on Android: welcome, the owner's ROM (checked and
 * copied into the app's folder as dqv.nds, with build.txt describing it),
 * a save to bring in (optional), the controls, play. The files come from the
 * system's file picker; the checks are the shared C++ ones
 * (runtime/src/setup_android.cpp). MainActivity comes here while the ROM is
 * not ready; Settings > General comes here (through RestartActivity, the game
 * closed) to import a save or run the setup again. A dqv.nds from before the
 * setup (EXTRA_CHECK) is only checked, then the game starts.
 */
public class SetupActivity extends Activity {
    static { System.loadLibrary("dq5pre"); System.loadLibrary("dq5"); }

    /** "READY", "UNCHECKED" (a dqv.nds without build.txt) or "NONE" */
    static native String nativeRomState(String dir);
    /** fd from the picker (closed by it) or -1: dir's own dqv.nds. "READY\tnote", "WRONG\twhy", "FAILED\twhy", "CANCELLED\t" */
    static native String nativeSetupRom(int fd, String name, long size, String dir);
    static native int nativeSetupProgress();  // per mille
    static native String nativeSetupPhase();
    static native void nativeSetupCancel();
    /** "dqv_YYYYMMDD_HHMMSS.sav" for now: an exported save's name */
    static native String nativeSaveName();
    /** "OK\twhat happened" or "FAILED\twhy"; fd closed by it */
    static native String nativeImportSave(int fd, String name, String dir);

    /** Check the dqv.nds already in the app's folder, then start the game (boolean) */
    static final String EXTRA_CHECK = "check";
    /** The page to open: PAGE_WELCOME or PAGE_SAVE */
    static final String EXTRA_PAGE = "page";
    static final String PAGE_WELCOME = "welcome", PAGE_SAVE = "save";

    private static final int P_WELCOME = 0, P_ROM = 1, P_SAVE = 2, P_CONTROLS = 3, P_PLAY = 4;
    private static final int PICK_ROM = 1, PICK_SAVE = 2;
    private static final String[] HEADS = { "Welcome to Dragon Quest V Recompiled", "Your ROM", "Your save (optional)",
            "Controls", "Ready to play" };
    private static final String READY_TEXT = "Your ROM is checked and in place.";

    private File dir;
    private int page = P_WELCOME;
    private boolean working, launchWhenReady;
    private String romNote = "";
    private String romStatus, saveStatus;  // what the last ROM check or save import said
    private final Handler handler = new Handler(Looper.getMainLooper());
    private InputManager inputs;

    private TextView head, body, status, version, col1, col2;
    private Button action, back, next, quit;
    private View defaultButton;  // the button A presses with none in focus (touch mode)
    private ProgressBar bar;
    private LinearLayout table;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        MainActivity.hideSystemBars(getWindow());
        dir = getExternalFilesDir(null);
        inputs = (InputManager) getSystemService(Context.INPUT_SERVICE);
        buildViews();
        String start = getIntent().getStringExtra(EXTRA_PAGE);
        if (getIntent().getBooleanExtra(EXTRA_CHECK, false)) {
            // an install from before the setup: its dqv.nds checked once, then the game
            launchWhenReady = true;
            show(P_ROM);
            checkRom(-1, "dqv.nds", -1);
        } else {
            show(PAGE_SAVE.equals(start) && romReady() ? P_SAVE : P_WELCOME);
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
        inputs.registerInputDeviceListener(padListener, handler);
        if (page == P_CONTROLS) show(P_CONTROLS);
    }

    @Override
    protected void onPause() {
        inputs.unregisterInputDeviceListener(padListener);
        super.onPause();
    }

    private final InputManager.InputDeviceListener padListener = new InputManager.InputDeviceListener() {
        @Override public void onInputDeviceAdded(int id) { if (page == P_CONTROLS) show(P_CONTROLS); }
        @Override public void onInputDeviceRemoved(int id) { if (page == P_CONTROLS) show(P_CONTROLS); }
        @Override public void onInputDeviceChanged(int id) { if (page == P_CONTROLS) show(P_CONTROLS); }
    };

    private boolean romReady() { return nativeRomState(dir.getAbsolutePath()).equals("READY"); }

    // ------------------------------------------------------------------ views

    private int dp(float v) {
        return Math.round(TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, v, getResources().getDisplayMetrics()));
    }

    private TextView text(float sp, int color) {
        TextView t = new TextView(this);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, sp);
        t.setTextColor(color);
        t.setLineSpacing(0, 1.15f);
        return t;
    }

    private Button button(String label, View.OnClickListener l) {
        Button b = new Button(this);
        b.setText(label);
        b.setAllCaps(false);
        b.setTextSize(TypedValue.COMPLEX_UNIT_SP, 17);
        b.setMinWidth(dp(120));
        b.setPadding(dp(18), dp(8), dp(18), dp(8));
        // the button in focus (a controller's A presses it) framed in the game's gold
        android.graphics.drawable.StateListDrawable bg = new android.graphics.drawable.StateListDrawable();
        bg.addState(new int[] { android.R.attr.state_pressed }, frame(0xff505068, DqStyle.GOLD));
        bg.addState(new int[] { android.R.attr.state_focused }, frame(0xff303048, DqStyle.GOLD));
        bg.addState(new int[] { -android.R.attr.state_enabled }, frame(0xff181820, 0xff404048));
        bg.addState(new int[0], frame(0xff303048, DqStyle.GREY));
        b.setBackground(bg);
        b.setTextColor(new android.content.res.ColorStateList(
                new int[][] { new int[] { -android.R.attr.state_enabled }, new int[0] },
                new int[] { 0xff606068, DqStyle.TEXT }));
        b.setOnClickListener(l);
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        lp.setMarginStart(dp(10));
        b.setLayoutParams(lp);
        return b;
    }

    private android.graphics.drawable.GradientDrawable frame(int fill, int line) {
        android.graphics.drawable.GradientDrawable d = new android.graphics.drawable.GradientDrawable();
        d.setColor(fill);
        d.setStroke(dp(line == DqStyle.GOLD ? 3 : 1.5f), line);
        d.setCornerRadius(dp(6));
        return d;
    }

    private void buildViews() {
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setBackgroundColor(Color.BLACK);
        root.setPadding(dp(40), dp(28), dp(40), dp(20));

        LinearLayout top = new LinearLayout(this);
        top.setGravity(Gravity.CENTER_VERTICAL);
        head = text(26, DqStyle.GOLD);
        head.setTypeface(Typeface.create(Typeface.SERIF, Typeface.BOLD));
        top.addView(head, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1));
        version = text(14, DqStyle.DIM);
        version.setText("Version " + MainActivity.nativeVersion());
        top.addView(version);
        root.addView(top);

        LinearLayout content = new LinearLayout(this);
        content.setOrientation(LinearLayout.VERTICAL);
        content.setPadding(0, dp(16), 0, 0);
        body = text(18, DqStyle.TEXT);
        content.addView(body);

        // the Controls page's table: what, and the controller's button for it
        table = new LinearLayout(this);
        table.setPadding(0, dp(14), 0, 0);
        col1 = text(17, DqStyle.DIM);
        col2 = text(17, DqStyle.TEXT);
        table.addView(col1, new LinearLayout.LayoutParams(dp(300), ViewGroup.LayoutParams.WRAP_CONTENT));
        table.addView(col2);
        content.addView(table);

        action = button("", new View.OnClickListener() { @Override public void onClick(View v) { onAction(); } });
        LinearLayout.LayoutParams alp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        alp.topMargin = dp(18);
        alp.setMarginStart(0);
        content.addView(action, alp);
        bar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
        bar.setMax(1000);
        LinearLayout.LayoutParams blp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, dp(14));
        blp.topMargin = dp(14);
        content.addView(bar, blp);
        status = text(17, DqStyle.TEXT);
        status.setPadding(0, dp(10), 0, 0);
        content.addView(status);

        ScrollView scroll = new ScrollView(this);
        scroll.addView(content);
        root.addView(scroll, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1));

        LinearLayout buttons = new LinearLayout(this);
        buttons.setGravity(Gravity.END);
        buttons.setPadding(0, dp(10), 0, 0);
        back = button("< Back", new View.OnClickListener() { @Override public void onClick(View v) { goBack(); } });
        next = button("Next >", new View.OnClickListener() { @Override public void onClick(View v) { goNext(); } });
        quit = button("Quit", new View.OnClickListener() { @Override public void onClick(View v) {
            if (working) nativeSetupCancel();
            finishAffinity();
        } });
        buttons.addView(back);
        buttons.addView(next);
        buttons.addView(quit);
        root.addView(buttons);
        setContentView(root);
    }

    // ------------------------------------------------------------------ pages

    private void show(int p) {
        page = p;
        head.setText(HEADS[p]);
        String b = "";
        switch (p) {
            case P_WELCOME:
                b = "Dragon Quest V: The Hand of the Heavenly Bride, rebuilt to run on Android. The game itself is not "
                        + "included: it is made from your own copy.\n\n"
                        + "What you need:\n"
                        + "•  Your dump of the European DS cartridge (game code YV5P), as a .nds file or a .zip file "
                        + "holding it, on this device.\n"
                        + "•  A controller: a built-in one (as on the AYN Thor), or a Bluetooth or USB one.\n\n"
                        + "The next pages take your ROM, bring in a save if you have one, and show the controls.";
                break;
            case P_ROM:
                b = "Choose your Dragon Quest V (Europe) ROM: the .nds file, or a .zip file holding it. A trimmed dump "
                        + "is filled back. It is checked, then copied into the app's own folder (128 MB).";
                break;
            case P_SAVE:
                b = "To go on with an adventure from another device, import its save: a dqv.sav from this game on "
                        + "Windows or another Android device, a melonDS .sav, a cartridge save dump or a DeSmuME .dsv "
                        + "file. Otherwise press Next.";
                break;
            case P_CONTROLS:
                b = controlsText();
                break;
            case P_PLAY:
                b = "Everything is set. Press Play to start.\n\nLater, Settings > General in the game (the Back button "
                        + "or the right stick's click opens it) has this setup again (another ROM, a save to import), an export of your "
                        + "save, and a bug report.";
                break;
        }
        body.setText(b);
        table.setVisibility(p == P_CONTROLS ? View.VISIBLE : View.GONE);
        action.setVisibility(p == P_ROM || p == P_SAVE ? View.VISIBLE : View.GONE);
        action.setText(working ? "Stop" : p == P_ROM ? "Choose ROM..." : "Import a save...");
        bar.setVisibility(working && p == P_ROM ? View.VISIBLE : View.GONE);
        status.setVisibility(p == P_ROM || p == P_SAVE ? View.VISIBLE : View.GONE);
        if (p == P_ROM && !working) {
            if (romStatus != null) setStatus(romStatus);
            else if (romReady()) setStatus(romNote.isEmpty() ? READY_TEXT : READY_TEXT + " " + romNote);
            else setStatus("No ROM yet.");
        }
        if (p == P_SAVE) setStatus(saveStatus != null ? saveStatus : saveHere());
        back.setVisibility(p == P_WELCOME ? View.INVISIBLE : View.VISIBLE);
        back.setEnabled(!working);
        next.setText(p == P_PLAY ? "Play" : "Next >");
        next.setEnabled(!working && (p != P_ROM || romReady()));
        // the button a controller's A presses first
        defaultButton = (p == P_ROM && !romReady()) || working ? action : next;
        defaultButton.requestFocusFromTouch();  // (out of touch mode: the gold frame shows where A goes)
    }

    private void setStatus(String s) { status.setText(s); }

    private String saveHere() {
        File s = new File(dir, "dqv.sav");
        if (!s.exists()) return "There is no save here yet: the game starts fresh.";
        String when = new SimpleDateFormat("yyyy-MM-dd HH:mm", Locale.US).format(new Date(s.lastModified()));
        return "A save is here already (last written " + when + "). It stays unless you import another; a replaced "
                + "save is always kept in the saves folder.";
    }

    /** The first gamepad the system knows (not a virtual one), or null */
    private static String padName() {
        for (int id : InputDevice.getDeviceIds()) {
            InputDevice d = InputDevice.getDevice(id);
            if (d == null || d.isVirtual()) continue;
            int s = d.getSources();
            if ((s & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD
                    || (s & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK)
                return d.getName();
        }
        return null;
    }

    private String label(SettingsActivity.Row r) {
        int v = SettingsActivity.value(this, r);
        for (int i = 0; i < r.values.length; i++) if (r.values[i] == v) return r.labels[i];
        return "-";
    }

    private String controlsText() {
        String pad = padName();
        StringBuilder what = new StringBuilder(), btn = new StringBuilder();
        String[][] rows = {
            { "Move", "D-pad or left stick" },
            { "A (confirm, talk)", label(SettingsActivity.BTN_A) },
            { "B (back)", label(SettingsActivity.BTN_B) },
            { "X (menu)", label(SettingsActivity.BTN_X) },
            { "Y", label(SettingsActivity.BTN_Y) },
            { "L, R (turn the camera)", label(SettingsActivity.BTN_L) + ", " + label(SettingsActivity.BTN_R) },
            { "Start, Select", label(SettingsActivity.BTN_START) + ", " + label(SettingsActivity.BTN_SELECT) },
            { "Camera turn and zoom", "Right stick" },
            { "Fast-forward", label(SettingsActivity.FF_BUTTON) },
            { "Run", label(SettingsActivity.RUN_BUTTON) },
            { "Settings", "Back button or right stick click" },
        };
        for (String[] r : rows) {
            what.append(r[0]).append('\n');
            btn.append(r[1]).append('\n');
        }
        col1.setText(what.toString().trim());
        col2.setText(btn.toString().trim());
        String b = pad == null
                ? "No controller found. The game is played with a controller: connect one (Bluetooth or USB)."
                : "Found: " + pad + ".";
        return b + " Change any of these in Settings > Controls.";
    }

    private void goNext() {
        if (working) return;
        if (page == P_PLAY) {
            play();
            return;
        }
        if (page == P_ROM && !romReady()) return;
        show(page + 1);
    }

    private void goBack() {
        if (working) return;
        if (page == P_WELCOME) finishAffinity();
        else show(page - 1);
    }

    private void play() {
        startActivity(new Intent(this, MainActivity.class));
        finish();
        overridePendingTransition(0, 0);
    }

    // ------------------------------------------------------------ the files

    private void onAction() {
        if (working) {
            nativeSetupCancel();
            setStatus("Stopping...");
            return;
        }
        Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        i.addCategory(Intent.CATEGORY_OPENABLE);
        i.setType("*/*");  // (.nds, .sav and .dsv have no type of their own)
        try {
            startActivityForResult(i, page == P_ROM ? PICK_ROM : PICK_SAVE);
        } catch (android.content.ActivityNotFoundException e) {
            setStatus("This device has no file picker.");
        }
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (result != RESULT_OK || data == null || data.getData() == null) {
            if (request == PICK_ROM && !romReady()) setStatus("No ROM yet. Choose your Dragon Quest V (Europe) ROM to go on.");
            if (request == PICK_SAVE) setStatus("The save was not imported.");
            return;
        }
        Uri uri = data.getData();
        String name = "the file";
        long size = -1;
        try (Cursor c = getContentResolver().query(uri, new String[] { OpenableColumns.DISPLAY_NAME, OpenableColumns.SIZE },
                null, null, null)) {
            if (c != null && c.moveToFirst()) {
                if (!c.isNull(0)) name = c.getString(0);
                if (!c.isNull(1)) size = c.getLong(1);
            }
        } catch (Exception e) { /* name and size unknown */ }
        int fd;
        try {
            ParcelFileDescriptor pfd = getContentResolver().openFileDescriptor(uri, "r");
            if (pfd == null) throw new java.io.IOException();
            fd = pfd.detachFd();  // (the native side reads and closes it)
        } catch (Exception e) {
            setStatus("Could not open " + name + ".");
            return;
        }
        if (request == PICK_ROM) checkRom(fd, name, size);
        else importSave(fd, name);
    }

    /** Checks the ROM on a thread (fd -1: the app's own dqv.nds), the bar following it. */
    private void checkRom(final int fd, final String name, final long size) {
        working = true;
        romNote = "";
        romStatus = null;
        show(P_ROM);
        bar.setProgress(0);
        setStatus(fd < 0 ? "Checking the game file already in the app's folder..." : "Reading the file...");
        final String path = dir.getAbsolutePath();
        handler.post(poll);
        new Thread(new Runnable() {
            @Override public void run() {
                final String r = nativeSetupRom(fd, name, size, path);
                handler.post(new Runnable() { @Override public void run() { romDone(r, fd < 0); } });
            }
        }, "setup-rom").start();
    }

    private final Runnable poll = new Runnable() {
        @Override public void run() {
            if (!working) return;
            bar.setProgress(nativeSetupProgress());
            String ph = nativeSetupPhase();
            if (ph != null && !ph.isEmpty() && !status.getText().toString().equals("Stopping...")) setStatus(ph);
            handler.postDelayed(this, 100);
        }
    };

    private void romDone(String r, boolean own) {
        working = false;
        handler.removeCallbacks(poll);
        int tab = r.indexOf('\t');
        String kind = tab < 0 ? r : r.substring(0, tab), msg = tab < 0 ? "" : r.substring(tab + 1);
        if (kind.equals("READY")) {
            romNote = msg;
            if (launchWhenReady) {
                play();
                return;
            }
            romStatus = null;
            show(P_ROM);
            setStatus(msg.isEmpty() ? READY_TEXT + " Press Next." : READY_TEXT + " " + msg);
            return;
        }
        launchWhenReady = false;  // (the owner chooses a file now)
        if (kind.equals("CANCELLED")) romStatus = "Stopped.";
        else if (kind.equals("WRONG") && own)
            romStatus = "The game file in the app's folder is not the right ROM. Choose your Dragon Quest V (Europe) ROM.\n\n" + msg;
        else romStatus = msg;
        if (!own && romReady()) romStatus += "\n\nThe ROM already in place is unchanged: press Next to keep it.";
        show(P_ROM);
    }

    private void importSave(final int fd, final String name) {
        working = true;
        show(P_SAVE);
        setStatus("Importing " + name + "...");
        final String path = dir.getAbsolutePath();
        new Thread(new Runnable() {
            @Override public void run() {
                final String r = nativeImportSave(fd, name, path);
                handler.post(new Runnable() {
                    @Override public void run() {
                        working = false;
                        int tab = r.indexOf('\t');
                        saveStatus = tab < 0 ? r : r.substring(tab + 1);
                        show(P_SAVE);
                    }
                });
            }
        }, "setup-save").start();
    }

    // ------------------------------------------------------------ controller

    /** A controller's A presses the button in focus, B goes back (Back, the Thor's Back too). */
    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        int code = e.getKeyCode();
        if (code == KeyEvent.KEYCODE_BUTTON_A || code == KeyEvent.KEYCODE_BUTTON_B || code == KeyEvent.KEYCODE_BACK) {
            if (e.getAction() == KeyEvent.ACTION_UP && e.getRepeatCount() == 0) {
                if (code == KeyEvent.KEYCODE_BUTTON_A) {
                    View f = getCurrentFocus();
                    if (f == null || !f.isShown()) f = defaultButton;
                    if (f != null && f.isEnabled()) f.performClick();
                } else {
                    goBack();
                }
            }
            return true;
        }
        return super.dispatchKeyEvent(e);
    }
}
