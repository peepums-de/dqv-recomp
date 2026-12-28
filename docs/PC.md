# DQV for Windows (PC): design

Branch `windows`. The owner chose (2026-11-05) to compile the decompiled
game itself for the PC, with no CPU emulation, over running the ARM code
through melonDS's JIT. This file is the design; the "Build and run"
section at the end is the how-to.

## The idea in one paragraph

`src/` and `libs/` (the matching decomp, 98% C/C++) are compiled a second
time with clang for **32-bit x86 Windows** (`i686-w64-mingw32`). Pointers
stay 4 bytes, so every structure keeps the DS layout. The game's memory
keeps the DS addresses: the exe reserves 0x02000000-0x023FFFFF (main RAM),
0x027E0000 (DTCM), 0x027FF000 (system area), 0x04000000 (registers),
0x05000000-0x07000800 (palettes, VRAM, OAM) in its own address space, and
**every game global lives at its retail address** (see "Globals at retail
addresses"). The game's heap is the SDK arena in main RAM, as on the DS.
So the HD feature code from the Thor runtime (`runtime/src/*.cpp`), which
reads game memory at DS addresses, and RetroAchievements (which reads
main RAM and DTCM by DS address) work unchanged.

The DS hardware is replaced at the SDK level (`pc/sdk/`), not emulated:
threads are fibers, interrupts are calls at the frame boundary, DMA is
memcpy, the divider and square root are C, files come from the ROM's file
system extracted at first launch, the backup memory is `dqv.sav`, the
geometry commands go to the Thor runtime's native 3D (`gx3d.cpp`), the 2D
engines are drawn from their register block and VRAM by `ds2d.cpp`, sound is
`snd_native.cpp` fed directly (no ARM7).

## Address space (32-bit process)

| DS range | PC |
|---|---|
| 0x01FF0000-0x02000000 | ITCM (retail code bytes, inert) |
| 0x02000000-0x02400000 | main RAM: the ROM's ARM9 image and overlays as loaded, globals, the heap |
| 0x027E0000-0x027F0000 | DTCM (IRQ stack area, SDK globals) |
| 0x027F0000-0x02800000 | main RAM's last 64 KB as seen through the mirror (system area 0x027FFxxx) |
| 0x04000000-0x04110000 | the register block: plain memory. Display registers are read by the renderer; registers with side effects are only touched by `pc/sdk/` code |
| 0x05000000, 0x06000000-0x068A4000, 0x07000000 | palettes, VRAM (BG/OBJ/LCDC views), OAM |
| 0x10000000 | the exe (fixed base, no ASLR) |

## Globals at retail addresses

clang (COFF) refers to every named global, static members and statics
included, through its symbol. `tools/pc_objfix.py` rewrites each game
object after compiling: a data symbol that the matching build's link map
(`build/eur/arm9.o.xMAP`) places at a retail address becomes an absolute
symbol at that address; the compiled definition is kept under the name
`__dqi_<symbol>` as the initial value. At boot (main) and at each overlay
load, `pc/host/modules.cpp` (tables from `tools/pc_linkprep.py`):

1. copies the module's retail image from the ROM to its address (the DS
   loader does the same; code bytes are inert data here),
2. clears its `.bss`,
3. copies each `__dqi_` initial value over its retail address (native
   pointers: code pointers become native function addresses),
4. clears the module's guard variables (function-local statics; on the DS
   they live in the overlay's memory and start over at each load),
5. points the retail data words that hold code addresses (relocations in
   `relocs.txt` outside the native globals: tables in data not decompiled
   yet, the DTCM IRQ table) at the native functions,
6. runs the module's static constructors (native, retail order).

The sizes are checked: a global whose clang size differs from the retail
size is a layout difference, left at a native address and printed by the
build (`pc_objfix: ...` lines from `tools/pc_linkprep.py`; today one:
`g_MPExchangePart`, the wireless exchange, 0x14 bytes bigger in clang).

A unit not decompiled yet can have a PC-only stand-in in `pc/game/` (its
C from a parked wip, say): a `pc/datamap.txt` line `pc/game/X.cpp @ov000
0x0213ce34` gives its module and the retail `.ctor` slot of its static
initializer. Its globals then go to the addresses the link map gives their
names anywhere in that module (dsd's gap objects included, whose sizes are
only the distance to dsd's next label, so not checked), and its
constructors run when the module starts, in the retail order. First use:
`pc/game/BattleExecVictory_pc.cpp` (the battle's flow steps).

Division by zero: the DS's division routines give the dividend as the
quotient and 0 as the remainder, x86 traps. Game code the PC reaches with a
zero divisor uses `PC_DsMod` (`pc/include/pc_prefix.h`) or a guard under
`#ifdef DQ5_PC`. Any other one is caught by the host (`main.cpp`
`on_divide`: a 32-bit div or idiv that traps gets the DS's result, logged as
"division by zero at ..."), so a log line names the place to fix properly.
A DMA past the DS's last VRAM bank (0x068A4000) is dropped, as on the DS.

## Hooks

The Thor patched game functions with branches into the runtime. The PC
build links the game itself: each function in `pc/hooks.txt` is renamed in
its object (`__real_<name>`, `tools/pc_objfix.py`) and `pc/host/hooks_pc.cpp`
defines the name, calling the Thor's handler. Functions the compiler would
inline are marked `PC_HOOKABLE` (`pc/include/pc_prefix.h`: noinline, under
`#ifdef DQ5_PC`), so every call reaches the hook.

## Rules

- Matching sources change only under `#ifdef DQ5_PC` (mwcc never defines
  it), so `ninja` stays `dqv_eur.nds: OK`.
- The PC build defines `NONMATCHING`: parked functions use their C.
- Nothing from the game is in the repo or in the build folder: the
  launcher takes the owner's ROM, checks its SHA-1
  (`2b9c82283776026d931075de8b87994cd0ee948e`) and extracts what the game
  needs into the user's data folder.

## The hardware layer (pc/host, pc/sdk)

| DS part | PC |
|---|---|
| CPU status (IRQ bit, mode) | `g_PcCpsr`, saved with each thread context |
| threads (OS_SaveContext/LoadContext) | Windows fibers (`cpu.cpp`) |
| interrupts | `PC_IrqService` at the points the game enables them, waits, or halts; the SDK's own handler and thread switch (`pc/sdk/os_pc.c`) |
| VBlank / frame | `OS_Halt` in the idle thread = the frame boundary (`frame.cpp`): picture, input, 60 Hz pace, VBlank IRQ |
| VCOUNT, the tick | from the frame's time (`cpu.cpp`) |
| divider, square root | computed when the result register is read (`reg.h` under DQ5_PC) |
| DMA | done at once (`pc/sdk/mi_dma_pc.c` -> `PC_DmaStart`) |
| geometry engine | `REG_GFX_PORT` objects (C++; the C files that write ports are compiled as C++) and FIFO lists -> `gx.cpp` decoder -> the Thor's `gx3d.cpp`; box/position/vector tests and matrix reads answered in `gx.cpp` |
| 2D engines, capture, VRAM display | `ds2d.cpp` (CPU) |
| VRAM banks | `vram.cpp`: contents live at the LCDC address, copied to where a bank is mapped and back when VRAMCNT changes (`REG_VRAMCNT` objects) |
| ARM7 (RTC, touch, power, save, cartridge, sound) | `arm7.cpp`; sound by the Thor's `snd_native.cpp` (`audio.cpp`, waveOut) |
| card ROM reads | `PC_CardReadRom` from the mapped ROM file |
| save | `dqv.sav`: 64 KB EEPROM, raw (the Thor app's format) |

## The picture: the Thor's presentation in one window

One 16:9 picture in a window, borderless or exclusive full screen
(`window.cpp`; Settings > Display, `settings.ini` `[video]`; F11 or
Alt+Enter switch between the window and the full screen used last). The
keyboard is read from the window's messages only (`pcinput::key_event`),
never by asking for a key's state: one source, so a press cannot count twice.
Each frame is described
by the same shared code as on the Thor (`runtime/src/describe.cpp`: the HD
layer's description and the compositor's frame), `pc/host/present.cpp`
adding only the window and GL bindings:

- the Thor's view logic (`runtime/src/wide.cpp`, through link-time hooks):
  one wide HD camera in the field, battles and menus, the DS's own picture
  only where the game needs it;
- the Thor's compositor (`runtime/src/gl_present.cpp`, built for the PC
  with its Android parts under `#ifndef DQ5_PC_HOST`): HD-2D (depth of
  field, vignette), HD water, the area and world minimaps (top right), the
  party talk mark, fades;
- the Thor's HD window layer (`pc/host/hud/`: HudView, GameFont and DqStyle
  ported over a GDI+ canvas): the message box with speaker tabs, the
  menus, party cards, battle name plates and target arrow, turn order,
  the party seen from behind in battles, RetroAchievements pop-ups;
- the Thor's bottom panel as a corner overlay (`panel.cpp`): party status
  windows and gold with play time; in its full form also the chosen
  member's details (HP and MP, EXP to the next level and the next spell,
  equipment, status) or a shop's item preview. P cycles compact, full, off;
  a click on a card chooses the member;
- the app's screens and notes (`screens.cpp`), see below. While one holds
  the game, the game's picture is composed once and copied, only the screen
  over it is drawn again.

A click is the DS's touch screen only while the DS's own two screens are
what the window shows.

## Settings, inside the game

The Thor app's settings live inside the game on the PC, drawn as the
game's own windows over the paused game (`screens.cpp`):

- **Misc > Settings** (the game's own settings command) opens them. The
  first rows are the game's three settings in its own words (Battle Message
  Speed, BGM Volume, SE Volume; kept in the adventure log), then the pages:
  Gameplay, Controls (with Keyboard keys and Controller buttons: every
  action can be rebound), Sound and rumble, Camera, Cheats (Give items,
  Travel, Rename the hero, the cheat switches, time of day), Monster book
  (the Thor opens it from its panel), RetroAchievements.
- The title's main menu has a **Settings** row (the same pages, without the
  game's three rows: no adventure log is loaded there).
- Escape (the Settings binding) opens them anywhere.

Values are kept in `data\settings.ini` (the Thor's keys); key and button
bindings in its `[keys]` and `[pad]` sections. Up/Down choose, Left/Right
change, Enter or A opens, Escape or B goes back; the mouse clicks rows.

## Controls (defaults)

| action | keyboard | controller (XInput; DualSense and DualShock 4 over USB or Bluetooth, `sony_pad.cpp`) |
|---|---|---|
| move | arrows | D-pad, left stick |
| A / B | X / Z | A / B |
| X / Y | S / A | X / Y |
| L / R | Q / W | LB / RB |
| Start / Select | Enter / Backspace | Start / Back |
| fast-forward | Tab | RT |
| run (towns) | Shift | LT |
| camera zoom | Page Up / Page Down | right stick up/down |
| camera turn | L and R's keys | right stick left/right, L and R |
| Settings | Escape | (none) |
| panel | P | (none) |

L and R change the battle speed during a battle, as on the Thor. The
controller rumbles where the Thor vibrates (Settings > Sound and rumble).

With another program in front the controller is ignored and does not rumble,
the screen may sleep (in front it is kept on: Windows does not count a
controller as someone there), and Settings > Sound and vibration > Mute in
background (the PC's alone, off by default) silences the game.

The save (`pc/host/arm7.cpp`, both builds): a `dqv.sav` that is there but cannot
be read stops the start with a message after 3 s of tries; it is never taken for
"no save". One that cannot be written is tried again every second, with a note on
the screen from the second failure on, and on Windows a Retry box at the end. The
game writes a save over two frames: closing the window, opening Settings and
(Android) leaving the app wait until it is whole in the file.

## RetroAchievements

The Thor's client (`runtime/src/achievements.cpp`, rcheevos, casual mode)
runs on the PC with its web requests done by WinHTTP (`ra_pc.cpp`). Log in
under Settings > RetroAchievements; only the login token is kept
(`data\settings.ini` `[ra]`), never the password. The game is identified by
hashing `data\dqv.nds` (the checked retail ROM), so the PC counts as the
same game (4655) as the Thor.

## Build and run

Needs: the matching build first (its link map places the globals), Python
3, llvm-mingw's clang on PATH (`i686-w64-mingw32`), `ref/rcheevos`.

```
python tools/configure.py eur && ninja          # the matching build; must end dqv_eur.nds: OK
python tools/configure_pc.py
ninja -f build/pc/build.ninja                   # out/pc/dqv.exe
```

Run `out\pc\dqv.exe`. The first time, the setup (pc/host/launcher.cpp)
shows five pages: Welcome, the ROM (a `.nds` or a `.zip` holding one;
checked and made into the cartridge's image by runtime/src/romcheck: a
trimmed dump filled back, a wrong region or a decrypted secure area named
plainly; copied to `dqv.nds` with its manifest `build.txt`), a save to
import (runtime/src/saves: 64 KB raw, DeSmuME `.dsv`, padded dumps; the old
save is kept in `saves\`), the controls (the controller found, the
bindings), Play. Later starts go straight to the game; Settings > General >
Run the setup again (or Shift held at start) shows it again. `--rom FILE`
skips it; `--data DIR` sets the data folder.

The data folder is `%LOCALAPPDATA%\DQV Recompiled`, or `data\` next to the
exe when `portable.txt` is there (the zip version; `configure_pc.py` puts
one in every test build's folder, so `out\pc\data` stays as it was). An
older version's `data\` next to the exe is moved over on the first start.
The log is `dqv_log.txt` there, the run before's `dqv_log_previous.txt`.

Settings > General > Check for updates (and each launch, at most every 6 hours)
installs a newer release from GitHub (`pc/host/update.cpp`; test builds do not).
Settings > General: export the save (a dated copy, a file dialog), open
the data folder, copy a bug report (version, Windows, settings.ini without
the RetroAchievements sign-in, both logs) to the clipboard, run the setup
again (the game process exits with `PC_EXIT_SETUP`; the outer process shows
the setup, then starts it again). After a crash the outer process says
where the log is (`PC_EXIT_CRASH`).
The data folder's short name is used for the runtime's files, so a folder
with non-ASCII characters works where the volume keeps short names.

The panel's form is kept in `data\settings.ini` `[pc] panel` (0 off, 1
compact, 2 full).

`python tools/configure_pc.py --release` writes the release build
(`build\pc-release`, `out\pc-release\dqv.exe`): the testers' features
left out, the version without "(test build)" (`runtime/src/version.h`,
docs/RELEASE.md 3.1 and 3.2). The `DQV_*` environment switches and the
test channel work only in the test build.

`DQV_PC_BUILD=name` (configure_pc.py, pc_objfix.py, pc_sym.py) builds into
`build\name` and `out\name`, so two workers can build at once.

Tools: `python tools/pc_check.py FILE [-S]` compiles one file as the build
does (`-S`: its x86 assembly); `python tools/pc_sym.py ADDR...` names
addresses of the exe (a stall's or crash's stack in the log).

Debug switches (environment), each read once at start:

| switch | what it does |
|---|---|
| `DQV_CONTROL=1` | the test channel: the running game reads `data\control.txt`, lines `keys HEX FRAMES`, `stick X Y FRAMES` (the right stick), `pad HEX FRAMES` (the controller's buttons), `front 1|0|-1` (this window in front, another one, as it is), `wait FRAMES`, `shot NAME` (the window to `NAME.bmp`), `screen NAME` (settings, book, give, travel, rename, ra, keys, pad, update), `nav UDLRAB`, `panel`, `quit`, and logs each done in `data\control_log.txt` (`pc/host/control.cpp`); a fatal error then shows no message box |
| `DQV_NOHUD=1` | the DS's own windows over the view instead of the HD layer |
| `DQV_BATTLE=frame:row` | a battle with that encounter table row's monsters at that frame (the Thor's `files/battle.txt`) |
| `DQV_GXLOG=1` | gx3d's per-frame log, and the window list when it changes |
| `DQV_GXDUMP=N` | frame N's 3D commands to `data\gxdump.txt` |
| `DQV_SOUND=N` | the volume, 0-100 (0 mutes; on at 100 by default) |
| `DQV_HUDCHECK=1` | the HUD's picture (drawn only where it changed) checked each frame against one drawn whole; `hudcheck:` lines in the log |
| `DQV_WAV=file` | the sound, at full volume, into a raw 48 kHz stereo file (no speakers needed) |

(Retired 2026-11-05, docs/REVIEW.md: `DQV_KEYS`, `DQV_SHOT`, `DQV_EXIT`,
which the test channel covers, and the bring-up switches `DQV_REGS`,
`DQV_TEST_DIV`, `DQV_PADLOG`.) A stall of 3 s or a crash logs the game's
stack.

Timing: frames are paced at the DS's 59.83 Hz (the sound made each frame is
then exactly what plays), with 1 ms timer steps. A frame's order
(`frame.cpp`): the game runs, the VBlank, the picture presented at once,
then the wait for the next frame's time, then the buttons read, just before
the game runs again (a press reaches the screen in about 12 ms; reading
them before the wait made it about 33). Every 5 s the log has the rate,
each frame's work (average, slowest, and of it the picture; the budget is
16.7 ms; about 3 ms in a town, of it ~1.6 ms the picture, 2026-12-27) and
the input's age (buttons read to picture shown), and how many frames drew
the DS's 2D. The 2D engines (`ds2d.cpp`, ~2 ms) and the DS's own 3D picture
read back for them are drawn only when something shows them
(`pcpresent::needs_2d`: the DS's own screens, `DQV_NOHUD`'s windows, the
game's screen capture, `dsshot`): in the HD views the HUD draws the
windows. The game's display capture is left out with them, so a DS view
right after an HD one has its first frames' captures to catch up. The
game's waits for the DS's line counter are out of the PC build (no beam to
miss), and the wait for the next frame sleeps on a high-resolution timer. The sound keeps 50-83 ms queued, stretching or squeezing a
frame's sound by 0.4% against drift; when frames come late the
driver runs on for the time they missed, so the music has no gaps (`audio:
... made for late frames`; `underruns`: the queue ran dry, and up to 100 ms
is kept from then on). The HUD's drawing calls are recorded and compared
with the last frame's: GDI+ draws, and the presenter uploads, only the
parts that differ (canvas.h). The corner panel is drawn again only when its
data changes (drawing it costs 3-6 ms). The game runs at above-normal priority.

## PC-only changes to the game's source

All under `#ifdef DQ5_PC`, so the DS build stays byte-identical:
`drawMenuText` treats the PC's own strings as text (`PC_IsHostAddress`),
the battle cheats the Thor makes by patching ARM code are tests in the
code (`PC_CheatOn`), a fade's division by zero is guarded, a texture set up a second time keeps
its addresses (`TextureObject::relocate`), the waits for the display's line
are left out (`GlobalGamePart::vf10`, `VramManager.cpp`), and the Settings
entries above (title menu row, Misc > Settings, `PC_GameOption`,
`PC_GameText`). The UTF-16 menu strings got their two-byte terminator in
the source itself (the DS's string padding supplied it; the ROM is
unchanged).

## Status (2026-11-05)

Works: the opening and the modded title, the adventure log, field and
towns with the full HD presentation, menus, the Settings pages, the panel,
the monster book, battles (commands, the HD battle windows, victory with
EXP, gold and drops, level-ups, fleeing, defeat, a monster joining),
RetroAchievements (the login itself still to be tried by the owner),
keyboard and controller with rebinding, rumble, fast-forward, full screen.

The APK builds with the shared runtime (`runtime/src/describe.cpp` and the
rest are the same files); the owner's install test on the Thor is what is
pending. Battle cases not seen in a test: a failed flee, surprise and pre-emptive attacks, sleeping monsters, a
join with a real wagon.
