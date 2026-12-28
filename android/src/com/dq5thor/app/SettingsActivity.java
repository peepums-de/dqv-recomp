package com.dq5thor.app;

import android.app.Activity;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.os.Build;
import android.os.Bundle;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.RandomAccessFile;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Map;
import java.util.TreeMap;

/**
 * The app's settings in the game's own look (its window frames, font and
 * gold pointer, over the paused game, dimmed): a main page of links to pages
 * of rows, each row a choice among a few values (or a link to another
 * screen). Opened from inside the game too (the modded ROM's Misc > Settings
 * and the title menu's Settings row, MainActivity.nativeTakeSettings): then,
 * with an adventure log loaded, the game's own three settings come first, in
 * its words. D-pad up and down pick a row, left and right (or A, or a tap)
 * change it, B goes back a page, then to the game. Values live in the
 * "enhancements" preferences and reach the game in MainActivity.applySettings
 * (the game waits meanwhile); the game's own three through
 * MainActivity.nativeGameOption.
 */
public class SettingsActivity extends Activity {
    static final String PREFS = "enhancements";
    /** The game's words for its own three rows ("speed\tbgm\tse\tfast\tslow\tlow\thigh"), when it asked. */
    static final String EXTRA_GAME_WORDS = "gameWords";

    /** A setting: its preference key, the values stored and their labels. */
    static final class Row {
        final String key, title;
        final int[] values;
        final String[] labels;
        final int initial;  // index of the default

        Row(String key, String title, int initial, int[] values, String... labels) {
            this.key = key;
            this.title = title;
            this.initial = initial;
            this.values = values;
            this.labels = labels;
        }

        int get(SharedPreferences p) {
            int v = p.getInt(key, values[initial]);
            for (int i = 0; i < values.length; i++) if (values[i] == v) return v;
            return values[initial];
        }
    }

    private static final int[] PERCENT = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
    private static final String[] PERCENT_LABELS = { "Off", "10%", "20%", "30%", "40%", "50%", "60%", "70%",
            "80%", "90%", "100%" };

    static final Row HAPTICS = new Row("haptics", "Vibration", 2, new int[] { 0, 1, 2, 3 }, Haptics.LABELS);
    static final Row MUSIC = new Row("music", "Overall music volume", 10, PERCENT, PERCENT_LABELS);
    static final Row EFFECTS = new Row("effects", "Overall sound effects volume", 10, PERCENT, PERCENT_LABELS);
    static final Row FAST_MUSIC = new Row("fastMusic", "Music while fast-forwarding", 1, new int[] { 100, 30, 0 },
            "Normal", "Quiet", "Off");

    static final Row TEXT_SPEED = new Row("textSpeed", "Text speed", 0, new int[] { 1, 2, 4, 8 },
            "Normal", "Fast", "Faster", "Instant");

    static final Row MESSAGE_TEXT = new Row("messageText", "Message text size", 0, new int[] { 0, 1, 2 },
            "Normal", "Large", "Largest");

    static final Row ZOOM = new Row("zoom", "Camera zoom (right stick)", 1, new int[] { 80, 100, 130, 160, 200 },
            "Close", "Normal", "Far", "Farther", "Farthest");
    static final Row TILT = new Row("tilt", "Camera angle", 2, new int[] { -20, -10, 0, 10, 20 },
            "Lowest", "Low", "Normal", "High", "Higher");
    static final Row DEPTH_OF_FIELD = new Row("dof", "Depth of field (soft background)", 1, new int[] { 0, 1 },
            "Off", "On");
    // towns (town.cpp): L/R turning eased in and out, and past the map's limits
    static final Row SMOOTH_TURN = new Row("smoothTurn", "Camera turning (L/R)", 1, new int[] { 0, 1 },
            "Original", "Smooth");
    static final Row FREE_TURN = new Row("freeTurn", "Turn past the map's limits", 0, new int[] { 0, 1 },
            "Off", "On");
    // the game's "!" over the leader when the party has new things to say (town.cpp)
    static final Row TALK_MARK = new Row("talkMark", "Party talk mark (!)", 1, new int[] { 0, 1 }, "Off", "On");
    // battles: the round's turn order with faces along the top (turns.cpp)
    static final Row TURN_ORDER = new Row("turnOrder", "Battle turn order", 1, new int[] { 0, 1 }, "Off", "On");
    // the party seen from behind along the bottom of the battlefield (HudView, turns.cpp)
    static final Row BATTLE_PARTY = new Row("battleParty", "Party on the battlefield", 1, new int[] { 0, 1 },
            "Off", "On");
    // battles run faster, apart from fast-forward; L/R change it during a battle (main_android.cpp)
    static final Row BATTLE_SPEED = new Row("battleSpeed", "Battle speed (L/R in a battle)", 0,
            new int[] { 1, 2, 3, 4 }, "Normal", "Fast", "Very fast", "Ultra-fast");
    // the run button (values are Android key codes) and its speed, percent of walking (town.cpp)
    static final Row RUN_BUTTON = new Row("runButton", "Run button", 1,
            new int[] { 0, KeyEvent.KEYCODE_BUTTON_L2, KeyEvent.KEYCODE_BUTTON_R2, KeyEvent.KEYCODE_BUTTON_THUMBL,
                    KeyEvent.KEYCODE_BUTTON_THUMBR },
            "Off", "L2", "R2", "L3 (left stick press)", "R3 (right stick press)");
    static final Row RUN_MODE = new Row("runMode", "Run button works", 0, new int[] { 0, 1 },
            "While held", "Press to switch");
    static final Row RUN_SPEED = new Row("runSpeed", "Run speed", 1, new int[] { 150, 175, 200, 225 },
            "1.5x", "1.75x", "2x", "2.25x");
    // the game's water drawn anew (waves, sun, shore, foam) in the HD view (gx3d)
    static final Row WATER = new Row("water", "HD water", 1, new int[] { 0, 1 }, "Off", "On");
    static final Row WATER_REFLECTIONS = new Row("waterReflections", "Water reflections", 1, new int[] { 0, 1 },
            "Off", "On");

    static final Row ALWAYS_DROPS = new Row("alwaysDrops", "Show drops not seen yet", 0, new int[] { 0, 1 },
            "Off", "On");
    static final Row EQUIP_SORT = new Row("equipSort", "Auto-sort equipment", 1, new int[] { 0, 1 },
            "Off", "On");

    // random battles: how often the game's countdown to one runs (encount.cpp's exec)
    static final Row ENCOUNTERS = new Row("encounters", "Random battles", 2, new int[] { 0, 1, 2, 3 },
            "Off", "Half", "Normal", "Double");
    static final Row EXP = new Row("expMult", "Experience from battles", 0, new int[] { 1, 2, 3, 5 },
            "Normal", "x2", "x3", "x5");
    static final Row GOLD = new Row("goldMult", "Gold from battles", 0, new int[] { 1, 2, 3, 5 },
            "Normal", "x2", "x3", "x5");
    static final Row HEAL_ON_LEVEL = new Row("healOnLevel", "Heal on level up", 0, new int[] { 0, 1 }, "Off", "On");
    // a controller button for fast-forward (values are Android key codes), as the panel's Fast button
    static final Row FF_BUTTON = new Row("ffButton", "Fast-forward button", 1,
            new int[] { 0, KeyEvent.KEYCODE_BUTTON_R2, KeyEvent.KEYCODE_BUTTON_L2, KeyEvent.KEYCODE_BUTTON_THUMBR,
                    KeyEvent.KEYCODE_BUTTON_THUMBL },
            "Off", "R2", "L2", "R3 (right stick press)", "L3 (left stick press)");
    static final Row FF_MODE = new Row("ffMode", "Fast-forward button works", 0, new int[] { 0, 1 },
            "Press to switch", "While held");

    // the bottom display: the panel, or left to the system (whatever else is on it)
    static final Row SCREENS = new Row("screens", "Screens", 0, new int[] { 0, 1 }, "Both", "Top only");
    // the game's state as its debug page shows it (map, exit, walk counter, times), over the game
    static final Row GAME_INFO = new Row("gameInfo", "Game info (debug)", 0, new int[] { 0, 1 }, "Off", "On");

    // cheats kept up by the game thread once a frame (enhance.cpp)
    static final Row INFINITE_HP = new Row("infiniteHp", "Infinite HP", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row INFINITE_MP = new Row("infiniteMp", "Infinite MP", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row INFINITE_GOLD = new Row("infiniteGold", "Infinite gold", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row WEAK_MONSTERS = new Row("weakMonsters", "Monsters at 1 HP", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row INFINITE_TOKENS = new Row("infiniteTokens", "Infinite casino tokens", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row ALWAYS_FLEE = new Row("alwaysFlee", "Always run away (not from bosses)", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row ALWAYS_DROP = new Row("alwaysDrop", "Monsters always drop their item", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row ALWAYS_JOIN = new Row("alwaysJoin", "Monsters always want to join", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row ALWAYS_FIRST = new Row("alwaysFirst", "Always strike first", 0, new int[] { 0, 1 }, "Off", "On");
    static final Row THROUGH_WALLS = new Row("throughWalls", "Walk through walls (towns)", 0, new int[] { 0, 1 }, "Off", "On");
    /** The cheat switches, in the order of their bits (play::CHEAT_* in rt.h) */
    static final Row[] CHEAT_ROWS = { INFINITE_HP, INFINITE_MP, INFINITE_GOLD, WEAK_MONSTERS, INFINITE_TOKENS, ALWAYS_FLEE,
            ALWAYS_DROP, ALWAYS_JOIN, ALWAYS_FIRST, THROUGH_WALLS };

    /** A row that does something once (MainActivity.nativeCheatAction), done when the game runs again. */
    static final class Action {
        final String title, done;
        final int what;

        Action(String title, int what, String done) {
            this.title = title;
            this.what = what;
            this.done = done;
        }
    }

    /** A row that opens another page or screen. */
    static final class Link {
        final String title;
        final Object target;  // an Object[] page, or a Class to start

        Link(String title, Object target) {
            this.title = title;
            this.target = target;
        }
    }

    /** A row of Settings > General: something done to the game's files or the app (general()). */
    static final class Task {
        final String title;
        final int what;

        Task(String title, int what) {
            this.title = title;
            this.what = what;
        }
    }

    /**
     * One of the game's own settings (its Settings screen's rows, kept in the
     * adventure log: 0 battle message speed, 1 BGM volume, 2 SE volume), 0-4
     * as five steps between its two ends, in the game's words.
     */
    static final class GameRow {
        final int which;
        final String title, low, high;

        GameRow(int which, String title, String low, String high) {
            this.which = which;
            this.title = title;
            this.low = low;
            this.high = high;
        }
    }

    static final Object[] GAMEPLAY = { TEXT_SPEED, MESSAGE_TEXT, ENCOUNTERS, EXP, GOLD, HEAL_ON_LEVEL, ALWAYS_DROPS, EQUIP_SORT,
            TALK_MARK, TURN_ORDER, BATTLE_PARTY, BATTLE_SPEED };
    static final Object[] SOUND = { HAPTICS, MUSIC, EFFECTS, FAST_MUSIC };
    // rooms lit by their windows and flames, the open air by a sun, with shadows (gx3d::hd_lighting)
    static final Row HD_LIGHTING = new Row("hdLighting", "Lighting and shadows (experimental)", 0, new int[] { 0, 1 }, "Off", "On");
    static final Object[] CAMERA = { ZOOM, TILT, SMOOTH_TURN, FREE_TURN };
    static final Object[] PICTURE = { DEPTH_OF_FIELD, WATER, WATER_REFLECTIONS, HD_LIGHTING };
    // Controls > Buttons (the owner, 2026-11-12): the controller's button that presses each of
    // the game's (values are Android key codes; MainActivity.mapKey). The D-pad and the left
    // stick move, the right stick turns and zooms, Back opens these settings: those are fixed.
    private static final int[] PAD_BUTTONS = { 0, KeyEvent.KEYCODE_BUTTON_A, KeyEvent.KEYCODE_BUTTON_B,
            KeyEvent.KEYCODE_BUTTON_X, KeyEvent.KEYCODE_BUTTON_Y, KeyEvent.KEYCODE_BUTTON_L1, KeyEvent.KEYCODE_BUTTON_R1,
            KeyEvent.KEYCODE_BUTTON_L2, KeyEvent.KEYCODE_BUTTON_R2, KeyEvent.KEYCODE_BUTTON_THUMBL,
            KeyEvent.KEYCODE_BUTTON_THUMBR, KeyEvent.KEYCODE_BUTTON_START, KeyEvent.KEYCODE_BUTTON_SELECT };
    private static final String[] PAD_LABELS = { "None", "A", "B", "X", "Y", "L1", "R1", "L2", "R2",
            "L3 (left stick press)", "R3 (right stick press)", "Start", "Select" };
    static final Row BTN_A = new Row("btnA", "The game's A (confirm, talk)", 1, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_B = new Row("btnB", "The game's B (cancel)", 2, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_X = new Row("btnX", "The game's X (menu)", 3, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_Y = new Row("btnY", "The game's Y (large map)", 4, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_L = new Row("btnL", "The game's L (turn the camera)", 5, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_R = new Row("btnR", "The game's R (turn the camera)", 6, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_START = new Row("btnStart", "The game's Start", 11, PAD_BUTTONS, PAD_LABELS);
    static final Row BTN_SELECT = new Row("btnSelect", "The game's Select", 12, PAD_BUTTONS, PAD_LABELS);
    // (in the order of MainActivity.BIND_MASKS)
    static final Row[] BUTTON_ROWS = { BTN_A, BTN_B, BTN_X, BTN_Y, BTN_L, BTN_R, BTN_START, BTN_SELECT };
    static final Object[] BUTTONS = { BTN_A, BTN_B, BTN_X, BTN_Y, BTN_L, BTN_R, BTN_START, BTN_SELECT };
    static final Object[] CONTROLS = { new Link("Buttons", BUTTONS), FF_BUTTON, FF_MODE, RUN_BUTTON, RUN_MODE, RUN_SPEED };
    static final Object[] BATTLE_CHEATS = { WEAK_MONSTERS, ALWAYS_FLEE, ALWAYS_DROP, ALWAYS_JOIN, ALWAYS_FIRST };
    // the world time (enhance.cpp CHEAT_MORNING..): the game turns its day and night from it
    static final Object[] TIME_OF_DAY = { new Action("Morning", 3, "It will be morning"),
            new Action("Day", 4, "It will be day"), new Action("Evening", 5, "It will be evening"),
            new Action("Night", 6, "It will be night") };
    static final Object[] CHEATS = { new Link("Give items", GiveItemActivity.class), new Link("Travel", TravelActivity.class),
            new Link("Rename the hero", RenameActivity.class), INFINITE_HP, INFINITE_MP, INFINITE_GOLD, INFINITE_TOKENS, THROUGH_WALLS,
            new Action("Full heal now", 1, "The party will be healed"),
            new Action("EXP to the next level", 2, "Done: the party levels up after the next battle"),
            new Link("Battle cheats", BATTLE_CHEATS), new Link("Time of day", TIME_OF_DAY) };
    // Settings > General (docs/RELEASE.md 3.3, 3.4, 5.2), as the PC's (pc/host/general.cpp)
    private static final int T_EXPORT = 0, T_IMPORT = 1, T_REPORT = 2, T_SETUP = 3, T_UPDATE = 4;
    static final Object[] GENERAL = { new Task("Export your save", T_EXPORT), new Task("Import a save", T_IMPORT),
            new Task("Copy a bug report", T_REPORT), new Task("Run the setup again", T_SETUP),
            new Task("Check for updates", T_UPDATE), GAME_INFO };
    static final Object[] MAIN = { new Link("Gameplay", GAMEPLAY), new Link("Controls", CONTROLS),
            new Link("Sound and vibration", SOUND), new Link("Camera", CAMERA), new Link("Picture", PICTURE), new Link("Cheats", CHEATS),
            new Link("Monster book", BestiaryActivity.class), new Link("RetroAchievements", RetroAchievementsActivity.class), new Link("General", GENERAL), SCREENS };
    private static final String[] PAGE_TITLES = { "Settings", "Gameplay", "Controls", "Sound and vibration", "Camera", "Picture",
            "Cheats", "Battle cheats", "Time of day", "Buttons", "General" };
    private static final Object[][] PAGES = { MAIN, GAMEPLAY, CONTROLS, SOUND, CAMERA, PICTURE, CHEATS, BATTLE_CHEATS,
            TIME_OF_DAY, BUTTONS, GENERAL };
    // the three rows' names in the app's words, their ends in the game's when it gave them
    private static final String[] GAME_WORDS = { "Battle message speed", "Music volume", "Sound effects volume", "Fast", "Slow",
            "Low", "High" };

    private SharedPreferences prefs;
    private PageView view;
    private int selected;
    private Object[] page = MAIN;  // the rows shown
    private Object[] main = MAIN;  // the main page: the game's three rows first with an adventure log loaded
    private int mainSelected;  // where the main page was left
    private int cheatsSelected;  // where the Cheats page was left for its battle page

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        prefs = getSharedPreferences(PREFS, MODE_PRIVATE);
        // the game's own three rows (its log keeps them: none on the title)
        String words = getIntent().getStringExtra(EXTRA_GAME_WORDS);
        if (!MainActivity.nativeHeroName().isEmpty()) {
            String[] w = words == null ? new String[0] : words.split("\t", -1);
            String[] g = new String[GAME_WORDS.length];
            for (int i = 0; i < g.length; i++) g[i] = i > 2 && i < w.length && !w[i].trim().isEmpty() ? w[i].trim() : GAME_WORDS[i];
            main = new Object[MAIN.length + 3];
            main[0] = new GameRow(0, g[0], g[3], g[4]);
            main[1] = new GameRow(1, g[1], g[5], g[6]);
            main[2] = new GameRow(2, g[2], g[5], g[6]);
            System.arraycopy(MAIN, 0, main, 3, MAIN.length);
        }
        view = new PageView(this);
        setContentView(view);
        open(main, 0);
    }

    /** Shows a page, the row at `at` selected. */
    private void open(Object[] p, int at) {
        page = p;
        selected = Math.max(0, Math.min(p.length - 1, at));
        view.first = 0;
        view.invalidate();
    }

    @Override
    protected void onResume() {
        super.onResume();
        MainActivity.hideSystemBars(getWindow());
        Updater.resumed(this);
        if (view != null) view.setVisibility(View.VISIBLE);
        if (view != null) view.invalidate();  // (back from another screen: values may have changed)
    }

    private String title(Object[] p) {
        if (p == main) return "Settings";
        for (int i = 0; i < PAGES.length; i++) if (PAGES[i] == p) return PAGE_TITLES[i];
        return "Settings";
    }

    private void change(int i, int step) {
        Object o = page[i];
        if (o instanceof Link) {
            if (step > 0) follow((Link) o);
        } else if (o instanceof Action) {
            if (step > 0) {
                Action a = (Action) o;
                MainActivity.nativeCheatAction(a.what);
                Note.show(this, a.done);
            }
        } else if (o instanceof Task) {
            if (step > 0) general(((Task) o).what);
        } else if (o instanceof GameRow) {  // (0-4, no wrap, as the game's screen)
            GameRow g = (GameRow) o;
            int v = MainActivity.nativeGameOption(g.which, -1) + step;
            if (v >= 0 && v <= 4) MainActivity.nativeGameOption(g.which, v);
        } else {
            Row r = (Row) o;
            int v = r.get(prefs), k = 0;
            while (r.values[k] != v) k++;
            k = (k + step + r.values.length) % r.values.length;
            prefs.edit().putInt(r.key, r.values[k]).apply();
            if (r == SCREENS) MainActivity.screensChanged();
        }
        view.invalidate();
    }

    /** Keys before the views see them. */
    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        if (e.getKeyCode() == KeyEvent.KEYCODE_BUTTON_THUMBR && e.getRepeatCount() > 0) return true;  // (still held from the game)
        if (e.getAction() == KeyEvent.ACTION_DOWN && onKey(e.getKeyCode())) return true;
        if (e.getAction() == KeyEvent.ACTION_UP && handles(e.getKeyCode())) return true;
        return super.dispatchKeyEvent(e);
    }

    private static boolean handles(int code) {
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_UP:
            case KeyEvent.KEYCODE_DPAD_DOWN:
            case KeyEvent.KEYCODE_DPAD_LEFT:
            case KeyEvent.KEYCODE_DPAD_RIGHT:
            case KeyEvent.KEYCODE_BUTTON_A:
            case KeyEvent.KEYCODE_DPAD_CENTER:
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_BACK:
                return true;
            default:
                return false;
        }
    }

    private boolean onKey(int code) {
        int n = page.length;
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_UP:  // (the game's menus wrap)
                selected = (selected + n - 1) % n;
                view.invalidate();
                return true;
            case KeyEvent.KEYCODE_DPAD_DOWN:
                selected = (selected + 1) % n;
                view.invalidate();
                return true;
            case KeyEvent.KEYCODE_DPAD_LEFT:
                change(selected, -1);
                return true;
            case KeyEvent.KEYCODE_DPAD_RIGHT:
                change(selected, 1);
                return true;
            case KeyEvent.KEYCODE_BUTTON_A:
            case KeyEvent.KEYCODE_DPAD_CENTER:
                if (!(page[selected] instanceof GameRow)) change(selected, 1);  // (left and right change those)
                return true;
            case KeyEvent.KEYCODE_BUTTON_B:
            case KeyEvent.KEYCODE_BACK:  // the Thor's Back button too
                if (page == BATTLE_CHEATS || page == TIME_OF_DAY) open(CHEATS, cheatsSelected);
                else if (page != main) open(main, mainSelected);
                else finish();
                return true;
            case KeyEvent.KEYCODE_BUTTON_THUMBR:  // (it opened them)
                finish();
                return true;
            default:
                return false;
        }
    }

    private void follow(Link l) {
        if (l.target instanceof Object[]) {
            if (page == main) mainSelected = selected;
            else cheatsSelected = selected;
            open((Object[]) l.target, 0);
        } else {
            view.setVisibility(View.INVISIBLE);  // (the page over the game, not over this one; back in onResume)
            android.content.Intent i = new android.content.Intent(this, (Class<?>) l.target);
            if (l.target == BestiaryActivity.class) i.putExtra(BestiaryActivity.EXTRA_ROWS, MainActivity.nativeBestiary());
            startActivity(i);
        }
    }

    private static final int EXPORT_SAVE = 41;
    private int askedWhat = -1;  // the task that asked "press again" ...
    private long askedAt;        // ... and when

    private void toast(String s) {
        Note.show(this, s, true);
    }

    private void general(int what) {
        File sav = new File(getExternalFilesDir(null), "dqv.sav");
        switch (what) {
            case T_EXPORT: {
                if (!sav.exists()) {
                    toast("There is no save yet: save in the game first");
                    return;
                }
                Intent i = new Intent(Intent.ACTION_CREATE_DOCUMENT);
                i.addCategory(Intent.CATEGORY_OPENABLE);
                i.setType("application/octet-stream");
                i.putExtra(Intent.EXTRA_TITLE, SetupActivity.nativeSaveName());
                try {
                    startActivityForResult(i, EXPORT_SAVE);
                } catch (android.content.ActivityNotFoundException e) {
                    toast("This device has no file picker");
                }
                return;
            }
            case T_IMPORT:
            case T_SETUP: {
                // the game closes for the setup (a save imported while it runs would be written over)
                long now = android.os.SystemClock.uptimeMillis();
                if (askedWhat != what || now - askedAt > 5000) {
                    askedWhat = what;
                    askedAt = now;
                    toast("Press again to close the game and open the setup (unsaved progress is lost)");
                    return;
                }
                RestartActivity.restart(this, what == T_IMPORT ? SetupActivity.PAGE_SAVE : SetupActivity.PAGE_WELCOME);
                return;
            }
            case T_UPDATE:
                Updater.checkNow(this);
                return;
            case T_REPORT: {
                ClipboardManager cb = (ClipboardManager) getSystemService(CLIPBOARD_SERVICE);
                cb.setPrimaryClip(ClipData.newPlainText("Dragon Quest V Recompiled bug report", bugReport()));
                toast("A bug report is on the clipboard: paste it into your report");
                return;
            }
        }
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request != EXPORT_SAVE || result != RESULT_OK || data == null || data.getData() == null) return;
        File sav = new File(getExternalFilesDir(null), "dqv.sav");
        try (InputStream in = new FileInputStream(sav);
             OutputStream out = getContentResolver().openOutputStream(data.getData(), "w")) {
            if (out == null) throw new IOException();
            byte[] buf = new byte[1 << 16];
            for (int n; (n = in.read(buf)) > 0;) out.write(buf, 0, n);
            toast("Save exported");
        } catch (IOException e) {
            toast("Could not write the save there");
        }
    }

    /** The version, the device, the settings (the RetroAchievements sign-in left out) and the logs */
    private String bugReport() {
        StringBuilder r = new StringBuilder();
        r.append("Dragon Quest V Recompiled ").append(MainActivity.nativeVersion()).append('\n');
        r.append("Android ").append(Build.VERSION.RELEASE).append(" (API ").append(Build.VERSION.SDK_INT).append("), ")
                .append(Build.MANUFACTURER).append(' ').append(Build.MODEL).append('\n');
        r.append("\n--- Settings\n");
        for (Map.Entry<String, ?> e : new TreeMap<>(prefs.getAll()).entrySet())
            r.append(e.getKey()).append(" = ").append(e.getValue()).append('\n');
        File dir = getExternalFilesDir(null);
        r.append("\n--- dqv_log.txt (this run)\n").append(tail(new File(dir, "dqv_log.txt"), 96 << 10));
        String prev = tail(new File(dir, "dqv_log_previous.txt"), 96 << 10);
        if (!prev.isEmpty()) r.append("\n--- dqv_log_previous.txt (the run before)\n").append(prev);
        return r.toString();
    }

    /** The last `max` bytes of a text file (from a line's start), or "" */
    private static String tail(File f, int max) {
        try (RandomAccessFile in = new RandomAccessFile(f, "r")) {
            long len = in.length(), from = Math.max(0, len - max);
            byte[] b = new byte[(int) (len - from)];
            in.seek(from);
            in.readFully(b);
            String t = new String(b, StandardCharsets.UTF_8);
            if (from > 0) {
                int nl = t.indexOf('\n');
                t = "(...)\n" + (nl >= 0 ? t.substring(nl + 1) : t);
            }
            return t;
        } catch (IOException e) {
            return "";
        }
    }

    static int value(Context c, Row r) {
        return r.get(c.getSharedPreferences(PREFS, MODE_PRIVATE));
    }

    static void setValue(Context c, Row r, int v) {
        c.getSharedPreferences(PREFS, MODE_PRIVATE).edit().putInt(r.key, v).apply();
    }

    /**
     * The page as the game draws its menus (as the PC's Settings pages,
     * pc/host/screens.cpp): the scene dimmed, the title in a small window top
     * left, the rows in a window under it (the chosen one gold, with the
     * game's pointer), the keys in a window along the bottom. Sizes in DS
     * pixels, k view pixels each.
     */
    private final class PageView extends View {
        private final GameFont font = GameFont.shared;
        private final Paint p = new Paint();
        private float k = 3, ox, oy;
        private int W, H, lh;
        int first;  // the first row shown
        private final ArrayList<Object[]> shown = new ArrayList<>();  // {index, RectF} of the rows drawn

        PageView(Context c) {
            super(c);
        }

        private float X(float x) { return ox + x * k; }
        private float Y(float y) { return oy + y * k; }
        private RectF R(float x, float y, float w, float h) { return new RectF(X(x), Y(y), X(x + w), Y(y + h)); }

        private float say(String s, float x, float y, int color) {
            font.setColor(color);
            return font.draw(getCanvas(), s, X(x), Y(y), k) / k;
        }

        private Canvas canvas;
        private Canvas getCanvas() { return canvas; }
        private float width(String s) { return font.width(s, k) / k; }

        private void fit(String s, float x, float y, float xr, int color) {
            if (x + width(s) <= xr) {
                say(s, x, y, color);
                return;
            }
            int end = s.length();
            while (end > 1 && x + width(s.substring(0, end) + "...") > xr) end--;
            say(s.substring(0, end) + "...", x, y, color);
        }

        /** A small arrow head (a value's change marks), pointing left or right. */
        private void arrow(float x, float cy, boolean right, int color) {
            p.setColor(color);
            for (int i = 0; i < 4; i++) {
                float col = right ? x + i : x + 3 - i;
                canvas.drawRect(X(col), Y(cy - 3 + i), X(col + 1), Y(cy + 4 - i), p);
            }
        }

        /** The game's five steps: five boxes, the value's lit (with `meter` those below it too: a volume). */
        private void steps(float xr, float cy, int value, boolean chosen, boolean meter) {
            float x = xr - 5 * 9 - 4 * 2;
            for (int i = 0; i < 5; i++, x += 11) {
                RectF r = R(x, cy - 3, 9, 7);
                p.setColor(DqStyle.GREY);
                canvas.drawRect(r, p);
                boolean lit = meter ? i <= value : i == value;
                p.setColor(lit ? (chosen ? DqStyle.GOLD : DqStyle.TEXT) : 0xff303040);
                canvas.drawRect(r.left + k, r.top + k, r.right - k, r.bottom - k, p);
            }
        }

        private String rowTitle(Object o) {
            if (o instanceof Link) return ((Link) o).title;
            if (o instanceof Action) return ((Action) o).title;
            if (o instanceof Task) return ((Task) o).title;
            if (o instanceof GameRow) return ((GameRow) o).title;
            return ((Row) o).title;
        }

        @Override protected void onDraw(Canvas c) {
            canvas = c;
            float w = getWidth(), h = getHeight();
            k = Math.max(1, (float) Math.floor(Math.min(w / 400f, h / 300f)));
            W = (int) (w / k);
            H = (int) (h / k);
            ox = (w - W * k) / 2;
            oy = (h - H * k) / 2;
            lh = font.cellH + 4;
            c.drawColor(0xaa000000);  // the paused game behind, dimmed
            // the page: title window, rows window (as tall as its rows need), hint window
            final float m = 8, th = lh + 10;
            String title = title(page);
            // what the chosen row does
            Object at = page[selected];
            String act = at instanceof Row || at instanceof GameRow ? "Left/Right: change"
                    : at instanceof Link ? "A: open" : "A: do it";
            String hint = "Up/Down: choose   " + act + (page == main ? "   B: back to the game" : "   B: back");
            float ww = Math.min(W - 2 * m, 460f);
            DqStyle.window(c, R(m, m, Math.max(96f, width(title) + 28), th), k, DqStyle.FILL);
            say(title, m + 14, m + 6, DqStyle.TEXT);
            if (page == main) {  // the version, top right
                String v = "Version " + MainActivity.nativeVersion();
                float vw = width(v) + 28;
                DqStyle.window(c, R(W - m - vw, m, vw, th), k, DqStyle.FILL);
                say(v, W - m - vw + 14, m + 6, DqStyle.DIM);
            }
            DqStyle.window(c, R(m, H - m - th, W - 2 * m, th), k, DqStyle.FILL);
            fit(hint, m + 14, H - m - th + 6, W - m - 10, DqStyle.DIM);
            float rowH = lh + 2, top = m + th + 4;
            float bottom = Math.min(H - m - th - 4, top + page.length * rowH + 12);
            DqStyle.window(c, R(m, top, ww, bottom - top), k, DqStyle.FILL);
            float x = m + 6, y = top + 6, rw = ww - 12, rh = bottom - top - 12;
            // the rows that fit, the chosen one in view
            int n = page.length, fitN = Math.max(1, (int) (rh / rowH));
            if (selected < first) first = selected;
            if (selected >= first + fitN) first = selected - fitN + 1;
            first = Math.max(0, Math.min(first, Math.max(0, n - fitN)));
            shown.clear();
            for (int i = first; i < n && i < first + fitN; i++) {
                float rt = y + (i - first) * rowH;
                shown.add(new Object[] {i, R(x, rt, rw, rowH)});
                Object o = page[i];
                boolean on = i == selected;
                float ty = rt + 2, xl = x + 14, xr = x + rw - 8, cy = ty + font.cellH / 2f;
                if (on) DqStyle.pointer(c, X(xl - 3), Y(cy), k);
                say(rowTitle(o), xl, ty, on ? DqStyle.GOLD : DqStyle.TEXT);
                int mark = on ? DqStyle.GOLD : DqStyle.DIM;
                if (o instanceof Row) {  // its value between the change marks
                    Row r = (Row) o;
                    int v = r.get(prefs), kk = 0;
                    while (r.values[kk] != v) kk++;
                    String label = r.labels[kk];
                    arrow(xr - 4, cy, true, mark);
                    float vw = width(label);
                    say(label, xr - 10 - vw, ty, DqStyle.TEXT);
                    arrow(xr - 10 - vw - 10, cy, false, mark);
                } else if (o instanceof GameRow) {  // low end, the five steps, high end (the game's screen)
                    GameRow g = (GameRow) o;
                    float hx = xr - width(g.high);
                    say(g.high, hx, ty, DqStyle.DIM);
                    steps(hx - 6, cy, MainActivity.nativeGameOption(g.which, -1), on, g.which != 0);
                    say(g.low, hx - 6 - 53 - 6 - width(g.low), ty, DqStyle.DIM);
                    // the game's three rows apart from the app's pages
                    if (i == 2 && page == main) DqStyle.divider(c, R(x - 6, rt, rw + 12, lh + 6), k, lh - 1);
                } else if (!(o instanceof Action || o instanceof Task)) {  // (those: the hint says what A does)
                    arrow(xr - 4, cy, true, mark);
                }
            }
            if (n > fitN) {  // where in the list: a thin bar at the right
                float track = rh, bar = Math.max(8f, track * fitN / n);
                float by = y + (track - bar) * first / Math.max(1, n - fitN);
                DqStyle.gauge(c, X(x + rw - 2), Y(by), k, bar * k, 1);
            }
        }

        @Override public boolean onTouchEvent(MotionEvent e) {
            if (e.getActionMasked() != MotionEvent.ACTION_UP) return true;
            for (Object[] s : shown) {  // a tap on a row: chosen and changed (opened)
                if (((RectF) s[1]).contains(e.getX(), e.getY())) {
                    selected = (Integer) s[0];
                    change(selected, 1);
                    return true;
                }
            }
            return true;
        }
    }
}
