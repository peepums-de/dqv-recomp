# DQV for the Thor, native: the game from the decompiled source

Branch `thor-native`, started 2026-11-12, the day the decompilation reached
100%. The Thor app until then ran the retail ROM's ARM9 machine code as it
is, with every hardware access trapped and the rest of the DS taken from a
patched melonDS. This build compiles the decompiled game
itself for the Thor's CPU, as the Windows build does for x86 (docs/PC.md,
which this file builds on). It is the "take melonDS out" roadmap done in one
move: there is no emulator, no BIOS or firmware file, no signal handler, no
patched code and no hook stub in it.

Since 2026-12-07 it is the only build: the melonDS build, its runtime
(`hw_melon.cpp`, the traps, hooks and BIOS code) and its patches are gone
(git history keeps them), and the code the native build had taken after
melonDS's (gx3d's geometry pieces, the presenter's input and colour order)
is rewritten from GBATEK.
`runtime/build_android.sh` packages `out/thor/libdq5.so` (or
`DQ5_NATIVE_LIB`) into `out/DQVThorNative.apk`.

## What is in the library

`out/thor/libdq5.so` (32-bit ARM, armeabi-v7a):

| part | source |
|---|---|
| the game | `src/` and `libs/` compiled with clang, with `DQ5_PC` (the Windows build's source blocks), `DQ5_MOD`, `NONMATCHING` and `DQ5_THOR` defined |
| the SDK's hardware-facing parts | `pc/sdk/` (the Windows build's) |
| the DS's hardware | `pc/host/`: cpu.cpp (interrupts, threads as fibers, DMA, divider, clock), arm7.cpp (save, clock, touch, power, sound hand-over), rom.cpp, vram.cpp, ds2d.cpp (the 2D engines, on the CPU), gx.cpp (3D commands to gx3d), modules.cpp (the loader), hooks_pc.cpp and callgame_pc.cpp (the runtime's hooks and game calls) |
| the operating system under those | `pc/host/pc_plat.h`: `plat_win.cpp` on Windows, `thor/host/plat_posix.cpp` (and `fiber_arm.S`) on Android |
| the Thor's frame | `thor/host/frame_thor.cpp` (the frame boundary, sound queue, picture upload), `host_thor.cpp` (start-up), `div.cpp` |
| the HD presentation, sound driver, features, RetroAchievements | `runtime/src/` shared files, unchanged in behaviour |
| the app's JNI | `runtime/src/main_android.cpp` |

The Java app is unchanged.

`DQ5_NATIVE` means "the game is linked from source" (Windows and this
build). `DQ5_PC_HOST` keeps meaning "one output window, no JNI" (Windows and
the test harness). Windows-only code is under `_WIN32`.

## Globals at retail addresses, on ELF

The same rule as on Windows: every game global lives at its retail address,
so the runtime's features and RetroAchievements read the game's memory
unchanged. The mechanism differs because Android loads a library at a random
address and its code must be position-independent:

1. clang compiles a game file to LLVM text (`.ll`).
2. `tools/thor_irfix.py` finds each global the matching build's link map
   places. Its definition is renamed `__dqi_<tag>_<addr>` (the initial
   value) and the name the code uses becomes a declaration; a file-local
   one gets the unique name `__dqs_<tag>_<addr>`.
3. clang compiles the result. Position-independent code reaches a declared
   global through the GOT.
4. `tools/thor_linkprep.py` writes `pc_abs.s`, which defines each used name
   as an absolute symbol at its retail address. The link (`-Bsymbolic`, a
   version script that exports only the JNI functions) makes those GOT
   entries constants: no relocation, no load-time cost.
5. The loader (`pc/host/modules.cpp`) copies initial values to the retail
   addresses and runs the static constructors in retail order, per module,
   as on Windows.

Hooks: the link wraps each function of `pc/hooks.txt` (`--wrap`), so calls
go to the hook in `pc/host/hooks_pc.cpp` (`__wrap_<name>`), which calls the
real one (`__real_<name>`). On ARM `this` is the first argument word, so the
adapters need no calling-convention attribute.

A global whose size differs from retail's is listed in
`thor/leave_native.txt` and stays at clang's address (today one:
`g_MPExchangePart`).

## Division

The DS's division routines return the dividend as the quotient (and 0 as the
remainder) for a zero divisor, and the game relies on it in places. The game
is compiled for ARMv7 without divide instructions, so every division is a
call to `__aeabi_idiv` and friends, and `thor/host/div.cpp` defines those
with the DS's results. The host code is compiled for ARMv8 and divides
directly.

## A frame

When every game thread waits, the idle thread's `OS_Halt` reaches `PC_Halt`
(`pc/host/cpu.cpp`): `pcframe::begin` (RetroAchievements, time, the ARM7's
frame work, a frame of sound, the VBlank request), the game's VBlank
handlers, then `pcframe::end`: gx3d draws the 3D, ds2d the 2D engines, the
compositor (`gl_present.cpp`) presents to the two displays, the wait for
the next frame's time, the buttons read, and the runtime's per-frame work.
The HD layer's description goes to the app's HudView as before.

## The 2D engines, drawn only when shown

ds2d draws the DS's 2D layers on the CPU: 8.4 ms a frame on the Thor, which
put a field frame at 17 ms and made the sound stutter. In the HD views
nothing reads that picture (HudView draws the windows; sprites and texts
are read from the game's own structures), so `frame_thor.cpp` (`needs_2d`)
draws it only for the DS's own screens (view 0) or a window layer cut from
it. The game's display capture goes with it: in the field the game captures
every frame (its way of showing 3D on both DS screens), a picture only the
DS's screens show; its enable bit is still cleared each frame. The DS's 3D
picture is then not read back from the GPU either (`pc3d::want_lines`).
`files/ds.req` draws six frames of it for its picture.

## Where the library sits: clear of the message numbers

The game passes a menu text as one 32-bit value, a pointer to the string or
a message number (type in the top four bits: 0xE00002EF is "Continue your
adventure."). `drawMenuText` (MenuBgDraw.cpp) takes a value for a pointer
when `PC_IsHostAddress` says it is in the program: the library's image, the
game thread's stack, the fibers' stacks. Android puts a 32-bit library at a
new address each launch, often just under 0xE0000000; on a launch where
its 7.7 MB lay across 0xE0000000, the title menu's rows were empty (only
"Settings" left; seen 2026-11-26). So nothing of the program may sit in the
first 16 MB of any 256 MB block (`runtime/pre/clear_of_messages.h`):

- `libdq5pre.so` (`runtime/pre/dq5pre.c`), loaded first by MainActivity,
  loads `libdq5.so` itself (`android_dlopen_ext` into a space it picked);
  Java's `loadLibrary("dq5")` then finds it loaded (the library is named
  `libdq5.so` for that). The log: `dq5pre: libdq5.so at ...`.
- The game thread's stack (`main_android.cpp`) and the fibers' stacks
  (`plat_posix.cpp`) are mapped the same way.
- The log's `the program's image at ...` line (at the first menu text)
  says `over the message numbers` if it ever happens again.

Reserving the windows before Android loaded the library was tried first:
Android held part of the window for a moment and let it go later, and the
library still landed across 0xE0000000 on the second launch.

## Seen on the Thor (2026-11-12)

Installed over the melonDS build, the owner's save untouched (compared
byte for byte after the session): boot, RetroAchievements login and game
4655 identified, the title menus, adventure log 1 loaded into the church
with the HD message box, the field menu, a forced battle (HD battle view,
party from behind, the battle speed caption) left by fleeing, the world map
with the HD water. No crash, no sound underrun once the 2D was left out.

Frame work (the log's line every 600 frames), against the melonDS build's
7.5 ms: church and town 5.1 to 5.4 ms, world map 5.9 ms, a battle 8.0 ms
(before the read-back was left out). Fast-forward ran about 2x with the 2D
still drawn every fourth frame; not measured again since.

Not seen yet (the owner's play test): the panel and touch, the app's
Settings from inside the game, sound by ear, an achievement pop-up, a
save at the priest, long play.

## Setting up (once)

- The matching build (`python tools/configure.py eur`, `ninja`).
- clang with the ARM target and lld on PATH (the Windows build's llvm-mingw
  has them).
- `ref/ndk`: the Android sysroot and runtime libraries, copied out of the
  `dq5-android` image's NDK r29 volume: `sysroot/usr/include`,
  `sysroot/usr/lib/arm-linux-androideabi`, `rt/arm/libunwind.a`,
  `res/lib/linux/libclang_rt.builtins-arm-android.a`.
- `ref/rcheevos` (`tools/setup_rcheevos.sh`).

## Building

```
python tools/configure_thor.py
ninja -f build/thor/build.ninja                 # out/thor/libdq5.so
MSYS_NO_PATHCONV=1 docker run --rm -v "$(pwd)":/dq5 -w /dq5 -v /path/to/ndk:/opt/e3ds-android:ro -v /path/to/keys:/keys:ro dq5-android sh runtime/build_android.sh
adb install -r out/DQVThorNative.apk            # export your save first
```

The release build: `python tools/configure_thor.py --release`, `ninja -f
build/thor-release/build.ninja`, then the docker line with `-e DQ5_RELEASE=1`
(`out/DQVRecompiled-<version>.apk`). It leaves out the debug files and the
Travel list's "Test:" rows (`runtime/src/version.h`).
The APK's versionName and versionCode come from version.h.

The first native run keeps a copy of the save as `dqv.sav.before_native`.
The app's log of the last run is `files/dqv_log.txt` (and `adb logcat -s DQ5`).

## Testing without the Thor

`thor/test/harness.cpp` is the same game and host code as a 32-bit ARM Linux
program. It runs under Docker's ARM emulation and draws with Mesa's software
OpenGL ES off-screen, following a script of button presses and screenshots.
It checks everything except the Android parts (JNI, EGL surfaces, the
displays, speed).

```
docker build --platform linux/arm/v5 -t dq5-armtest -f docker/Dockerfile.armtest docker   # once
# once: its headers and libraries to ref/armel (usr/include, usr/lib/gcc/arm-linux-gnueabi/12,
# usr/lib/arm-linux-gnueabi without dri and libLLVM, lib/ld-linux.so.3)
python tools/configure_thor.py --test
ninja -f build/armtest/build.ninja              # out/armtest/dqv_test
MSYS_NO_PATHCONV=1 docker run --rm --platform linux/arm/v5 -v "$(pwd)":/dq5 -w /dq5 -e LIBGL_ALWAYS_SOFTWARE=1 dq5-armtest ./out/armtest/dqv_test out/armtest/data SCRIPT
```

`out/armtest/data` holds `dqv.nds` and a test `dqv.sav` (never your real one).
The script's commands are at the top of `thor/test/harness.cpp`.

## Not in the native build

- `files/replace/` (the game's files replaced) and `filelog.txt`: they were
  hooks on the game's file reads in `files.cpp`.
- The trap build's debug files `trace.req`, `ioprof.txt`, `perf.txt`.
- The 2D engines on the GPU: ds2d draws them on the CPU, as on Windows, and
  only when they are shown (above). The DS-style screens (title logos, the
  opening) cost about 14 ms a frame of drawing that way, inside the budget;
  a GPU version would be the next step if one of them stutters.
