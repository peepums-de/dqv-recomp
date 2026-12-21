package com.dq5thor.app;

import android.content.Context;
import android.media.AudioAttributes;
import android.os.SystemClock;
import android.os.VibrationEffect;
import android.os.Vibrator;
import android.util.SparseArray;

/**
 * Haptic pulses for the game's sound effects. The native side queues every
 * sound effect the game starts (sound.cpp, a hook on the decompiled
 * DsSoundPlayer::playSe); a thread here reads the queue and maps the effects
 * for menus, battle and big events to short pulses. Ids are indices in the
 * sound archive's SEQ_SE (its symbol block names them; the names stay in
 * the ROM). Everything else plays nothing.
 *
 * Pulses, not the vibrator's preset primitives: the Thor's vibrator lists
 * them all but plays only CLICK and THUD, and those as soft touch feedback.
 */
final class Haptics {
    static final String[] LABELS = { "Off", "Light", "Medium", "Strong" };
    private static final float[] STRENGTH = { 0f, 0.5f, 0.75f, 1f };

    static native int nativeSoundEffects(int[] out);

    /** A feel: pulses as strength (0-1) and length (ms); strength 0 is a gap. */
    private static final class Pattern {
        final boolean menu;
        final float[] amplitudes;
        final long[] timings;

        Pattern(boolean menu, float... steps) {
            this.menu = menu;
            amplitudes = new float[steps.length / 2];
            timings = new long[steps.length / 2];
            for (int i = 0; i < amplitudes.length; i++) {
                amplitudes[i] = steps[i * 2];
                timings[i] = (long) steps[i * 2 + 1];
            }
        }
    }

    /* Menus: skipped while fast-forwarding. */
    private static final Pattern MENU_OK = new Pattern(true, 0.85f, 18);
    /* Battle. */
    private static final Pattern HIT = new Pattern(false, 0.85f, 35);
    private static final Pattern HIT_CRITICAL = new Pattern(false, 1f, 45, 0, 30, 1f, 25);
    private static final Pattern SWING = new Pattern(false, 0.55f, 18);
    private static final Pattern HEAVY = new Pattern(false, 1f, 40, 0, 25, 0.7f, 20);
    private static final Pattern RUMBLE = new Pattern(false, 0.9f, 50, 0.7f, 50, 0.5f, 50, 0.3f, 50);
    private static final Pattern ZAP = new Pattern(false, 0.65f, 14, 0, 15, 0.65f, 14, 0, 15, 0.65f, 14);
    private static final Pattern HIT_WEAK = new Pattern(false, 0.5f, 25);
    /* Field events: falls, crashes, quakes. */
    private static final Pattern THUD = new Pattern(false, 1f, 35, 0.6f, 40);

    private static final SparseArray<Pattern> MAP = new SparseArray<>();

    private static void map(Pattern p, int... ids) {
        for (int id : ids) MAP.put(id, p);
    }

    private static void range(Pattern p, int from, int to) {
        for (int id = from; id <= to; id++) MAP.put(id, p);
    }

    static {
        /* Menus (SND_SE_M_SYS_*, 300-332): 300 is the game's one "pip" (a
         * menu opens, a choice is made, a message page turns); 302 is the
         * text's typing blip and stays silent. */
        map(MENU_OK, 300);
        /* 315, 316: a step on a damage floor (poison, barrier) */
        map(HIT_WEAK, 315, 316);
        /* 312: the party falls (a pitfall, TownFallAction) */
        map(THUD, 312);
        /* Battle (SND_SE_M_BAT_001-010, 400-409, battle overlay): 400/401 an
         * attack starts, 402-405 damage (403, 405 the heavy kinds), 406/407
         * a miss, 408 a defeat, 409 running away. */
        map(SWING, 400, 401);
        map(HIT, 402, 404);
        map(HIT_CRITICAL, 403, 405);
        map(THUD, 408);
        /* SND_SE_M_WEP_*: each weapon's swing (410-470) */
        range(SWING, 410, 470);
        /* SND_SE_M_P_*: special blows (471-479) */
        range(HEAVY, 471, 479);
        /* PCS_FIRE_S..LL, ICE_M..LL, lightning */
        map(ZAP, 577, 578, 581, 585);
        map(RUMBLE, 579, 580, 582, 583);
        /* MOS fire and ice explosions */
        map(RUMBLE, 652, 653);
        /* SND_SE_M_MAT_*_AT: a monster's attack */
        map(SWING, 660, 661, 662, 663, 664, 700, 701, 705, 708, 710, 712, 714, 716, 718, 719, 722, 724, 727,
                728, 729, 732, 735, 738, 742, 745, 748, 749, 750, 751, 753, 755, 758, 762, 764, 768, 771, 773,
                776, 778, 781, 785, 787, 789, 794, 801, 805, 808, 810, 814, 817, 821, 825, 827, 830, 831, 833,
                838, 841, 844, 846, 848, 853, 855, 858, 861, 865, 868, 872, 874, 880, 885, 888, 894, 897, 900,
                903, 907, 909, 912, 914, 917, 921, 924, 928, 930, 931, 937, 942, 945, 949, 952, 957, 960, 961,
                966, 968, 973, 978, 981, 983, 985, 988, 991, 994, 996, 999, 1000, 1004, 1008, 1011, 1014, 1017,
                1021, 1022, 1025, 1026, 1027, 1029);
        /* SND_SE_M_MAT_*_BR: breath attacks */
        map(RUMBLE, 665, 666, 667, 668, 669, 715, 746, 756, 759, 777, 811, 818, 828, 845, 849, 859, 875, 881,
                886, 889, 922, 946, 950, 969, 974, 986, 1012);
        /* SND_SE_M_EVE_*: deaths, falls, crashes, lightning, landing */
        map(THUD, 1106, 1110, 1111, 1116, 1117, 1120, 1121, 1122, 1125, 1127, 1137, 1150, 1160, 1172, 1176, 1178);
        map(ZAP, 1123);
    }

    /* An effect can start again every few frames: one pulse per this. */
    private static final long MIN_GAP_MS = 45;
    /* The full-strength start of each pulse. */
    private static final long KICK_MS = 6;
    /* A game's vibration, not touch feedback (which Android plays softer). */
    private static final AudioAttributes GAME = new AudioAttributes.Builder()
            .setUsage(AudioAttributes.USAGE_GAME).build();

    private final Vibrator vibrator;
    private volatile int level;
    private volatile boolean fastForward;
    private volatile boolean run;
    private boolean wanted;  // the game shows (start() called, stop() not yet)
    private Thread thread;
    private Pattern last;
    private long lastAt;

    Haptics(Context c) {
        Vibrator v = (Vibrator) c.getSystemService(Context.VIBRATOR_SERVICE);
        vibrator = v != null && v.hasVibrator() ? v : null;
    }

    /** The strength (Settings); Off or no vibrator: the reading thread does not run. */
    void setLevel(int level) {
        this.level = Math.max(0, Math.min(STRENGTH.length - 1, level));
        if (wanted) start();
    }

    void setFastForward(boolean on) { fastForward = on; }

    /** Reads the game's sound effects while the game shows (not with vibration Off). */
    void start() {
        wanted = true;
        if (vibrator == null || STRENGTH[level] == 0f) {
            halt();
            return;
        }
        if (thread != null) return;
        run = true;
        thread = new Thread(new Runnable() { @Override public void run() {
            int[] ids = new int[64];
            while (nativeSoundEffects(ids) > 0) { }  // (what came while it was off: not felt now)
            while (run) {
                int n = nativeSoundEffects(ids);
                for (int i = 0; i < n; i++) onSoundEffect(ids[i]);
                try { Thread.sleep(8); } catch (InterruptedException e) { break; }
            }
        } }, "dq5-haptics");
        thread.start();
    }

    void stop() {
        wanted = false;
        halt();
    }

    private void halt() {
        run = false;
        if (thread != null) {
            try { thread.join(200); } catch (InterruptedException ignored) { }
            thread = null;
        }
    }

    private void onSoundEffect(int id) {
        Pattern p = MAP.get(id);
        float strength = STRENGTH[level];
        if (p == null || vibrator == null || strength == 0f || (p.menu && fastForward)) return;
        long now = SystemClock.uptimeMillis();
        if (p == last && now - lastAt < MIN_GAP_MS) return;
        last = p;
        lastAt = now;
        /* Each pulse after a gap starts with a short kick at the level's full
         * strength: the motor needs 10-20 ms to spin up, and a soft pulse
         * alone peaks late and weak. */
        int n = p.amplitudes.length, kicks = 0;
        for (int i = 0; i < n; i++)
            if (p.amplitudes[i] > 0f && (i == 0 || p.amplitudes[i - 1] == 0f) && p.timings[i] > KICK_MS) kicks++;
        long[] timings = new long[n + kicks];
        int[] amplitudes = new int[n + kicks];
        int full = Math.round(255 * strength);
        for (int i = 0, j = 0; i < n; i++) {
            int a = p.amplitudes[i] == 0f ? 0 : Math.max(1, Math.round(255 * p.amplitudes[i] * strength));
            long t = p.timings[i];
            if (a > 0 && (i == 0 || p.amplitudes[i - 1] == 0f) && t > KICK_MS) {
                timings[j] = KICK_MS;
                amplitudes[j++] = full;
                t -= KICK_MS;
            }
            timings[j] = t;
            amplitudes[j++] = a;
        }
        try {
            vibrator.vibrate(VibrationEffect.createWaveform(timings, amplitudes, -1), GAME);
        } catch (Throwable t) {
            /* A vibrator that refuses: nothing to feel, nothing to break. */
        }
    }
}
