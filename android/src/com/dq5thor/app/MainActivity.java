package com.dq5thor.app;

import android.app.Activity;
import android.app.Presentation;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.RectF;
import android.hardware.display.DisplayManager;
import android.media.AudioFormat;
import android.media.AudioManager;
import android.media.AudioTrack;
import android.os.Bundle;
import android.util.Log;
import android.view.Display;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.io.File;

/**
 * Dragon Quest V, compiled from its decompiled source (libdq5.so).
 *
 * The top display shows the whole game (the HD view, or the two DS screens
 * joined into one tall picture); the bottom display is a panel with the
 * party, shortcut buttons and the minimap.
 *
 * Needs, in the app's external files dir (Android/data/com.dq5thor.app/files):
 * dqv.nds (your cartridge dump: the game's files are read from it).
 */
public class MainActivity extends Activity {
    static final String TAG = "DQ5";

    // DS keys
    static final int A = 1, B = 1 << 1, SELECT = 1 << 2, START = 1 << 3, RIGHT = 1 << 4, LEFT = 1 << 5,
            UP = 1 << 6, DOWN = 1 << 7, R = 1 << 8, L = 1 << 9, X = 1 << 10, Y = 1 << 11;

    // dq5pre first: it keeps the game's message numbers out of dq5's addresses (runtime/pre/dq5pre.c)
    static { System.loadLibrary("dq5pre"); System.loadLibrary("dq5"); }

    static native boolean nativeStart(String dir);
    static native void nativeSetSurface(int which, Surface s);
    static native void nativeSetKeys(int keys);
    static native String nativeEquipment(int member);  // "type\tname\tcursed" lines
    /** Status, next actions, walking effects, item previews: lines (see party.cpp update_extras). */
    static native String nativeExtras();
    static native String nativeBestiary();  // "entry\tname\tkills\tdrops\texp\tgold\tdrop\tmet" lines
    static native void nativeSetItems(boolean alwaysDrops, boolean equipSort);
    static native void nativeSetPlay(int encounters, int expMult, int goldMult, boolean healOnLevel);  // encounters 0 off .. 3 double
    static native String nativeItems();  // "number\tname" lines
    static native void nativeGiveItem(int item, int count);
    static native void nativeFightAgain(int entry);  // a monster book entry
    static native String nativeStopMessage();  // why the game could not start, "" while it runs
    static native String nativeCheatResult();  // the last cheat's outcome, "" none
    static native void nativeSetCheats(int flags);  // SettingsActivity.CHEAT_ROWS' bits
    static native void nativeCheatAction(int what);  // 1 full heal, 2 EXP to the next level
    static native void nativeRename(String name);  // the hero, 8 characters at most
    static native String nativeHeroName();  // "" before an adventure log is loaded
    // the Settings the game asked for (the modded ROM's Misc > Settings, its title menu's Settings row):
    // "" none, else its words for its own three rows (SettingsActivity.EXTRA_GAME_WORDS), once a request
    static native String nativeTakeSettings();
    static native int nativeGameOption(int which, int value);  // 0 battle message speed, 1 BGM, 2 SE (0-4); -1 reads
    static native void nativeTouch(boolean down, int x, int y);
    static native int nativeReadAudio(short[] buf, int frames, int queued);  // queued: frames the track holds
    static native void nativeSetFast(boolean fast);
    static native void nativeSetBattleSpeed(int speed);  // 1 normal .. 4 ultra-fast (battles only)
    static native void nativeSetZoom(float axis);  // right stick up/down: -1 in .. 1 out
    static native int[] nativeParty(String[] names);  // count, then level hp hpMax mp mpMax next per member
    static native int[] nativeInfo();  // gold, play time (s); empty before a log is loaded
    static native int[] nativeBattle(String[] names);
    static native void nativePressKeys(int[] keys);  // pressed one after another
    static native void nativeSetTopMap(boolean on);  // the minimap also on the top screen
    static native void nativeSetGameInfo(boolean on);  // the game's state over the game (HudView's debug rows)
    static native void nativeSetPaused(boolean paused);  // the game waits (app not in front)
    static native void nativeSetSound(int music, int effects, int fastMusic);  // percent
    static native void nativeSetTextSpeed(int steps);  // print steps a frame; 8: a line a frame
    static native void nativeSetCamera(int zoomPercent, int tiltDegrees, boolean depthOfField);
    static native void nativeSetTown(boolean freeTurn, boolean smoothTurn, boolean talkMark, int runPercent);
    static native void nativeSetTurnOrder(boolean on);
    static native void nativeSetRun(boolean on);  // the run button held (or switched on)
    static native String nativeVersion();  // "0.1.0", or "0.1.0 (test build)" (runtime/src/version.h)
    static native String nativeTravelList();  // "destination\tname\tvisited" lines (the Zoom list)
    static native void nativeTravel(int destination);  // once the hero is free in the field
    static native void nativeSetWater(boolean on, boolean reflections);  // the HD water, its reflections
    static native void nativeSetLighting(boolean on);  // rooms and the open air lit, with shadows
    // RetroAchievements (achievements.cpp, Achievements.java)
    static native void nativeRaLogin(String user, String password);
    static native void nativeRaLoginToken(String user, String token);
    static native void nativeRaLogout();
    static native byte[] nativeRaStatus();  // UTF-8: state, user, token, message, game (tab-separated)
    static native String[] nativeRaNextRequest();  // id, URL, POST data, content type; null after a second
    static native void nativeRaResponse(int id, int status, byte[] body);
    static native byte[] nativeRaEvents();  // UTF-8 lines for the HUD, or null
    static native String nativeRaUserAgent(String os);  // the User-Agent for RetroAchievements

    private boolean started;
    private BottomScreen bottom;
    private SurfaceView topView;
    private HudView hud;
    private int keys, stickKeys, panelKeys;
    private boolean fast;
    private Haptics haptics;
    private int appliedZoom = -1;
    private Thread audioThread;
    private volatile boolean audioRun;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        hideSystemBars(getWindow());

        File dir = getExternalFilesDir(null);
        // The ROM checked by the setup (files/build.txt describes files/dqv.nds), else the
        // setup first (SetupActivity): a dqv.nds from before the setup is only checked, then
        // the game starts.
        String romState = SetupActivity.nativeRomState(dir.getAbsolutePath());
        if (!romState.equals("READY")) {
            startActivity(new Intent(this, SetupActivity.class)
                    .putExtra(SetupActivity.EXTRA_CHECK, romState.equals("UNCHECKED")));
            finish();
            overridePendingTransition(0, 0);
            return;
        }
        // Superseded 2026-12-07 by the setup above (docs/RELEASE.md 5.1): the note asking for a
        // dqv.nds copied in by hand.
        // File rom = new File(dir, "dqv.nds");
        // if (!rom.exists()) {
        //     TextView t = new TextView(this);
        //     t.setTextSize(20);
        //     t.setPadding(40, 40, 40, 40);
        //     t.setText("Copy your Dragon Quest V cartridge dump to\n" + rom.getAbsolutePath());
        //     setContentView(t);
        //     return;
        // }
        // Parked 2026-11-05 (docs/REVIEW.md OLD-5): the DS layout (one DS screen per display),
        // reachable only through files/layout.txt since its panel button went; the owner
        // does not want it. Out of the build, kept for reference (also setLayout, the
        // bottom screen's dsView and its touch handler, runtime nativeSetLayout).
        // layout = 0;  // always the Thor layout (the panel has no DS layout button any more)
        // getPreferences(MODE_PRIVATE).edit().putInt("layout", 0).apply();
        // // Debug: files/layout.txt ("0" Thor, "1" DS) sets the layout at start, once
        // File lf = new File(dir, "layout.txt");
        // if (lf.exists()) {
        //     try (java.io.BufferedReader r = new java.io.BufferedReader(new java.io.FileReader(lf))) {
        //         layout = Integer.parseInt(r.readLine().trim()) == 1 ? 1 : 0;
        //         getPreferences(MODE_PRIVATE).edit().putInt("layout", layout).apply();
        //     } catch (Exception e) { /* keep the saved layout */ }
        //     lf.delete();
        // }

        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(Color.BLACK);
        topView = new SurfaceView(this);
        topView.getHolder().addCallback(new SurfaceCallback(0));
        topView.setOnTouchListener(new View.OnTouchListener() {
            @Override public boolean onTouch(View v, MotionEvent e) { return touchTop(v, e); }
        });
        root.addView(topView);
        // the HD window layer over the wide view (HudView)
        hud = new HudView(this);
        root.addView(hud, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT));
        root.addOnLayoutChangeListener(new View.OnLayoutChangeListener() {
            @Override public void onLayoutChange(View v, int l, int t, int r, int b, int ol, int ot, int or, int ob) {
                sizeTop(r - l, b - t);
            }
        });
        setContentView(root);
        haptics = new Haptics(this);
        started = nativeStart(dir.getAbsolutePath());
        if (started) Achievements.start(this);
        topOnly = SettingsActivity.value(this, SettingsActivity.SCREENS) == 1;
        current = new java.lang.ref.WeakReference<>(this);
        nativeSetTopMap(getPreferences(MODE_PRIVATE).getBoolean("topMap", true));  // (the panel's switch, also with no panel)
        if (!topOnly) showBottomScreen();
        Log.i(TAG, "started: " + started);
        Updater.checkAtLaunch(this);
    }

    /** The top view fills the display: the renderer keeps each picture's
     *  shape (2:3 both DS screens, 4:3, 16:9 field) and centres it. */
    private void sizeTop(int w, int h) {
        final FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(w, h, Gravity.CENTER);
        topView.post(new Runnable() { @Override public void run() { topView.setLayoutParams(lp); } });
    }

    /** Touch on the lower half of the joined picture (2:3, centred) is the
     *  DS touch screen. */
    private boolean touchTop(View v, MotionEvent e) {
        if (!started) return false;
        int action = e.getActionMasked();
        boolean down = action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_MOVE
                || action == MotionEvent.ACTION_POINTER_DOWN;
        float pw = Math.min(v.getWidth(), v.getHeight() * 2f / 3f), ph = pw * 1.5f;
        float px = e.getX() - (v.getWidth() - pw) / 2, py = e.getY() - (v.getHeight() - ph) / 2;
        int x = (int) (px * 256 / pw), y = (int) (py * 384 / ph) - 192;
        if (HudView.twoScreens) {  // side by side, the lower at the right (gx3d::render_two)
            float vw = Math.min(v.getWidth(), v.getHeight() * 16f / 9f), vh = vw * 9 / 16, s = vw / 512;
            x = (int) Math.floor((e.getX() - (v.getWidth() - vw) / 2 - vw / 2) / s);
            y = (int) Math.floor((e.getY() - (v.getHeight() - vh) / 2 - vh / 20) / s);
            if (x < 0 || x > 255 || y > 191) down = false;
        }
        if (y < 0) down = false;
        nativeTouch(down, Math.max(0, Math.min(255, x)), Math.max(0, Math.min(191, y)));
        return true;
    }

    // Parked 2026-11-05 (docs/REVIEW.md OLD-5): the DS layout's switch.
    // private void setLayout(int l) {
    //     layout = l;
    //     getPreferences(MODE_PRIVATE).edit().putInt("layout", l).apply();
    //     nativeSetLayout(l);
    //     View root = (View) topView.getParent();
    //     sizeTop(root.getWidth(), root.getHeight());
    //     if (bottom != null) bottom.showLayout();
    // }

    @Override
    protected void onResume() {
        super.onResume();
        hideSystemBars(getWindow());
        if (hud != null) hud.setVisibility(View.VISIBLE);
        // the two polls run while the app is in front (stopped in onPause)
        bottomHandler.removeCallbacks(cheatResults);
        bottomHandler.removeCallbacks(gameSettings);
        bottomHandler.post(cheatResults);
        bottomHandler.post(gameSettings);
        if (started) {
            applySettings();
            nativeSetPaused(false);
            startAudio();
            haptics.start();
        }
        Updater.resumed(this);
    }

    @Override
    protected void onPause() {
        bottomHandler.removeCallbacks(cheatResults);
        bottomHandler.removeCallbacks(gameSettings);
        stopAudio();
        if (haptics != null) haptics.stop();
        if (started) nativeSetPaused(true);  // no heat while the screen is off or another app shows
        super.onPause();
    }

    /** The Settings screen's values (SettingsActivity) to the game. */
    private void applySettings() {
        haptics.setLevel(SettingsActivity.value(this, SettingsActivity.HAPTICS));
        nativeSetSound(SettingsActivity.value(this, SettingsActivity.MUSIC),
                SettingsActivity.value(this, SettingsActivity.EFFECTS),
                SettingsActivity.value(this, SettingsActivity.FAST_MUSIC));
        nativeSetTextSpeed(SettingsActivity.value(this, SettingsActivity.TEXT_SPEED));
        HudView.messageTextSize = SettingsActivity.value(this, SettingsActivity.MESSAGE_TEXT);
        // the starting zoom only when it changed (the right stick zooms in between)
        int zoom = SettingsActivity.value(this, SettingsActivity.ZOOM);
        nativeSetCamera(zoom != appliedZoom ? zoom : 0, SettingsActivity.value(this, SettingsActivity.TILT),
                SettingsActivity.value(this, SettingsActivity.DEPTH_OF_FIELD) != 0);
        appliedZoom = zoom;
        nativeSetWater(SettingsActivity.value(this, SettingsActivity.WATER) != 0,
                SettingsActivity.value(this, SettingsActivity.WATER_REFLECTIONS) != 0);
        nativeSetLighting(SettingsActivity.value(this, SettingsActivity.HD_LIGHTING) != 0);
        nativeSetItems(SettingsActivity.value(this, SettingsActivity.ALWAYS_DROPS) != 0,
                SettingsActivity.value(this, SettingsActivity.EQUIP_SORT) != 0);
        nativeSetPlay(SettingsActivity.value(this, SettingsActivity.ENCOUNTERS),
                SettingsActivity.value(this, SettingsActivity.EXP),
                SettingsActivity.value(this, SettingsActivity.GOLD),
                SettingsActivity.value(this, SettingsActivity.HEAL_ON_LEVEL) != 0);
        int cheats = 0;
        for (int i = 0; i < SettingsActivity.CHEAT_ROWS.length; i++)
            if (SettingsActivity.value(this, SettingsActivity.CHEAT_ROWS[i]) != 0) cheats |= 1 << i;
        nativeSetCheats(cheats);
        nativeSetGameInfo(SettingsActivity.value(this, SettingsActivity.GAME_INFO) != 0);
        for (int i = 0; i < bind.length; i++) bind[i] = SettingsActivity.value(this, SettingsActivity.BUTTON_ROWS[i]);
        ffButton = SettingsActivity.value(this, SettingsActivity.FF_BUTTON);
        ffHold = SettingsActivity.value(this, SettingsActivity.FF_MODE) == 1;
        nativeSetTown(SettingsActivity.value(this, SettingsActivity.FREE_TURN) != 0,
                SettingsActivity.value(this, SettingsActivity.SMOOTH_TURN) != 0,
                SettingsActivity.value(this, SettingsActivity.TALK_MARK) != 0,
                SettingsActivity.value(this, SettingsActivity.RUN_SPEED));
        nativeSetTurnOrder(SettingsActivity.value(this, SettingsActivity.TURN_ORDER) != 0);
        HudView.showBattleParty = SettingsActivity.value(this, SettingsActivity.BATTLE_PARTY) != 0;
        battleSpeed = SettingsActivity.value(this, SettingsActivity.BATTLE_SPEED);
        nativeSetBattleSpeed(battleSpeed);
        int rb = SettingsActivity.value(this, SettingsActivity.RUN_BUTTON);
        if (rb == ffButton) rb = 0;  // (the fast-forward button keeps its job)
        if (rb != runButton) setRun(false);
        runButton = rb;
        runToggle = SettingsActivity.value(this, SettingsActivity.RUN_MODE) == 1;
        setTopOnly(SettingsActivity.value(this, SettingsActivity.SCREENS) == 1);
        if (topOnly && ffButton == 0) setFast(false);  // nothing left to switch it off
    }

    /** The battle speed (1 normal .. 4 ultra-fast): HudView shows it over a battle. */
    static volatile int battleSpeed = 1;

    /** L (slower) or R (faster) in a battle: the battle speed, kept as the setting. */
    private void stepBattleSpeed(int by) {
        int s = Math.max(1, Math.min(4, battleSpeed + by));
        if (s == battleSpeed) return;
        battleSpeed = s;
        nativeSetBattleSpeed(s);
        SettingsActivity.setValue(this, SettingsActivity.BATTLE_SPEED, s);
    }

    private static boolean isShoulder(int code) {
        return code == KeyEvent.KEYCODE_BUTTON_L1 || code == KeyEvent.KEYCODE_BUTTON_R1;
    }

    private void setFast(boolean on) {
        if (on == fast) return;
        fast = on;
        nativeSetFast(on);
        haptics.setFastForward(on);
    }

    /**
     * The fast-forward button (Settings > Controls): a key, or for R2 and L2
     * also the trigger's axis (the Thor may send either or both; only
     * changes of ffDown count, so both together act once).
     */
    private void fastButton(boolean down) {
        if (down == ffDown) return;
        ffDown = down;
        if (ffHold) setFast(down);
        else if (down) {
            setFast(!fast);
            if (topOnly)  // no panel to show it
                Note.show(this, fast ? "Fast-forward on" : "Fast-forward off");
        }
    }
    private int ffButton;
    private boolean ffHold, ffDown, triggerHeld;

    /**
     * The run button (Settings > Controls): held, or pressed to switch;
     * like fastButton, only changes count (a trigger may send both a key
     * and its axis).
     */
    private void runButton(boolean down) {
        if (down == runDown) return;
        runDown = down;
        if (!runToggle) setRun(down);
        else if (down) setRun(!running);
    }
    private void setRun(boolean on) {
        running = on;
        if (started) nativeSetRun(on);
    }
    private int runButton;
    private boolean runToggle, runDown, running, runTriggerHeld;

    /**
     * Single screen mode: the panel's window is closed, so the bottom display
     * is the system's again (the launcher, or another app). Held panel buttons
     * are let go; the monster book closes. Back to both: a new window.
     */
    private void setTopOnly(boolean on) {
        if (on == topOnly) return;
        topOnly = on;
        if (on) {
            panelKeys = 0;
            sendKeys();
        }
        if (bottom != null) {
            bottom.closeBook();
            // Superseded 2026-12-24 (GitHub issue 2): the window stayed, black, over the display.
            // bottom.showLayout();
            bottom.dismiss();
            bottom = null;
        }
        HudView.partyBelow = false;
        if (!on) showBottomScreen();
    }
    private boolean topOnly;
    private static java.lang.ref.WeakReference<MainActivity> current;

    /** Settings > Screens: at once, while Settings is still open (the other settings: onResume) */
    static void screensChanged() {
        MainActivity a = current != null ? current.get() : null;
        if (a != null && a.started && !a.isDestroyed())
            a.setTopOnly(SettingsActivity.value(a, SettingsActivity.SCREENS) == 1);
    }

    /** A cheat's outcome (items given) as a note, asked every half second. */
    private final Runnable cheatResults = new Runnable() {
        @Override public void run() {
            if (started) {
                if (stopMessage()) return;
                String r = nativeCheatResult();
                if (r != null && !r.isEmpty())
                    Note.show(MainActivity.this, r);
            }
            bottomHandler.postDelayed(this, 500);
        }
    };
    private final android.os.Handler bottomHandler = new android.os.Handler();

    /** The game could not start (native pc_stop: a save it cannot read, graphics too old): says why, then ends. */
    private boolean stopMessage() {
        String why = nativeStopMessage();
        if (why == null || why.isEmpty()) return false;
        android.app.AlertDialog d = new android.app.AlertDialog.Builder(this, android.R.style.Theme_DeviceDefault_Dialog_Alert)
                .setTitle("The game could not start").setMessage(why).setCancelable(false)
                .setPositiveButton("Close", new android.content.DialogInterface.OnClickListener() {
                    @Override public void onClick(android.content.DialogInterface x, int w) {
                        finishAffinity();
                        android.os.Process.killProcess(android.os.Process.myPid());
                    }
                }).show();
        // (in focus at once: a controller's A presses it, with no touch before)
        android.widget.Button close = d.getButton(android.app.AlertDialog.BUTTON_POSITIVE);
        close.setFocusableInTouchMode(true);
        close.requestFocus();
        return true;
    }

    private void openSettings() {
        hideHud();
        startActivity(new Intent(this, SettingsActivity.class));
    }

    /** The Settings show the paused game behind: without its windows, which would lie under theirs (onResume: back). */
    private void hideHud() {
        if (hud != null) hud.setVisibility(View.INVISIBLE);
    }

    /** The game asked for the Settings (asked ten times a second): over the game, which waits. */
    private final Runnable gameSettings = new Runnable() {
        @Override public void run() {
            if (started) {
                String words = nativeTakeSettings();
                if (words != null && !words.isEmpty()) {
                    hideHud();
                    startActivity(new Intent(MainActivity.this, SettingsActivity.class)
                            .putExtra(SettingsActivity.EXTRA_GAME_WORDS, words));
                }
            }
            bottomHandler.postDelayed(this, 100);
        }
    };

    /**
     * The monster book, as the game's records have it now: over the bottom
     * panel (B closes it, the D-pad scrolls), or its own page with one display.
     */
    private void openBestiary() {
        if (bottom != null && !topOnly && bottom.showBook(nativeBestiary())) return;
        startActivity(new Intent(this, BestiaryActivity.class).putExtra(BestiaryActivity.EXTRA_ROWS, nativeBestiary()));
    }

    /** The book's Fight again: the battle starts once the hero is free in the field. */
    void fightAgain(int entry) {
        nativeFightAgain(entry);
        if (bottom != null) bottom.closeBook();
        Note.show(this, "The battle starts when you're free in the field");
    }

    /** Keys for the open monster book: true when it took the key. */
    private boolean bookKey(int code, boolean down) {
        if (bottom == null || bottom.book == null) return false;
        if (!down) return code == KeyEvent.KEYCODE_BUTTON_B || code == KeyEvent.KEYCODE_DPAD_UP
                || code == KeyEvent.KEYCODE_DPAD_DOWN || code == KeyEvent.KEYCODE_BUTTON_A;
        switch (code) {
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_BACK:
                bottom.closeBook();
                return true;
            case KeyEvent.KEYCODE_DPAD_UP:
                bottom.book.move(-1);
                return true;
            case KeyEvent.KEYCODE_DPAD_DOWN:
                bottom.book.move(1);
                return true;
            case KeyEvent.KEYCODE_BUTTON_A:
                bottom.book.fightSelected();
                return true;
            default:
                return false;
        }
    }

    /** Full screen: no status or navigation bar (every activity of the app). */
    static void hideSystemBars(Window w) {
        w.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN
                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
    }

    /* ── sound: the native sound driver's output, 48 kHz stereo ── */

    private void startAudio() {
        if (audioThread != null) return;
        audioRun = true;
        audioThread = new Thread(new Runnable() { @Override public void run() {
            android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_URGENT_AUDIO);
            int min = AudioTrack.getMinBufferSize(48000, AudioFormat.CHANNEL_OUT_STEREO, AudioFormat.ENCODING_PCM_16BIT);
            AudioTrack track = new AudioTrack(AudioManager.STREAM_MUSIC, 48000, AudioFormat.CHANNEL_OUT_STEREO,
                    AudioFormat.ENCODING_PCM_16BIT, Math.max(min, 4096 * 4), AudioTrack.MODE_STREAM);  // ~85 ms (the native side aims at 67 ms in all)
            track.play();
            // the native side gives what it has (rate-matched to the sound
            // queued in total); the track plays on from its own buffer
            short[] buf = new short[256 * 2];
            long written = 0;
            while (audioRun) {
                int queued = (int) (written - (track.getPlaybackHeadPosition() & 0xffffffffL));
                int n = nativeReadAudio(buf, 256, Math.max(0, queued));
                if (n > 0) {
                    track.write(buf, 0, n * 2);
                    written += n;
                }
                else try { Thread.sleep(2); } catch (InterruptedException e) { break; }
            }
            track.stop();
            track.release();
        } }, "dq5-audio");
        audioThread.start();
    }

    private void stopAudio() {
        audioRun = false;
        if (audioThread != null) {
            try { audioThread.join(500); } catch (InterruptedException ignored) { }
            audioThread = null;
        }
    }

    /* ── the bottom display: shortcut panel, or the DS bottom screen ── */

    private void showBottomScreen() {
        HudView.partyBelow = false;
        DisplayManager dm = (DisplayManager) getSystemService(Context.DISPLAY_SERVICE);
        Display[] displays = dm.getDisplays(DisplayManager.DISPLAY_CATEGORY_PRESENTATION);
        if (displays.length == 0) {
            Log.i(TAG, "one display");
            return;
        }
        bottom = new BottomScreen(this, displays[0]);
        try {
            bottom.show();
            HudView.partyBelow = true;  // (the party's windows are the panel's then)
        } catch (WindowManager.InvalidDisplayException e) {
            Log.e(TAG, "second display unavailable", e);
            bottom = null;
        }
    }

    private final class BottomScreen extends Presentation {
        private View panel;
        private FrameLayout root;
        BookView book;  // the monster book, while open

        BottomScreen(Context context, Display display) { super(context, display); }

        @Override
        protected void onCreate(Bundle state) {
            super.onCreate(state);
            hideSystemBars(getWindow());
            root = new FrameLayout(getContext());
            root.setBackgroundColor(Color.BLACK);

            // Parked 2026-11-05 (docs/REVIEW.md OLD-5): the DS layout's bottom screen view.
            // dsView = new SurfaceView(getContext());
            // dsView.getHolder().addCallback(new SurfaceCallback(1));
            // dsView.setOnTouchListener(new View.OnTouchListener() { @Override public boolean onTouch(View v, MotionEvent e) {
            //     int action = e.getActionMasked();
            //     // a two-finger tap goes back to the Thor layout (its button is on the hidden panel)
            //     if (action == MotionEvent.ACTION_POINTER_DOWN && e.getPointerCount() == 2) {
            //         nativeTouch(false, 0, 0);
            //         setLayout(0);
            //         return true;
            //     }
            //     boolean down = action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_MOVE
            //             || action == MotionEvent.ACTION_POINTER_DOWN;
            //     // the native side draws the 256x192 screen centred at the largest whole scale
            //     int scale = Math.max(1, Math.min(v.getWidth() / 256, v.getHeight() / 192));
            //     int x0 = (v.getWidth() - 256 * scale) / 2, y0 = (v.getHeight() - 192 * scale) / 2;
            //     int x = (int) ((e.getX() - x0) / scale), y = (int) ((e.getY() - y0) / scale);
            //     nativeTouch(down, Math.max(0, Math.min(255, x)), Math.max(0, Math.min(191, y)));
            //     return true;
            // } });
            // root.addView(dsView, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
            //         ViewGroup.LayoutParams.MATCH_PARENT));

            panel = buildPanel();
            root.addView(panel, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));
            setContentView(root);
            // showLayout();  // superseded 2026-12-24: no window at all in single screen mode (setTopOnly)
            // the gamepad stays with the activity
            getWindow().addFlags(WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE);
        }

        boolean showBook(String rows) {
            if (root == null) return false;
            closeBook();
            book = new BookView(getContext(), rows, new Runnable() { @Override public void run() { closeBook(); } },
                    new BookView.Fight() { @Override public void run(int entry) { fightAgain(entry); } });
            root.addView(book, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));
            return true;
        }

        void closeBook() {
            if (book != null) root.removeView(book);
            book = null;
        }

        // Superseded 2026-12-24 (GitHub issue 2): setTopOnly closes the window instead.
        // void showLayout() {
        //     if (panel == null) return;
        //     panel.setVisibility(!topOnly ? View.VISIBLE : View.GONE);
        // }

        private View buildPanel() {
            Context c = getContext();
            FrameLayout p = new FrameLayout(c);
            // the minimap (drawn by the native side on this surface) and the battle's menu as
            // touch buttons sit in the windows the panel leaves for them
            final SurfaceView mapView = new SurfaceView(c);
            mapView.getHolder().addCallback(new SurfaceCallback(1));
            final BattlePad pad = new BattlePad(c);
            pad.setVisibility(View.GONE);
            final boolean[] topMap = {getPreferences(MODE_PRIVATE).getBoolean("topMap", true)};
            nativeSetTopMap(topMap[0]);
            final PanelView panelView = new PanelView(c, new PanelView.Host() {
                @Override public boolean started() { return started; }
                @Override public void hold(int key, boolean down) {
                    if (down) panelKeys |= key;
                    else panelKeys &= ~key;
                    sendKeys();
                }
                @Override public boolean fast() { return fast; }
                @Override public void toggleFast() { setFast(!fast); }
                @Override public boolean topMap() { return topMap[0]; }
                @Override public void toggleTopMap() {
                    topMap[0] = !topMap[0];
                    nativeSetTopMap(topMap[0]);
                    getPreferences(MODE_PRIVATE).edit().putBoolean("topMap", topMap[0]).apply();
                }
                @Override public void openBook() { openBestiary(); }
                @Override public void openSettings() { MainActivity.this.openSettings(); }
                @Override public void place(RectF map, RectF battle) {
                    fit(mapView, map);
                    fit(pad, battle);
                }
            });
            p.addView(panelView, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));
            p.addView(mapView, new FrameLayout.LayoutParams(1, 1));
            p.addView(pad, new FrameLayout.LayoutParams(1, 1));
            pad.setListener(new BattlePad.Listener() { @Override public void onBattle(boolean inBattle) {
                pad.setVisibility(inBattle ? View.VISIBLE : View.GONE);
                mapView.setVisibility(inBattle ? View.INVISIBLE : View.VISIBLE);
                panelView.setBattle(inBattle);
            } });
            return p;
        }

        /** Moves v over r (view pixels of the panel); an empty r leaves it 1x1 in the corner. */
        private void fit(final View v, RectF r) {
            final FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(Math.max(1, Math.round(r.width())),
                    Math.max(1, Math.round(r.height())));
            lp.leftMargin = Math.round(r.left);
            lp.topMargin = Math.round(r.top);
            v.post(new Runnable() { @Override public void run() { v.setLayoutParams(lp); } });
        }
    }

    // The surfaces: 0 the top display's view, 1 the panel's minimap
    private final class SurfaceCallback implements SurfaceHolder.Callback {
        private final int which;
        SurfaceCallback(int which) { this.which = which; }
        @Override public void surfaceCreated(SurfaceHolder h) { nativeSetSurface(which, h.getSurface()); }
        @Override public void surfaceChanged(SurfaceHolder h, int f, int w, int hh) { nativeSetSurface(which, h.getSurface()); }
        @Override public void surfaceDestroyed(SurfaceHolder h) { nativeSetSurface(which, null); }
    }

    /* ── buttons: A B Select Start Right Left Up Down R L X Y ── */

    private void sendKeys() {
        if (started) nativeSetKeys(keys | stickKeys | panelKeys);
    }

    // Settings > Controls > Buttons: the controller's button (an Android key code) for each of
    // the game's, in SettingsActivity.BUTTON_ROWS' order
    private static final int[] BIND_MASKS = { A, B, X, Y, L, R, START, SELECT };
    private final int[] bind = { KeyEvent.KEYCODE_BUTTON_A, KeyEvent.KEYCODE_BUTTON_B, KeyEvent.KEYCODE_BUTTON_X,
            KeyEvent.KEYCODE_BUTTON_Y, KeyEvent.KEYCODE_BUTTON_L1, KeyEvent.KEYCODE_BUTTON_R1,
            KeyEvent.KEYCODE_BUTTON_START, KeyEvent.KEYCODE_BUTTON_SELECT };
    private boolean l2Held, r2Held;  // the triggers as buttons (pressed past 60%, let go under 30%)

    private int mapKey(int code) {
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_RIGHT: return RIGHT;
            case KeyEvent.KEYCODE_DPAD_LEFT: return LEFT;
            case KeyEvent.KEYCODE_DPAD_UP: return UP;
            case KeyEvent.KEYCODE_DPAD_DOWN: return DOWN;
        }
        int k = 0;
        for (int i = 0; i < bind.length; i++) if (bind[i] != 0 && bind[i] == code) k |= BIND_MASKS[i];
        return k;
    }

    /** A trigger pressed or let go, as a button of the game's when one is bound to it. */
    private void triggerKey(int code, boolean down) {
        if (code == ffButton || code == runButton) return;  // (theirs: handled where the axes are read)
        int k = mapKey(code);
        if (k == 0) return;
        if (down) keys |= k;
        else keys &= ~k;
        sendKeys();
    }

    @Override
    public boolean onKeyDown(int code, KeyEvent e) {
        if (bookKey(code, true)) return true;
        if (code == KeyEvent.KEYCODE_BACK) {  // the Thor's Back button: the app's settings
            if (e.getRepeatCount() == 0) openSettings();
            return true;
        }
        if (code == ffButton && started) {
            fastButton(true);
            return true;
        }
        if (code == runButton && started) {
            runButton(true);
            return true;
        }
        // the right stick's click opens the settings, as on the PC, unless it is bound to something
        if (code == KeyEvent.KEYCODE_BUTTON_THUMBR && mapKey(code) == 0) {
            if (e.getRepeatCount() == 0) openSettings();
            return true;
        }
        if (started && isShoulder(code) && HudView.battleNow) {  // the battle speed, not the game's L/R
            if (e.getRepeatCount() == 0) stepBattleSpeed(code == KeyEvent.KEYCODE_BUTTON_R1 ? 1 : -1);
            return true;
        }
        // (the triggers are read as axes: triggerKey)
        if (code == KeyEvent.KEYCODE_BUTTON_L2 || code == KeyEvent.KEYCODE_BUTTON_R2) return true;
        int k = mapKey(code);
        if (k == 0 || !started) return super.onKeyDown(code, e);
        keys |= k;
        sendKeys();
        return true;
    }

    @Override
    public boolean onKeyUp(int code, KeyEvent e) {
        if (bookKey(code, false)) return true;
        if (code == KeyEvent.KEYCODE_BACK) return true;
        if (code == ffButton && started) {
            fastButton(false);
            return true;
        }
        if (code == runButton && started) {
            runButton(false);
            return true;
        }
        if (started && isShoulder(code) && HudView.battleNow && (keys & mapKey(code)) == 0) return true;
        if (code == KeyEvent.KEYCODE_BUTTON_L2 || code == KeyEvent.KEYCODE_BUTTON_R2) return true;
        int k = mapKey(code);
        if (k == 0 || !started) return super.onKeyUp(code, e);
        keys &= ~k;
        sendKeys();
        return true;
    }

    private int stickDevice = -1;  // the controller rightStickRxRy() looked at last
    private boolean stickRxRy;

    /**
     * Where this controller has its right stick. Android puts it on Z and RZ when it knows the
     * controller. One it does not know keeps its own axes: an Xbox controller's right stick is
     * then RX and RY (Z and RZ are its triggers), a PlayStation one's still Z and RZ.
     */
    private boolean rightStickRxRy(InputDevice d) {
        if (d == null) return false;
        if (d.getId() == stickDevice) return stickRxRy;
        int src = InputDevice.SOURCE_JOYSTICK;
        boolean r = d.getMotionRange(MotionEvent.AXIS_RX, src) != null && d.getMotionRange(MotionEvent.AXIS_RY, src) != null;
        boolean z = d.getMotionRange(MotionEvent.AXIS_Z, src) != null && d.getMotionRange(MotionEvent.AXIS_RZ, src) != null;
        stickDevice = d.getId();
        stickRxRy = r && (!z || d.getVendorId() == 0x045e);  // (0x045e: Microsoft)
        return stickRxRy;
    }

    /** How far a trigger is pressed (0 to 1), wherever this controller has it. */
    private float trigger(MotionEvent e, boolean right) {
        float t = Math.max(e.getAxisValue(right ? MotionEvent.AXIS_RTRIGGER : MotionEvent.AXIS_LTRIGGER),
                e.getAxisValue(right ? MotionEvent.AXIS_GAS : MotionEvent.AXIS_BRAKE));
        if (!rightStickRxRy(e.getDevice())) return t;
        // (Z and RZ go from -1 to 1; 0 is also what they read before their first move)
        return Math.max(t, (e.getAxisValue(right ? MotionEvent.AXIS_RZ : MotionEvent.AXIS_Z) + 1) / 2);
    }

    /**
     * The D-pad (as a hat) and the left stick move; the right stick, pushed
     * left or right, turns the camera like L and R; up and down zoom in and out.
     */
    @Override
    public boolean onGenericMotionEvent(MotionEvent e) {
        if (!started || (e.getSource() & InputDevice.SOURCE_JOYSTICK) == 0) return super.onGenericMotionEvent(e);
        float hx = e.getAxisValue(MotionEvent.AXIS_HAT_X), hy = e.getAxisValue(MotionEvent.AXIS_HAT_Y);
        float sx = e.getAxisValue(MotionEvent.AXIS_X), sy = e.getAxisValue(MotionEvent.AXIS_Y);
        boolean rxry = rightStickRxRy(e.getDevice());
        float rx = e.getAxisValue(rxry ? MotionEvent.AXIS_RX : MotionEvent.AXIS_Z);
        float ry = e.getAxisValue(rxry ? MotionEvent.AXIS_RY : MotionEvent.AXIS_RZ);
        if (ffButton == KeyEvent.KEYCODE_BUTTON_R2 || ffButton == KeyEvent.KEYCODE_BUTTON_L2) {
            boolean right = ffButton == KeyEvent.KEYCODE_BUTTON_R2;
            float t = trigger(e, right);
            boolean held = triggerHeld ? t >= 0.3f : t > 0.6f;  // pressed past 60%, let go under 30%
            if (held != triggerHeld) {
                triggerHeld = held;
                fastButton(held);
            }
        }
        if (runButton == KeyEvent.KEYCODE_BUTTON_R2 || runButton == KeyEvent.KEYCODE_BUTTON_L2) {
            boolean right = runButton == KeyEvent.KEYCODE_BUTTON_R2;
            float t = trigger(e, right);
            boolean held = runTriggerHeld ? t >= 0.3f : t > 0.6f;
            if (held != runTriggerHeld) {
                runTriggerHeld = held;
                runButton(held);
            }
        }
        {  // the triggers as buttons (Settings > Controls > Buttons)
            float lt = trigger(e, false);
            float rt = trigger(e, true);
            boolean l = l2Held ? lt >= 0.3f : lt > 0.6f, r = r2Held ? rt >= 0.3f : rt > 0.6f;
            if (l != l2Held) {
                l2Held = l;
                triggerKey(KeyEvent.KEYCODE_BUTTON_L2, l);
            }
            if (r != r2Held) {
                r2Held = r;
                triggerKey(KeyEvent.KEYCODE_BUTTON_R2, r);
            }
        }
        if (bottom != null && bottom.book != null) {  // the D-pad scrolls the monster book
            if (Math.abs(hy) > 0.5f) bottom.book.move(hy > 0 ? 1 : -1);
            stickKeys = 0;
            sendKeys();
            return true;
        }
        nativeSetZoom(ry);
        if (Math.abs(sx) > Math.abs(hx)) hx = sx;
        if (Math.abs(sy) > Math.abs(hy)) hy = sy;
        int k = 0;
        if (hx > 0.5f) k |= RIGHT;
        if (hx < -0.5f) k |= LEFT;
        if (hy < -0.5f) k |= UP;
        if (hy > 0.5f) k |= DOWN;
        if (rx < -0.5f) k |= L;
        if (rx > 0.5f) k |= R;
        stickKeys = k;
        sendKeys();
        return true;
    }
}
