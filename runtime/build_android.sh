#!/bin/sh
# Packages out/DQVThorNative.apk (armeabi-v7a) around the native library
# (the game compiled from the decompiled source: tools/configure_thor.py, then
# ninja -f build/thor/build.ninja on the PC). In the dq5-android image, with an
# Android NDK r29 (a folder holding android-ndk-r29) mounted at /opt/e3ds-android
# and your signing key at /keys, from the repository's root:
#   docker run --rm -v "$(pwd)":/dq5 -w /dq5 -v /path/to/ndk:/opt/e3ds-android:ro -v /path/to/keys:/keys:ro dq5-android sh runtime/build_android.sh
# DQ5_RELEASE=1: the release build's library (configure_thor.py --release) into
# out/DQVRecompiled-<version>.apk
# DQ5_NATIVE_LIB: another library to package (default out/thor/libdq5.so)
set -e
NDKP=/opt/e3ds-android/android-ndk-r29/toolchains/llvm/prebuilt/linux-x86_64
# Ubuntu's clang 18 compiles; the NDK's compiler-rt links.
TGT="--target=armv7a-linux-androideabi26 --sysroot=$NDKP/sysroot"
CFLAGS="$TGT -marm -fPIC -O2 -g -fwrapv -Wno-unknown-warning-option"
LDRT="-resource-dir $NDKP/lib/clang/21"
B=build/android
mkdir -p $B out
# the version from runtime/src/version.h: versionName, and versionCode major * 10000 + minor * 100 + patch
ver() { sed -n "s/^#define DQV_VERSION_$1 \([0-9]*\).*/\1/p" runtime/src/version.h; }
MAJOR=$(ver MAJOR) MINOR=$(ver MINOR) PATCH=$(ver PATCH)
[ -n "$MAJOR" ] && [ -n "$MINOR" ] && [ -n "$PATCH" ] || { echo "no version in runtime/src/version.h"; exit 1; }
VERSION=$MAJOR.$MINOR.$PATCH
VCODE=$((MAJOR * 10000 + MINOR * 100 + PATCH))
if [ -n "$DQ5_RELEASE" ]; then
    APK=out/DQVRecompiled-$VERSION.apk
    LIB=${DQ5_NATIVE_LIB:-out/thor-release/libdq5.so}
    [ -f "$LIB" ] || { echo "no $LIB: configure_thor.py --release, ninja -f build/thor-release/build.ninja first"; exit 1; }
else
    APK=out/DQVThorNative.apk
    LIB=${DQ5_NATIVE_LIB:-out/thor/libdq5.so}
    [ -f "$LIB" ] || { echo "no $LIB: ninja -f build/thor/build.ninja first"; exit 1; }
fi
echo "== version $VERSION (code $VCODE)"

echo "== libdq5pre.so"
# loaded before libdq5.so: loads it clear of the game's message numbers
# (runtime/pre/dq5pre.c)
clang $CFLAGS $LDRT --rtlib=compiler-rt -shared -fuse-ld=lld -Wl,-z,noexecstack -Wl,--no-undefined     -o $B/libdq5pre.so runtime/pre/dq5pre.c -llog -ldl

echo "== APK"
# the dexer here does not desugar lambdas: they build, then crash on the device
if grep -n -- '-> ' android/src/com/dq5thor/app/*.java | grep -v '//'; then echo "no lambdas in the Java code"; exit 1; fi
T=$B/apk
rm -rf $T && mkdir -p $T/classes $T/lib/armeabi-v7a
J=/usr/lib/android-sdk/platforms/android-23/android.jar
BT=/usr/lib/android-sdk/build-tools/29.0.3
# Stubs for APIs newer than android.jar (android/stubs): on the classpath, not in the APK
mkdir -p $T/stubs
javac -encoding UTF-8 --release 8 -cp "$J" -d $T/stubs $(find android/stubs -name '*.java')
javac -encoding UTF-8 --release 8 -cp "$T/stubs:$J" -d $T/classes android/src/com/dq5thor/app/*.java
dalvik-exchange --dex --min-sdk-version=26 --output=$T/classes.dex $T/classes
# DQ5_PROFILE=1: a build simpleperf can attach to (debuggable) with the library's symbols
MANIFEST=android/AndroidManifest.xml
if [ -n "$DQ5_PROFILE" ]; then
    cp $LIB $T/lib/armeabi-v7a/libdq5.so
    sed 's/<application/<application android:debuggable="true"/' android/AndroidManifest.xml > $T/AndroidManifest.xml
    MANIFEST=$T/AndroidManifest.xml
else
    llvm-strip --strip-unneeded -o $T/lib/armeabi-v7a/libdq5.so $LIB
fi
llvm-strip --strip-unneeded -o $T/lib/armeabi-v7a/libdq5pre.so $B/libdq5pre.so
# the launcher icon and label (art/android/res, made by art/make_logo.py)
$BT/aapt2 compile --dir art/android/res -o $T/res.zip
$BT/aapt2 link -o $T/unaligned.apk -I "$J" --manifest $MANIFEST \
    --min-sdk-version 26 --target-sdk-version 28 --version-name $VERSION --version-code $VCODE $T/res.zip
(cd $T && zip -q unaligned.apk classes.dex && zip -q -0 unaligned.apk lib/armeabi-v7a/libdq5.so lib/armeabi-v7a/libdq5pre.so)
$BT/zipalign -f -p 4 $T/unaligned.apk $T/aligned.apk
# 2026-12-10: superseded by the release key (docs/RELEASE.md 5.3); kept for reference
# KS=android/dq5-debug.keystore
# [ -f $KS ] || keytool -genkeypair -keystore $KS -storepass android -keypass android -alias dq5 \
#     -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=DQV Thor, O=Personal build" >/dev/null 2>&1
# $BT/apksigner sign --ks $KS --ks-pass pass:android --key-pass pass:android --ks-key-alias dq5 \
#     --out $APK $T/aligned.apk
# Every APK is signed with your key: a keystore with the alias dqv and a file
# holding its password, outside git, mounted read-only at /keys (or set
# DQ5_KEYSTORE and DQ5_KEYSTORE_PASS).
KS=${DQ5_KEYSTORE:-/keys/dqv-release.jks}
PASSFILE=${DQ5_KEYSTORE_PASS:-/keys/release.pass}
if [ ! -f "$KS" ] || [ ! -f "$PASSFILE" ]; then
    echo "no release key: $KS or $PASSFILE is missing."
    echo "Add -v /path/to/keys:/keys:ro to the docker run line, or set DQ5_KEYSTORE and DQ5_KEYSTORE_PASS."
    exit 1
fi
$BT/apksigner sign --ks "$KS" --ks-pass "file:$PASSFILE" --ks-key-alias dqv \
    --out $APK $T/aligned.apk
$BT/apksigner verify $APK
echo "== done: $APK"
