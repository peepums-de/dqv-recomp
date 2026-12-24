<div align="center">

# Dragon Quest V Recompiled

**Dragon Quest V: Hand of the Heavenly Bride (Nintendo DS) rebuilt from its decompiled source to run natively on Windows and Android**

[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-7b4a10)](LICENSE)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Android-5a3a7a)

[What's in it](#whats-in-it) · [Install](#install) · [Building](#building) · [The decompilation](#the-decompilation) · [Contributing](CONTRIBUTING.md) · [Legal](#legal) · [AI disclosure](#ai-disclosure)

</div>

---

Dragon Quest V Recompiled plays the European DS release of Dragon Quest V with no emulator. The
whole game was decompiled to C and C++ (the source in this repository rebuilds the retail ROM byte
for byte), and that same source is compiled a second time for Windows and Android with a small
layer standing in for the DS hardware. You bring your own cartridge dump: the game reads its
pictures, sound and text from it at run time. Nothing in this repository or its releases contains
game data.

It is built first for the **AYN Thor** (two screens, like the DS) and runs on Windows 10 and 11.

> **Status: early tester builds.** Expect rough edges. Please report what you find in
> [Issues](../../issues).

## What's in it

- **Native, no emulator**: the game's own code, compiled for your machine.
- **Widescreen 3D view** (16:9), with HD windows and text.
- **HD touches**: a minimap, HD water and lighting, a turn order bar in battle and a party panel.
- **World map viewer**: the whole world at once (Y).
- **Travel list** and optional **cheats** (always strike first, walk through walls in towns,
  monsters always join, always run away, monsters always drop their item).
- **Settings in the game**, both from the title menu and from inside the game.
- **Setup wizard** on first start: pick your ROM, import a save from another device or an
  emulator, check your controller.
- **Save import and export**, and a "Copy a bug report" button.
- **RetroAchievements** (casual mode only; hardcore mode is not available in this port).
- **Two screens on the AYN Thor**; on a one-screen device, Settings > Screens > Top only.

## Install

Download the latest version from [Releases](https://github.com/peepums-de/dqv-recomp/releases):

- **Windows**: download the zip, unpack it anywhere and run `dqv.exe`. The program is not signed,
  so Windows SmartScreen warns the first time: choose **More info**, then **Run anyway**.
  Needs 64-bit Windows 10 or 11 and OpenGL 4.3.
- **Android**: install the `.apk`. Needs Android 8.0 or newer with 32-bit app support,
  OpenGL ES 3.2 and a controller (there are no on-screen buttons yet).

On first start the setup asks for your ROM: **Dragon Quest V: Hand of the Heavenly Bride (Europe)**,
game code `YV5P`, a `.nds` file with SHA-1 `2b9c82283776026d931075de8b87994cd0ee948e`.

From version 0.1.1 the game offers new versions when it starts and installs them itself (also under
Settings > General > Check for updates). Saves and settings are kept. On Android, allow it to install
apps when asked, once.

## Building

One repository holds the decompilation and both ports. Every build needs your own ROM and, for the
matching ROM, the ARM7 BIOS dumped from your own DS, in `orig/`. Neither is ever committed.

| Build | Guide |
|---|---|
| The matching ROM (the decompilation's check) | [The decompilation](#the-decompilation) below |
| Windows (`out/pc/dqv.exe`, clang / llvm-mingw, 32-bit) | [docs/PC.md](docs/PC.md), "Build and run" |
| Android (`.apk`, clang for 32-bit ARM, in Docker) | [docs/THOR_NATIVE.md](docs/THOR_NATIVE.md), "Building" |

RetroAchievements support needs [rcheevos](https://github.com/RetroAchievements/rcheevos) in
`ref/rcheevos` (`sh tools/setup_rcheevos.sh`). Android builds are signed with your own key
(`runtime/build_android.sh` says how).

| Folder | What it is |
|---|---|
| `src/`, `include/`, `libs/`, `config/eur/` | the decompilation: the game, the Nintendo libraries, the ds-decomp configuration |
| `pc/` | the DS hardware layer and the Windows program |
| `thor/` | the same layer's Android and ARM Linux parts |
| `runtime/` | what both ports share: the HD features, setup checks, saves, RetroAchievements |
| `android/` | the Android app |
| `art/` | the logo and icons (drawn for this project, no game art) |
| `docker/` | build images for Android and the ARM test harness |
| `tools/` | the builds, the decompilation's matching tools, the dashboard |

## The decompilation

100% of the game's ARM9 code is decompiled: 1,161,708 of 1,161,720 bytes, the game in C/C++
(`src/`) and the NitroSDK, NitroSystem and Metrowerks libraries built from source (`libs/`).
`python tools/progress.py` prints the numbers; `docs/DECOMP.md` is the work log and `docs/kb/`
describes every function.

To rebuild the retail ROM (Windows, Python 3.11+, `pip install pyelftools`, Ninja):

1. Put [ds-decomp](https://github.com/AetiasHax/ds-decomp) v0.12.1 at `tools/dsd.exe`, and the
   Metrowerks CodeWarrior for DS compilers in `tools/mwccarm/` (`2.0/sp2p2/` and `2.0/sp1p2/`,
   the layout other DS decompilations use; not included).
2. Put your ROM at `orig/baserom_dqv_eur.nds` and your BIOS at `orig/biosnds7.rom`.
3. Extract once, then build:

       tools\dsd.exe rom extract --rom orig/baserom_dqv_eur.nds -7 orig/biosnds7.rom --output-path extract/eur
       python tools/configure.py eur
       ninja

   The last line must be `dqv_eur.nds: OK`.

The ports compile the same files with `DQ5_PC` (and `DQ5_MOD`) defined; those blocks never change
the matching build.

## Contributing

Bug reports, device testing and pull requests are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits

- [ds-decomp](https://github.com/AetiasHax/ds-decomp) splits the ROM and builds it back.
- [DQIV-DECOMP](https://github.com/GoldieLeGenie/DQIV-DECOMP): Dragon Quest IV runs on the same
  engine. Its source was the starting point for the files whose first line says
  "from DQIV-DECOMP", changed to DQV's where DQV differs.
- The NitroSDK and NitroSystem sources follow the public decompilation
  [ntrtwl/NitroSDK](https://github.com/ntrtwl/NitroSDK).
- GBATEK by Martin Korth, the DS hardware reference the ports' hardware layer follows.
- [RetroAchievements](https://retroachievements.org) and rcheevos.

## Legal

This project contains **no ROM, no BIOS, no game graphics, music or text and no extracted files**.
You need your own dump of a cartridge you own. Dragon Quest is a trademark of Square Enix; Nintendo
DS is a trademark of Nintendo. This is an unofficial fan project, not made, approved or supported by
Square Enix, ArtePiazza or Nintendo.

The project's own code is licensed under the [GNU General Public License v3](LICENSE). Files that
began in DQIV-DECOMP keep their original authors' rights for those parts. rcheevos and the compiler
runtimes keep their own licences (`THIRD_PARTY_NOTICES.txt` in each release).

## AI disclosure

This project was built with heavy use of AI. Most of its code, tools and documentation were written
by Claude (Anthropic's AI model, through Claude Code), working under the maintainer's direction and
review: the decompiled source, the hardware layer, the HD features and the apps.

AI-written code isn't trusted on its own word. The decompiled source only counts once the original
compiler turns it back into the retail ROM byte for byte, and builds are tested on real hardware
before release. Even so, expect mistakes, and please report them.
