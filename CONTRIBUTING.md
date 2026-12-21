# Contributing to Dragon Quest V Recompiled

Thanks for helping. This is an early project, and the most useful thing right now is testing on real devices and reporting what you find.

## Reporting a problem

Open an issue and include:

- the version (Settings, top right) and whether it is Windows or Android
- your PC's graphics chip, or your Android device and Android version
- what you did, what you expected and what happened instead
- the bug report from Settings > General > "Copy a bug report" (it holds the version, your settings and the last logs, never your RetroAchievements sign-in)
- a screenshot or a short video, if you can take one

Never attach a ROM, a BIOS or a save file. They contain game data, and issues that include them will be removed.

## Code

Pull requests are welcome: the hardware layer, the apps, the HD features, the tools and the decompiled source.

- **The gate:** `python tools/configure.py eur` then `ninja` must still end with `dqv_eur.nds: OK`. A change to `src/` or `libs/` that breaks the matching ROM can't be merged. Port-only changes in the decompiled files go inside `#ifdef DQ5_PC` (or `DQ5_MOD`) blocks and leave the matching build unchanged.
- **Game memory stays where the DS has it:** struct sizes, globals and heap allocations keep their retail addresses and layouts. RetroAchievements reads them.
- **Size:** keep a pull request to one change, and say how you tested it (which build, which scenes).
- **No game data:** don't commit ROM contents, extracted files, game graphics or saves. The `.gitignore` keeps the usual folders out; please don't work around it.
- **Rules for the source:** `AGENTS.md`.

## Ideas and requests

Feature ideas are welcome as issues. Before a big change, open an issue to talk it through first.
