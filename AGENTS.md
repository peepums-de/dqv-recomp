# AGENTS.md — DQV matching decompilation (project adapter)

This repository is a byte-matching decompilation of **Dragon Quest V: The Hand
of the Heavenly Bride** (Nintendo DS, EUR, `YV5P`), and the base of
Dragon Quest V Recompiled (Windows and Android). Reconstructed C/C++ is compiled with the original Metrowerks
compiler and must reproduce the retail ARM9 binary byte for byte.

The method skills (`decomp-code-rules`, `matcher` and others) come from
`lemiur/Game-Decompilation-Skill-For-Claude` (commit `eedfe28`) and are not
included here. They describe the general decompilation method; **this file is the project profile** they read
and overrides them where they disagree.

Read `docs/DECOMP.md` before touching a new file: it records the established
porting workflow and the DQV-specific compiler/tool quirks.

## Objective and the byte gate

- The goal is an exact match for every function: identical instructions,
  constants, and ordered relocation targets.
- **The gate is the whole ROM.** `ninja` must end with `dqv_eur.nds: OK`
  (the SHA-1 check). A function only counts as decompiled when its range is
  claimed `complete` in a delinks file and the gate stays green.
- `python tools/progress.py` reports the share decompiled: game code matched
  in C (`src/`, the functions still parked as asm left out) plus libraries
  built from source (`libs/`), each also shown apart, with the parked asm and
  the code not decompiled yet; the same count as the dashboard. Parked files:
  `grep -rl "ifdef NONMATCHING" src libs`.
- Byte-identical is necessary but not sufficient: the source must also pass the
  `decomp-code-rules` reader test. Do not claim a match from a fakematch
  (dummy locals, `volatile` carriers, empty blocks, offset casts, reused
  variables). Park honestly instead.

## Authority and evidence, in order

1. `config/eur/arm9/symbols.txt` — DQV's function/data addresses, sizes, ARM/Thumb.
2. `build/eur/asm/_dsd_gap@*.s` — dsd's disassembly of unclaimed DQV ranges.
3. `ref/dqiv/` — DQIV-DECOMP: same engine family, NitroSDK and many identical
   functions. Its file list (`ref/dqiv/config/eur/arm9/delinks.txt`) gives the
   likely source path for a range.
4. `libs/NitroSDK/` — ported NitroSDK sources (from DQIV-DECOMP / NitroSDK).
5. `orig/baserom_dqv_eur.nds` and `extract/eur/` — the retail bytes themselves.
6. `docs/DECOMP.md` — accumulated findings.

Names come from evidence: surviving source, symbols, DQIV, strings, RTTI,
mangled names. If there is none, keep DQV's placeholder `func_<addr>` /
`data_<addr>` (the project convention) and record the naming as open work.

## Toolchain

| what | value |
|---|---|
| game code (`src/`) | mwccarm `2.0/sp2p2` |
| libraries (`libs/`) | mwccarm `2.0/sp1p2` |
| game flags | `-O4,p -enum int -char signed -proc arm946e -fp soft -interworking -gccext,on -Cpp_exceptions off -RTTI off` |
| library flags | `-O4,p -inline noauto -ipa file -str noreuse -enum int -char signed -proc arm946e -fp soft -interworking -w off -sym on` |
| linker | mwldarm, dsd-generated LCF, `-dead`, section `KEEP`/`FORCE_ACTIVE` lists |

- Regenerate the build after editing `delinks.txt` or adding a source file:
  `python tools/configure.py eur`.
- One object: `ninja build/eur/libs/NitroSDK/src/rtc/rtc.o`.
- Do not change `MWCC_VERSION` to fix one file; if a literal pool or `-O4,p`
  result needs another compiler, record why in `docs/DECOMP.md` first.

## Generic verbs → this project's commands

| verb | command |
|---|---|
| `build` | `python tools/configure.py eur` then `ninja` |
| `match <unit>` | DQIV-source port: `bash tools/setup_tu.sh SRC START END`; hand work: add a temporary `.text`/`.bss` entry to `config/eur/arm9/delinks.txt`, build the object, then `python tools/fpair.py OBJ START END`. Drop the temporary entry with `python tools/untu.py SRC`, never a `git checkout` of a delinks file (it also wipes every other uncommitted entry; `docs/DECOMP.md` step 3 still says checkout), then `python tools/port_tu.py --at START SRC` |
| side by side | `python tools/side.py OBJ SYMBOL ADDR [-t] [-a]` (llvm-objdump both sides, aligned, for functions of different sizes) |
| retail range | `bash tools/dqasm.sh START END` (main), `bash tools/ovasm.sh OVxxx START END` (an overlay's gap, Thumb) |
| `diff <function>` | `python tools/idiff.py OBJ SYMBOL ADDR` (overlay: prefix `DQ_MODULE=ov001`) |
| byte diff | `python tools/bdiff.py OBJ SYMBOL ADDR` (long functions with a mid-function pool) |
| pair by likeness | `python tools/fmatch.py OBJ START END [-a]` (DQV reordered a file) |
| `report` | `python tools/progress.py` |
| `gate` | `ninja`; the last line must be `dqv_eur.nds: OK` |
| `disasm` | `build/eur/asm/*.s`; addresses/sizes in `config/eur/arm9/symbols.txt` |
| `xref` | `Select-String`/`rg` over `build/eur/asm/`, `config/eur/arm9/symbols.txt`, `src/`, `libs/` |
| `class` / layout | DQIV headers in `ref/dqiv/include`, DQV vtables via `tools/vtable_names.py` |
| `permute` | no general permuter; use the `scratch/nm_*` harnesses (`tools/nm_try.py`, `tools/nm_dis.py`) for a diagnosed codegen residue |
| `rules` | no automated rule checker; apply `decomp-code-rules` manually |

For a function range, the object's functions are laid out at `START` in symbol
order by `tools/textmap.py`; `fpair.py` pairs our functions in order against
DQV's symbols in `[START, END)`. `same` means byte-identical after zeroing
relocations.

## Annotations, parking, and what counts

- A complete delinks entry is the annotation. Temporary entries used while
  hand-decompiling must be removed or turned into the final `start/end` range
  before committing.
- **Original assembly functions** (the retail code was written in asm): keep an
  `asm` body and say so in the file header. They are `ORIGINAL-ASM`; the bytes
  are authoritative and they are not a claim that the source is C.
- **Parked C:** when a C reconstruction is stubborn, the project allows the
  matching `asm` body with the attempted C kept under `#ifdef NONMATCHING`
  (see `docs/DECOMP.md`). This is a park, not a match: document it,
  do not count it as decompiled, and never present it as done.
- Do not paste generated assembly under the name of a C function unless that is
  the documented park.
- Data and vtables belong in their delinks ranges; extend a `.bss` end by hand
  when the file's code does not reach a global that another file references.

## mwcc dialect and codegen quirks (DQV-specific)

- `#pragma thumb on` before Thumb functions; `#pragma thumb reset` before an
  `asm` function that must stay ARM. Without it mwcc emits ARM and every size
  is wrong.
- `bl` to an ARM function is turned into `blx` by the linker (interworking).
  You normally do not write `blx` yourself.
- 64-bit products: signed → `_ll_mul`, unsigned → `_ull_mul`. Cast to `s64`
  where retail uses signed multiplication, or the link fails on `_ull_mul`.
- Division by a non-power-of-two emits `_s32_div_f` for signed operands; declare
  operands `s32`/`int` to get it.
- Spin/wait loops on hardware or shared words need `vu16`/`vu32` (volatile):
  non-volatile emits `ands` + `cmp`, volatile emits `tst`.
- sp2p2 vs sp1p2 places literal pools differently in long functions; if one
  function's pool lands elsewhere, check the compiler version before reshaping
  source.
- `-dead` removes unreferenced code and data: add a function to
  `config/eur/force_active.txt` if DQV keeps it and nothing in source calls it.

## Style

- Follow the surrounding file and the DQIV/NitroSDK source it came from: same
  brace/indent style, same type names, same comment voice. Do not restyle a
  working file.
- New code uses typed members and real structs; no offset casts or local
  layout-view structs except in the already-ported code where they are
  documented project scaffolding.
- One declaration per type and global in the owning unit/header.
- Named constants over magic numbers when the SDK/retail evidence names them.
- Keep `func_<addr>` / `data_<addr>` placeholders until evidence arrives; never
  invent a confident-sounding name.

## Project-specific exceptions to `decomp-code-rules`

- **R18 (no assembly bodies):** allowed for (a) functions the original wrote in
  assembly, marked `ORIGINAL-ASM`, and (b) documented `NONMATCHING` parks.
  Neither counts as a C match; (b) is open work.
- **R7 (names):** DQV placeholder `func_`/`data_` names are accepted while the
  original name is unknown; naming is open work, not a failed match.
- **Porting scaffolding:** `tools/port_tu.py`, `tools/fix_relocs.py`,
  `tools/textmap.py` and the delinks sections are project tooling, not source
  style; generated names they introduce are placeholders to be fixed later.

## Code-rules profile (the `decomp-code-rules` "Project profile")

| item | this project |
|---|---|
| dialect (R22) | mwcc 2.0 C++, pre-C++98 in practice (no `nullptr`, nothing from C++11); `#pragma thumb on/reset`, `#pragma ipa file`, `#pragma dont_reuse_strings on` are real tools of this compiler; `ARM` / `THUMB` function prefixes |
| naming, game code (`src/`) | DQIV-DECOMP's: classes `CamelCase` (DQV-only classes `Dqv...`), methods `camelCase`, members with a trailing underscore (`phase_`), statics `s_name`, globals `g_Name`, namespaces `dss`, `dssrand` |
| naming, libraries (`libs/`) | NitroSDK / NitroSystem / MSL as published: `OS_Function`, `NNS_G3dFunction`, SDK types (`u16`, `vu32`, `fx32`) |
| placeholders (R7) | `func_XXXXXXXX`, `func_ovNNN_XXXXXXXX`, `unkfunc_dqv_XXXXXXXX` (DQV-only), `data_XXXXXXXX`, members `unk_XX` by offset |
| layout | 4-space indent, a function's brace on its own line, `if (...) {` on one line; follow the file's DQIV original |
| file banner | `// Dragon Quest V: from DQIV-DECOMP's <path>, changed to DQV's` (or `// Dragon Quest V: not in DQIV.`), then what DQV changes |
| line information (R23) | none: the retail ROM has no debug info, so layout and comments are [free] unless a `__FILE__`/`__LINE__` or assert string is in the bytes |
| evidence for names | `symbols.txt`, DQIV-DECOMP (check: `tools/import_dqiv_names.py` guessed some names wrong), debug-page strings in the ROM, NitroSDK headers |
| parking (exempt from R37) | `#ifdef NONMATCHING` with the asm fallback (documented park); work in progress in `scratch/*_wip.cpp` (a `.cpp` left in `src/` is compiled and linked even without a delinks entry, and shifts the whole program); functions DQV's linker removed go in `#if 0  // not in DQV: ...` |
| hardware `volatile` | real: MMIO (`0x04xxxxxx`) and SDK `vu16`/`vu32` wait words pass R17; any other needs a `// volatile: <evidence>` note |

## Repository facts the skills do not know

- **Line endings:** some config and header files are CRLF. Edit them as bytes
  or keep their endings; Python on Windows writes CRLF unless `newline="\n"`.
  Bash heredocs strip backslashes: write C++ with an editor tool.
- **Worktrees (orchestrator):** a fresh worktree lacks the gitignored inputs
  `orig/`, `extract/`, `ref/`, `tools/dsd.exe` and `tools/mwccarm/`. Link or
  copy them in before the first `build`, and give each worktree its own
  `build/`. Almost every port edits `config/eur/arm9/symbols.txt`,
  `delinks.txt` and `relocs.txt`, so parallel lanes conflict there: merge
  one lane at a time and rebuild after each.
- **The modded build:** `ninja mod` builds `dqv_eur_mod.nds` from the same
  sources with the `DQ5_MOD` blocks on (the Android runtime's game changes).
  A `DQ5_MOD` block must leave the matching build unchanged. The mod is
  linked twice (`build/eur_mod/pre/`, then `tools/mod_lcf.py` pads each
  modded section to its original size) because the runtime
  (`runtime/src/dqv_eur.h`) reads the game at retail addresses. Keep
  `DQ5_MOD` blocks through cleanups.
- **The PC build** (`pc/`, `python tools/configure_pc.py`, `docs/PC.md`)
  compiles `src/` and `libs/` with clang, with `DQ5_PC`, `NONMATCHING` and
  `DQ5_MOD` defined. A `DQ5_PC` block must leave the matching build
  unchanged; keep `DQ5_PC` blocks through cleanups. A parked function's
  `NONMATCHING` C is what the PC runs, so keep it correct.
- **The runtime** (`runtime/`, `android/`) and the PC build (`pc/`) are not
  part of the decomp; decomp lanes leave them alone. `docs/THOR_NATIVE.md`
  and `docs/PC.md` cover them.
- **RetroAchievements must keep working.** The
  runtime runs the DQV set (game 4655) with rcheevos
  (`runtime/src/achievements.cpp`): it reads the game's memory at the DS's
  own addresses (main RAM 0x02000000-0x023FFFFF, DTCM 0x027E0000) every
  frame, and identifies the game by hashing the cartridge dump `dqv.nds`
  (header, ARM9, ARM7, icon). So: game data must stay where retail has it,
  with retail's layout: struct sizes and field order, globals' addresses,
  heap allocation sizes and order (a `DQ5_MOD` block or a runtime change
  that allocates more, or moves a variable, shifts what the set reads).
  The matching build guarantees this for decompiled code; mod blocks and
  runtime features do not, so check them against it. Never hash or
  identify with `dqv_mod.nds`. Check after a risky change: log in
  (Settings > RetroAchievements), the log shows `Identified game: 4655`,
  and `files/ra_preview.req` shows the pop-ups.

## Commit and gate policy

- Never commit while `ninja` is failing or the last line is not
  `dqv_eur.nds: OK`.
- Keep the gate green while iterating; a mismatch in one range must be parked or
  reverted before the commit.
- Commit message style: `Decompile <thing> (<file>, 0xSTART-0xEND)`.
- Update `docs/DECOMP.md` with new compiler/tool findings and parks, so the next session does not re-discover them.
