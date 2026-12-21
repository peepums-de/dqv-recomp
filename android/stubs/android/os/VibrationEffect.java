package android.os;

/*
 * Compile-time stand-in: the build compiles against API 23, which predates
 * VibrationEffect (26). runtime/build_android.sh compiles these stubs onto the classpath only;
 * they are not in the APK, so the device's own classes are used. Signatures
 * match the platform's.
 */
public abstract class VibrationEffect {
    public static VibrationEffect createWaveform(long[] timings, int[] amplitudes, int repeat) {
        throw new RuntimeException("stub");
    }
}
