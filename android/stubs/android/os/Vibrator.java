package android.os;

/*
 * Compile-time stand-in for the method API 23's Vibrator lacks (see
 * VibrationEffect.java here). Listed before android.jar on the classpath; not
 * in the APK.
 */
public abstract class Vibrator {
    public abstract boolean hasVibrator();

    public void vibrate(VibrationEffect vibe, android.media.AudioAttributes attributes) { throw new RuntimeException("stub"); }

    public abstract void cancel();
}
