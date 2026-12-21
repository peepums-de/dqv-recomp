# Decompiling DQV

Files are brought over from DQIV-DECOMP (`ref/dqiv`) and changed until they
compile to DQV's exact bytes. `ninja` checks the whole ROM's sha1, so every
entry marked `complete` in `config/eur/arm9/delinks.txt` is byte-identical.

How to read this: Part 1 is the method (compiler, workflow, overlays, what DQV changed,
the libraries). Part 2 is how mwcc orders a file's data and what each wall taught about
it. Part 3 is the code-level lessons (register and scheduling residues, inline copies and
the link). Part 4 tells how the four big walls fell. Part 5 holds the per-overlay notes as
reference. Sections keep the dates they were written on; the history of each item is in
git (`git log -S "<name>" docs/`). A scratch/ path the tree no longer has was a one-off in a
lane's worktree that was never committed; the text keeps its name for what it did.

- Part 1: How the work is done
  - Compiler
  - Workflow for one file
  - Overlays
  - What DQV changes, and how it shows
  - Ported files
  - Libraries (libs/)
- Part 2: How mwcc lays out data: the model and its lessons
  - Object order, the full model (2026-10-28, tools/object_order.py)
  - A global used before its definition is created at its definition (2026-10-29)
  - When mwcc creates a file's objects (BillboardItem probes, 2026-10-30)
  - An unreferenced static kept by a dropped function (2026-10-30)
  - Static initializers alone (2026-10-30)
  - A header's static in seven files (ov005, 2026-10-30)
  - The vector constructor's zero temporaries (2026-10-30, parked-2)
  - The town command file 0x02149D74 (2026-10-29): what decides the data orders
  - The town command file 0x02148F9C (2026-10-29): what it taught
  - An inline ARM constructor's copy before the constructor that takes its address (2026-10-29)
  - DqvSugorokuParts (ov001 0x0214d290-0x0214da98, 2026-10-29)
  - ov028's command vtables (2026-10-31)
  - Menu instance files (ov019 town, ov018 battle, 2026-10-30)
- Part 3: Code residues: registers, scheduling, inline copies
  - Register residue: temporaries are coloured in creation order (2026-10-29)
  - An unread counter kept on the stack is a reused variable (2026-10-29)
  - An argument read before the singleton call is an inline member's parameter (2026-10-29)
  - A register "swap" that is a wrong argument slot (2026-10-29)
  - Register parks reopened (ov003 SlimeRace, ov000, 2026-10-30)
  - A shared zero register from `&&` (2026-10-30)
  - An array element reached by its own literal is a pointer local (2026-10-30)
  - A literal pool placed later than ours: look at the loop before it (2026-10-30)
  - MPExchangePart, DebugConsole, DqvPartyActionBase (2026-10-29)
  - ov005 movement files (2026-10-29, overlays-4)
  - SlimeTouch's parks, second look (2026-10-30)
  - Object boundaries decide what a store can alias (Slime Touch, 2026-11-04)
  - Three small levers from the piece countdown (ov002 0x0212ad74, 2026-11-04)
  - The permuter's first crack: the stage mark (ov002 0x021292d4, 2026-11-04)
  - mwcc folds two reads of one expression, not a read through another (2026-11-04)
  - The in-place clear of a static array: what mwcc does not do (2026-11-04)
  - Loop locals at function scope: the register order follows the declarations (ov003 0x0212b1a0, 2026-11-04)
  - A select inside a shift: the shift moves the flag read (ov003 0x0212a8e8 slimeRaceDrawPartQuad, 2026-11-04)
  - One epilogue for every return: the value is already in r0 (ov028 0x0218a234, 2026-11-04)
  - Four moves on the piece helper: argument locals, a zero default, an index before its counter (ov002 0x0212a4fc, 2026-11-04)
  - The texture setup: a pointer kept across a call, stack slots by declaration, case order sets the exits (ov003 0x0212b5a0, 2026-11-04)
  - The matched twin's shape: an index computed in the loop, not stepped (ov019 drawMemberIconPages, 2026-11-04)
  - An inline accessor is not its expression: the walk's execute (ov028 0x0218a114, 2026-11-04)
  - A different type is a different expression: the monster book page (ov019 drawMonsterBookPage, 2026-11-04)
  - A pragma as a probe: the race line check (ov003 0x0212ab44, 2026-11-04)
- Part 4: The big walls and how they fell
  - MaterielMenuDraw in the build (ov019 0x02178ff8-0x0217be3c, 2026-10-30)
  - The sugoroku board in the build (ov001 0x0214ad44-0x0214d290, 2026-10-30)
  - BillboardItem in the build (ov001 0x0214e7f4-0x0214ea44, 2026-10-30)
  - The map particles in the build (main 0x02044d14-0x02045eec, 2026-10-30)
- Part 5: Overlay reference notes
  - Town overlay (ov001) notes
  - Battle overlay (ov000) notes
  - Slime Touch (ov002) notes
  - Sugoroku (ov028) notes

## Part 1: How the work is done

### Compiler

DQV's game code is built with **mwcc 2.0 sp2p2** (DQIV's is sp1p6). Most
functions come out the same with both, but sp2p2 places literal pools
differently in long functions (found on `drawMenuText`), and the order of a
file's statics in `.bss` differs. `MWCC_VERSION` in `tools/configure.py`.
After changing it, delete `build/eur/src` so every object is rebuilt.

### Workflow for one file

1. Find DQV's range: the file's functions are contiguous in DQV's code. The
   symbols around it (`config/eur/arm9/symbols.txt`) and DQIV's file list
   (`ref/dqiv/config/eur/arm9/delinks.txt`) give the start and end.
2. `bash tools/setup_tu.sh SRC START END` (it copies DQIV's
   source, adds a temporary delinks entry, compiles, and runs
   `tools/fpair.py`). `fpair.py OBJ START END` pairs our functions with
   DQV's in order and says which differ; `-v NAME` prints both
   disassemblies of one.
3. Change the source until every function is `same`. Then drop the
   temporary entry (`git checkout config/eur/arm9/delinks.txt`) and run
   `python tools/port_tu.py --at START SRC`: it places the data sections,
   names DQV's symbols after the file's references (`tools/name_refs.py`,
   overlays too), rewrites references into the file's data as base +
   offset (`tools/fix_relocs.py`), builds and keeps the file only if the
   ROM still matches. `--keep` leaves a failed attempt in place to inspect
   (`build/port_tu_fail.txt` has the build output).

`port_tu.py --scan` lists DQIV files whose functions DQV has unchanged;
`--trial` compiles every near candidate at DQV's place.

Hand-decompiled files rename their symbols by hand too, and every symbol in
the delinks range must be renamed, even a 2-byte function (UseAction's empty
`initialize` was still `func_02021b98`). A missed name leaves that symbol
undefined and mwldarm emits a 16-byte veneer (`$Ven$lb$<name>`) for it,
shifting every later function and failing the gate while only `main`'s `bl`
offsets look different in `scratch/romdiff.py`.

### Overlays

The tools take `DQ_MODULE=ov001` (any overlay; `tools/module.py`): the
module's ROM, base, symbols, delinks and relocations. Field (town) code is
DQV's ov001, DQIV's ov000: mostly rewritten, so most files are hand work.
The headers are DQIV's (`include/ov000/town`), changed to DQV's layouts as
files are done (TownCharacter.hpp: DQV's character base and its vtable).

- `tools/idiff.py OBJ SYMBOL ADDR`: one function's instructions side by
  side, ours and DQV's, call targets and pool loads reduced so only real
  differences show (`!`).
- `tools/fmatch.py OBJ START END`: pairs a range's DQV functions with
  ours by likeness (not order), for files DQV reordered; `-a` lists
  every candidate.
- `tools/bdiff.py OBJ SYMBOL ADDR`: byte comparison of one function,
  for long functions whose literal pool sits mid-function (the
  disassemblers stop there).
- `tools/side.py OBJ SYMBOL ADDR [-t] [-a]`: both sides through
  llvm-objdump (same syntax), aligned with difflib, so a function of a
  different size shows where the extra or missing code is (`-t` Thumb,
  `-a` every line). `bl`/`blx` differences are the linker's (a Thumb
  callee), not ours.
- `tools/namecheck.py OBJ START`: after a failed port, wrong DQV symbol
  names in the file's range (stale DQIV names that collide with ours).
- `tools/vtable_names.py OBJ _ZTV... VPTR`: a file's vtable points at other
  classes' virtuals DQV only has placeholders for ("Undefined" when
  linking); this names them by pairing the slots with DQV's vtable (VPTR:
  what the constructor stores).
- A stale name on another function (port_tu: "the code implies X, DQV's
  symbols Y") is reset to its placeholder by hand first.
- DQV reads tables of `data/leveldata/*.dat` through `LevelDataTable`
  (`include/main/data/LevelData.hpp`); the character table decides a
  town character's type (DQIV had it in code).

### What DQV changes, and how it shows

- **Functions removed** (never called, DQV's linker dropped them): put them
  in `#if 0  // not in DQV: never used, its linker removed it`. A function
  the compiler emits by itself (a constructor or destructor twin) is
  skipped by `tools/textmap.py` when DQV has one copy; any other goes in
  `config/eur/dropped.txt`.
- **A global in a .bss section of its own** that the file's code never
  refers to (HeapLog's g_HeapLog, used only by UnkMemory): port_tu places
  only the sections the code reaches, so the delinks range misses it and
  the link says "Multiply-defined". Extend the file's `.bss` end in
  delinks.txt by hand to cover it.
- **A vtable the file's code does not store** (ModelObjectBase's, ModelObject's:
  their constructors are inline in other files) is not placed by port_tu.
  When another port starts referring to it ("Multiply-defined: virtual
  table for ..."), add the file's `.data` range to delinks.txt by hand,
  give each vtable a symbol, delete the `data_` names inside it, and write
  references to them as `to:<vtable> add:0x8` in every relocs.txt.
- **C1 or C2**: DQV keeps one constructor twin; if our code calls the other
  one, rename DQV's symbol to the one we call and list the twin in
  dropped.txt (ModelResource: C1).
- **Dead data keeps its place**: DQV's linker removed unused functions but
  not their data (MenuTemplate_battle's ITEM_ICON32 table) nor unused
  bss (DssCore's 0x20 bytes before the read buffer: a placeholder listed
  in `config/eur/force_active.txt`, whose names are joined with commas).
- **Inline functions from headers** (virtual functions written in the
  class) are emitted in every file that needs them, mwcc binding 13
  ("multidef"); the linker keeps the first. When DQV keeps its copy in a
  file not decompiled yet, the layout skips ours and `port_tu` marks DQV's
  symbol `weak`; `configure.py` gives dsd's weak symbols binding 13 too, so
  the original copy wins.
- **Files split or merged**: DQIV's MenuIconDisplay.cpp holds the hopping
  numbers, DQV has them in a file of their own; DQV's MenuBgDraw.cpp ends
  with name plate helpers that DQIV keeps in MenuPartsDraw.cpp.
- **ARM / Thumb**: DQIV's MenuSystem is ARM, DQV's Thumb.
- **Struct layouts**: new fields shift offsets. Read them from DQV's code
  (literal offsets in loads and stores) and give headers DQV's offsets in
  their comments (MessageWindow, MenuTextDisplay).
- **Removed functions keep their data**: DQV's linker drops an unused
  function, not the statics it uses. Keep such a function in the source
  (listed in `config/eur/dropped.txt`): its data takes its place in the
  file, and its presence changes how sp2p2 orders the other statics
  (TownCharacterBase's only came out right with DQIV's
  unkfunc_resetStatics and resetValue back). Try this before searching
  declaration orders.
- **Statics order**: sp2p2 lays out a file's data objects (statics,
  globals, vtables, its float/long constants) with a heapsort by size,
  ascending, run on the objects in reverse order of creation; the result
  is then split by section. Source statics are created in definition
  order, the vtable and the constants of the static initializer after
  them. Unreferenced globals (dead-stripped at link) still take part, so
  an extra `short unusedX = 1;` can shift the order. `tools/heap_order.py`
  models it: give the objects and sizes and the wanted order, it prints a
  definition order (checked on SaveLoad, TextAPI, ScreenEffect). A static
  initializer runs in definition order too, which fixes the order of the
  objects it constructs; move only the others.
  A float constant of a static's initializer (`s_unk0(0.0625f)`) is
  created just before that static; the vtables of the classes after all
  the statics; a .bss object takes part too. FollowCamera fit 234 test
  builds with that model and needed an unused 2-byte global after its
  three angle shorts (scratch/fc_solve.py: the model searched with one
  extra object of each size).
- **Statics after a function**: only the data defined before the file's
  first function goes through that heap sort. Without `#pragma ipa file`,
  data defined after a function is laid out in definition order (checked
  on a test file and DSSAObject, where DQV's whole .bss is in plain order:
  its statics follow the first function). With `ipa file` (BillboardCharacter,
  DisplayCharacter) everything was sorted. A constant made by a function's
  initializer (a VecFx32 = {...} copied from .rodata) is created when that
  function is compiled.
- **Vtables** take part in the same size sort; mwcc creates them in the
  order the classes are declared (not the order of their functions), so
  the include order can decide where they land (RenderObject.cpp includes
  Sprite2D.hpp and PolygonObject.hpp before Billboard.hpp for DQV's
  order). A vtable nothing refers to (no constructor linked) is dropped by
  our linker but kept by DQV's: list it in `config/eur/force_active.txt`
  (FORCE_ACTIVE in the linker script). scratch/ro_solve.py solved
  RenderObject's statics with tools/heap_order.py's model.
- **Twin names**: of a constructor's or destructor's two copies (C1/C2,
  D1/D2) DQV kept one, and the gap code calls it by whatever name
  symbols.txt gives it. When a ported file calls the other name (a
  derived class's destructor calls its base's D2), rename DQV's symbol to
  that name and list the other in dropped.txt, or the link keeps both
  (Position's D2 and Fix16's copy C1 for BillboardCharacter).
- **BillboardCharacter** (DQV): its statics' order came from the heap
  model with the vtables created last (BillboardCharacter's,
  TextureBillboard's, CharacterShadow's) and the literal constants
  (bcLiteral_*) placed freely; scratch/order/solve.py searched it.
- **Stale names**: `tools/import_dqiv_names.py` gave some DQV functions
  DQIV names by similarity; a few are wrong and collide when the real one
  is ported ("Multiply-defined"). Rename the wrong one back to
  `func_XXXXXXXX` / `func_ovNNN_XXXXXXXX`.
- **Files with CRLF**: some config and header files use CRLF. Edit them as
  bytes (or keep their line endings) so diffs stay small.
- **Register allocation** (code right, registers rotated). What moved
  mwcc's choices in FLDObject, roughly in order of how often:
  - statement shapes: `cmd = dl[pos]; pos++;` and `cmd = dl[pos++];`
    allocate differently, as do `list[n] = x; n++;` and `list[n++] = x;`;
  - local declaration order (only some functions care: search it);
  - a value read twice through a pointer: `if (light->mat_list != NULL)
    { list = light->mat_list; ... }` keeps `light` live one step longer;
  - a variable for one operand: `col = dl0[i]; if (col != dl1[i])
    dst = f(col, dl1[i]); else dst = col;` (load order and registers);
  - inline helpers (a small loop moved into an `inline` function);
  - `p = f(); p = round(p);` versus one expression;
  - DQIV-style declarations at the top versus at first use.
  Compiler version (2.0 sp1p6 to sp2p4) and `#pragma scheduling` made no
  difference. A harness that compiles many variants in one file and scores
  each against DQV's code makes this fast (FLDObject used `scratch/ra/`:
  score.py, declsearch.py, drawh.py).
  But check its findings in the real file (scratch/try_fn.py): with
  `#pragma ipa file`, many copies of a function in one file are compiled
  differently, and the harness showed no change where the real file did.
- A function that will not match can be kept as DQV's instructions in an
  mwcc `asm` function, so the rest of its file links (FLDObject::draw, under
  `#ifdef NONMATCHING` the C). mwcc's ARM asm: `stmdb`/`ldmia` (not
  push/pop), `mov rd, rm, lsl #n` (not lsl), `bl` also for Thumb targets
  (the linker makes it blx), literal loads as `ldr rX, [pc, #off]`, data as
  `dcd sym`, plain labels; the file's statics by their C names, other
  symbols declared extern "C". scratch/draw_to_asm.py converts dsd's
  disassembly. scratch/reloc_map.py pairs a matching file's relocations
  with DQV's to name what DQIV called func_XXXX.
- Thumb asm functions take the old Thumb mnemonics: `add`, `sub`, `mov`,
  `lsl`, `mul rd, rm` (two operands), `ldmia`/`stmia`; literal loads as
  `ldr rX, [pc, #off]` from the word-aligned pc; `lsl r0, r0, #0` for a
  0x0000 halfword (no dcw); `dcd sym+0x10` works; static members by their
  names. scratch/thumb_to_asm.py converts (HaveStatus levelup, debugLevelup).
- A little function other files call is a template instance, not a static:
  DQV made dss::clamp<short> in HaveStatus.cpp. Explicit specializations
  (`template <> short dss::clamp<short>(...)`) put it there without a local
  copy of clamp<int>. A call to a local symbol from the gap links to a
  veneer to address 0: look for a 16-byte bx-pc stub in the image.
- NONMATCHING harness (2026-10-24): tools/nm_try.py FILE NAME SYMBOL ADDR
  FORMS tries each C form of a `#ifdef NONMATCHING` function (forms split by
  `====`; `-k` keeps the best; NM_CC=2.0/sp2p4 and NM_FLAGS="..." compile
  with another mwcc or other flags), tools/nm_dis.py ... FORMS INDEX prints
  both disassemblies (NM_ARM=1 for ARM code), scratch/zero_pool.py lists
  DQV's Thumb functions that load a literal 0 from the pool and which of
  them are matched (the idiom's C).
- A loop counter's 0 loaded from the literal pool (`ldr rX, =0`): Thumb
  `mov` sets the flags, so when the loop's zero-trip test reuses the flags
  of the instruction that computed the bound (`lsr n, size, #1` ... `beq`),
  the `i = 0` between them must be a flag-neutral pool load. The source
  computes the bound before the loop: `n = (unsigned)size / 2; for (i = 0;
  i < n; i++)` (unicodeToSjis; declared table, n, i in that order for the
  registers). Same idiom elsewhere: a value copied with `add rX, r0, #0`
  (flags) right before a loop over it (func_0202b040).
- A value kept in a scratch register for an else branch (debugLevelup's
  `str r1` without a reload): read it once into an `unsigned int` right
  after the struct copy and use that; the same with `int` or read later,
  or two `entry.exp` reads, reloads from the stack.
- setTilePixel: `color <<= s` before the store expression (in place).
- Still open after this round (every local rewrite tried gave the same bytes;
  compiler versions sp1 to sp2p4, -g off, -thumb, ipa file, scheduling off
  change nothing): initSjisTables (2: DQV `str sizeE0` before `mov r1, #0`,
  ours after), Utf8Iterator::decodeChar (10: the 3-byte case colours p[0]'s
  mask result r0 and p[1] r1 in DQV, ours r1/r0, so DQV processes c1 first;
  int temps for the masks get the loads right), flipTileHorizontal (8: DQV
  loads the word into r6 and shifts it in place, ours loads into r5 and
  copies; the 7th nibble's copy likewise), HaveStatus::levelup (14: in the
  protection and HP max sections DQV reads the base stat before the local
  one and keeps the next section's load after the store, as if unscheduled;
  strength and MP max are scheduled like ours; a dummy value live across the
  block or junk at the end of the function does not move it).
- FLDObject::draw (C), still 17 halfwords off (all in the viewport block after
  func_0206b294): DQV increments y2 and x2 in place in r2 and stores each at
  once; ours puts the results in r5/r9 and stores all four before the first
  func_0206e154 call. No change from: the 24 statement orders, `++`, `+=`,
  `--x1` in the call, arrays or structs for the four ints, an inline helper
  through pointers (with or without the func_0206b294 call), inline helpers
  for the matrix, rotation or plane blocks, the camera position block's
  forms, the four ints' types, scope and declaration order (1800 random
  orders of the top and inner declarations, in the harness), the order of
  the four corner calls.
- **NitroSystem in DQV checks NULL** in its resource lookups
  (`NNS_G3dGetShp`, `NNS_G3dGetMat`, `...DataByIdx`, `...NameByIdx`): see
  g3d.hpp.

### Ported files

See `delinks.txt` (entries marked `complete`). The message window and menu
display chain is C++: MenuDisplay, MenuDisplayManager, MessageWindow,
MenuTextDisplay, MenuWindowFrame, MenuFrameDisplay, MenuYesNoDisplay,
MenuArrowDisplay, MenuSpriteDisplay, MenuDummyDisplay, MenuFaceDisplay,
MenuIconDisplay, HoppingNumberDisplay; the BG menu layers MenuBg,
MenuBgDraw, MenuPartsDraw (every menu entry type), MenuMsgSystem,
MenuSystem, UiMsg; the menu logic MenuManager, MenuSubManager, MenuBase,
MenuItem, MenuUpdateAssist, MenuTemplate_Common, CommonMenu_YESNO,
CursorMoveGridLoop; text: MessageMacro, MsgVar, BadWordList; MonsterData.

Also ported: MenuAPI, TownMenu_MESSAGE (the message menu scripts use), ExecTask (with DQV's ExecTask2 and ExecTaskManager2).

FldCollision (0x02068a14): DQV's surface types are `id >> 16` (22 of
them, DQIV `(id >> 12) & 0xf`, 14); an erased surface hit is listed in a
second array (0x10c); the stage decides which map objects are "anim"
objects (`FldCollisionFilter`); a polygon only replaces a surface type
already found if the position is between its ends; `characterColl` and
`computeCollWall` refresh the wall search area (UPDATE_WALL_SEARCH_AREA).
That last one had to be a macro: as an inline function its margin was
either read too early (an `fx32` argument) or cost a temporary (a
`Fix32` one), and the inlined locals took other stack slots.

GameMonster (0x02057c78) and GameMonsterData (0x02057d2c): DQIV's two
files, Thumb in DQV, in DQIV's order. DQV keeps DQIV's definitions of
the empty DataCache virtuals and DSSACharacterData's constructor and
destructor in place but as ARM (`ARM` on those four); the monster
number to file table (DQIV's LinkList) is set from outside
(func_02058098); both caches can be emptied (func_02057e04,
func_020580a4). The project's own message-pack loader was also called
DataCache (its mangled names clashed): it is MsgPackCache now
(src/main/data/MsgPackCache.cpp).

StageLink (0x0200a53c): DQIV's file with maps by number (999 the world,
exit | 0x70000 there) and DQV's MapLink, whose types are in
include/main/fld/MapLink.hpp now. Its statics' order was searched
(scratch/_sl_perm.py: every order of the definitions, kept one of the
six that match). What MapLink's search returns (an exit's u16 name
field, used as `char*` by getName's callers) is still open.

Profile, ProfileCollect, ProfileDeliver (0x0203f970-0x02040cec): DQIV's
three files, Thumb, with DQV's own save (include/main/profile/Profile.hpp:
system, party, 97 members, place, state, 202 monster records, 25 envoys;
0x3B50 bytes). The game state it saves is declared in
include/main/global/DqvSaveTargets.hpp (g_Party's money, bag and member
slots, the envoys, ...). Things that decided the code:
- Two "field" strings: mwcc merges equal strings only within a file, so
  collect and deliver are two files (as in DQIV).
- A value read through an inline accessor stays in a register: the bag
  (`g_Party.getHaveItemSack()`) and the member slots
  (`g_Party.getSlots()`, g_Party.slots_ at +0x4AC) only match that way;
  deliverDATA keeps the slots in a pointer local at its top (see
  PartyStatus below).
- `CharacterStatus::getIconIndex()` (int) and `setIconIndex()` wrap
  HaveStatus's: the int return is why DQV truncates the icon (lsl/lsr).
- Equal-looking statements kept apart (`if (bit clear) 0; else 1`, a
  local read before a call, `Record*` per iteration) were each found with
  scratch/_try_variants.py (FILE OBJ START END FUNC VARIANTS.py: tries
  replacement sets and prints fpair's line for each).
- func_0204088c is parked (asm, the C under NONMATCHING): two registers.

UseActionParam, BaseItem, UseItem (0x02022860-0x020233b4): DQIV's files in
that order (DQIV had BaseItem after UseItem). DQV's UseItem reads an
item from LevelDataTable's item_list into UseitemData_ before each
question (`ItemListRecord` in LevelData.hpp); its flags are read as
`(char)((flags & mask) >> shift)`, the code mwcc makes for a signed char
byte, as TownFurnitureItem does. getItemType and unkfunc_dqv_02022960 share
an inline type conversion (same switch, same odd case order). Six name
sort tables of 264 halfwords: mwcc lays out an array file's first five
definitions in reverse and the sixth last (DQIV's are the same), so
retail's JP, IT, EN, FR, DE, ES order is defined DE, FR, EN, IT, JP, ES.

Next candidates and what blocks them:
- MenuInstances (0x0201a874, five one-instruction functions and the
  globals' constructor): done 2026-10-30. DQV emits the empty
  CommonMenu_APITEST functions in the reverse of their vtable order:
  `#pragma ipa file` does that (inherited inline virtuals first, then the
  class's own in reverse declaration order; without it they come in
  declaration order, inherited last). The fourth object is a
  DqvMessageQueueMenu (DQIV's TownMenu_TOWN place); that file now owns
  its vtable (.data 0x020997c4).
- TextHook: done (2026-10-28, see below).
- MenuIconData: DQV's data loader class at 0x0206dc2c.
- MenuCommonDraw (0x0201b0f8): DQV's party windows differ a lot.

Compiler habits seen (sp2p2): string literals in an initialiser are
emitted sorted by size, ties in an unstable order that depends on how
many such literals the file has (MenuAPI needed a stand-in for a removed
function's literal); a file's statics are laid out in an order that
depends on their declaration order but not simply (UiMsg's was found by
search).
A file's vtables come out in the reverse of the order their classes are
declared (ExecTask's header declares DQV's ExecTask2 before
ExecTaskManager); a class whose functions the code never names by our
symbol is dropped by the link, so name DQV's func_ symbols first.

More habits (DqvGlobal, 2026-10-25):
- `static char x[8] = ...` (string literal or braces, static or not,
  aligned(4) or not) gets a .data section of its own; the file's ints and
  vtables share one. Their order follows the declarations in ways that
  look arbitrary (two arrays came out swapped; declaring them the other
  way round fixed it). Words just before a file's strings that the code
  reads base + offset can be the previous file's data: DqvGlobal's three
  map numbers are `extern int data_02093e2c[3]`.
- A field far into a global (g_BattleResult + 0x4e0) is reached through a
  pool word symbol + 0x480 and a small offset: dsd names that word as its
  own data_ symbol inside the owner's .bss (data_020d41f8). Write the real
  field, not a new object.

More habits (status files, 2026-10-22):
- A string a file uses can be the next file's data: our compiler puts a
  file's own string before its vtable, so when DQV has it after, declare
  it extern and give it a global name (HaveItemSack's "----").
- A destructor the derived classes call is D2: when a port starts calling
  the base destructor, rename DQV's symbol from D1 to D2 (BaseHaveItem).
- DQV's class copy assignment shows as a call to the base's operator=
  followed by a member-wise copy loop (HaveItem::setup): write `*this = x`.
- Names imported from DQIV can be wrong in DQV: check a vtable's entries
  (scratch/vt_names.py pairs our vtable with DQV's) and DQIV's file order.
- The survey's "close" matches for tiny functions are often unrelated
  (CommonChapterTitle, BuildDate are not in DQV).
- A .cpp left in src/ is compiled and linked even without a delinks entry:
  park work in progress in scratch/, or the whole program shifts (a stray
  DSSAObject.cpp moved ModelAnimation by 0x10).
- -dead strips functions nothing calls (FldStage's isExist, execAnime,
  getDrawTick, setPosByObjectID), and with them their callees (ModelResource
  shrank): list them in config/eur/force_active.txt. To find the first moved
  symbol, compare the xMAP's addresses with symbols.txt.
- A member's type can differ from DQIV's: the vtable a constructor stores
  tells (FldStage's m_data is a DqvDataObject, not an LZDataObject).
- Parked, mostly matching: scratch/BgScreenBuffer_wip.cpp (17/20: register
  choice in setTilePixel, flipTileHorizontal, mapCharBufferToScreen),
  scratch/TextConvert_wip.cpp (5/9), scratch/DSSAObject_wip.cpp (0x0205318c-0x02054760)
  and HaveBattleStatus (0x0201160c-) are reworked in DQV.

DQV's message window, as decompiled: a ninth window type (7: no margin,
lines centred, drawn on a full-screen frame), `%3`/`%4` centring marks in
the text, a print delay between characters (10 frames more after a 0x3222
pause mark), shake repeats and a shake request, control code 0x3221.

### Libraries (libs/)

Library files come from DQIV-DECOMP's libs/ with scratch/port_tu_libs.py
(port_tu.py for libs/; `--at ADDR` places a hand-edited copy).
scratch/libcmp.py FILE [COPY] compiles one and lists which of its functions
DQV has byte for byte and where; scratch/libsweep.py runs it over every file
not ported yet. DQV's SDK and MSL are newer than DQIV's, and it shows:
- Functions DQV does not use are gone (its linker stripped them): DQIV's
  copy keeps them. Remove them from our copy (cache.c, cpustat.c, mem.c,
  string.c, mbstring.c); one DQV keeps that nothing calls goes in
  config/eur/force_active.txt (OS_DisableProtectionUnit).
- Some C functions are Thumb (`#pragma thumb on`: OS_Wait, OS_Terminate,
  OS_InitAllSystems, os_vramexclusive, the exception handler installer).
- In asm functions DQV has a branch pair where DQIV has a conditional
  instruction: `addne r0, r0, #1` is `bne @a; b @b; @a: add r0, r0, #1; @b:`.
  Branches and ldm/stm stay conditional, bx is expanded.
  scratch/condbr.py does it (os_context, math, mi_uncomp, os_exception).
- A few were rewritten: LZ77 reads the extended format (mi_uncomp), the
  ortho and camera matrices come from MTX_OrthoW/MTX_LookAt (g3_util),
  the user exception handler call (os_exception), MATH_CalcSHA1 (math).
- DQV's symbols sometimes split a function's unreachable last instructions
  off as a function of their own (__dorounddecup, ExceptionHandler's big
  function) or merge two (_ll_udiv and _ull_mod): fix symbols.txt.
- Names: port_tu renames DQV's symbols to DQIV's, and DQIV's are often its
  own addresses (func_0207b844). When such a name is also a DQV address of
  another symbol, the delinked code's references go to the wrong place
  (init.c broke a pointer): name_refs.py now refuses a name another symbol
  has; write DQV's addresses in our copy instead.
- The Runtime's C++ files keep `#pragma exceptions on` (it changes their
  code); DQV's exception table is empty, so configure.py leaves .exceptix
  to -dead.
- Not every SDK file is in DQIV: rtc.c (0x020775a0, RTC external/convert)
  was written from NitroSDK's RTC sources. Its empty `case` labels are
  needed: they set a switch's range, and so whether mwcc builds a jump
  table or a chain of compares (`case RTC_PXI_RESULT_FATAL_ERROR:` above
  `default:` gives the 5-entry table).
- Thumb conditional branches only reach about 256 bytes. A `beq` that
  becomes `bne +2; b far` in DQV can come from the function being longer
  further down, not from the `if` itself: fix the later difference first.

## Part 2: How mwcc lays out data: the model and its lessons

### Object order, the full model (2026-10-28, tools/object_order.py)

Measured on test files compiled with sp2p2 and the game flags
(scratch/so/exp*.py; scratch/so/mwtest.py compiles a source and prints
its sections' order). The earlier notes above ("Statics order", "mwcc's
object order under `#pragma ipa file`") are special cases of this.

- The compiler creates a list of data objects as it parses and compiles
  the file. With `#pragma ipa file` the whole list is reversed and
  heapsorted by size (the classic max-heap sort, ascending result; equal
  sizes come out in the order the sort's swaps leave them: n equal
  objects created a, b, c, d come out c, b, a, d), then .data, .bss and
  .rodata each take their objects in that order. Without the pragma only
  the objects created before the first function are sorted that way; the
  objects created after it follow in creation order (GlobalDQ4,
  FieldLargeMap).
- What creates an object, and when (ipa file):
  - a static or global object (also a const one with a constructor, which
    goes to .data): at its declaration. The temporaries of its
    initializer (a literal bound to a `const T&` parameter, 2 bytes for a
    short, 4 for an int or float) just before it, each a .data object. A
    destructor record (12 bytes) just before the object.
  - a function-local static with a guard: at the function's declaration,
    in the order guard, destructor record, object (BookCamera's and the
    3D camera's getSingleton).
  - a `static const` scalar (int, float, double) is not an object at its
    declaration: it is created when the static initializer first takes
    its address (`Fix32(const float&)` from `s_distanceF`), after every
    declared object, the last one used first. An `extern const`, a
    `static const` array, a `static const` struct or a class static
    const member is created at its declaration. A const used by value
    creates nothing.
  - a vtable: after everything declared, in REVERSE class declaration
    order (measured 2026-10-29 with vtables of 16, 20 and 24 bytes: the
    same whether the destructors are defined before, between or after
    the statics; the include order of class headers therefore counts
    backwards). Each vtable is a .data section of its own; the sort
    decides the section order.
  - a function's `const int` locals (.rodata objects dropped by -dead):
    after the static initializer's constants, last function first, in
    declaration order inside a function; a function-local static with a
    constant initializer (`static int x = 3;`) at the same time.
  - string literals in code: not sorted, after the sorted objects in
    order of use. A float literal passed by value is a pool constant, no
    object.
- An unreferenced `static` array or struct with a constant initializer
  is dropped and takes no part (so an "unused" placeholder object only
  steers the sort when something refers to it; the two 8-byte .rodata
  stand-ins of ov001's BillboardItem_wip do not explain its order).
- One sort covers every section, so under `ipa file` the order of
  equal-size .rodata initializer templates (created when their functions
  are compiled, fixed by function order) follows the size sequence of the
  statics defined before them: main's MenuCommonDraw (2026-10-29) got its
  three groups of 8-, 12- and 28-byte templates in DQV's order by defining
  its 31 parts lists in a size order found by a hill-climb over the model
  (then equal-size lists swapped by name for .data); ov019's TownMenuDraw
  closed the same way, with its 8-byte icon strings in the model too. A
  .rodata run that is
  sorted except for a tail is a file boundary (DqvMenuText after
  MenuCommonDraw: two tables sorted apart). String literals a template
  refers to are created with it; a wide literal goes into the file's main
  .data section and moves the base the compiler addresses statics from,
  a char literal gets a section of its own.
- `tools/object_order.py predict SPEC` prints the layout of a creation
  sequence (`|` in the spec marks the first function of a file without
  the pragma); `search` tries the orders that satisfy `--before a<b` and
  `--group` constraints and prints those that give `--want 'bss: ...'`.
  The sort compares sizes only, so a search can be done on the size
  sequence and the names placed afterwards.
- Closed with it: the world map's 3D camera (the distance is a class
  constant: created first, which puts s_offset, the guard and s_distance
  in DQV's order), BookCamera (the same, with the singleton's static
  between s_angle and s_distance), GlobalDQ4 (the task-end function is
  a 4-byte static of its own before the 12-byte hook: mwcc puts a vtable
  pointer at offset 0 whatever the declaration order, also under
  multiple inheritance, so a member before the vtable cannot be
  compiled).
- FieldLargeMap's "fifth table" (closed 2026-10-29): two Vector2<int> at
  the end of .data, filled by the static initializer through pool words
  of their own, were the fifth and sixth entries of s_suimonBlock. mwcc
  addresses an array's first element from the section base and the
  later ones through their own pool words (symbol + offset), so a run of
  own-pool-word stores after a table is that table's tail, not a new
  object; a 48-byte table also sorts after the 32-byte ones. A const
  object defined after the first function still joins the one .data
  section (base-addressed), a non-const one goes to .bss.
- Status structs, DQV's byte members (2026-10-28, found through the
  compiler's PlayerStatus::operator= in ov005's FieldPartyDraw::setup,
  0x912 bytes): mwcc copies an array member of 8 bytes or more with a
  loop, a shorter one unrolled with ldrb whatever the element type, and
  a scalar member with its own type (ldrsb for a signed char), so a
  struct's copy code tells arrays from members. ActionDefence has 33
  `unsigned char` resistances at 0x08 (DQIV's names in the order
  setupPlayer and exec use them; 0x19, 0x24, 0x26-0x28 are DQV's,
  named by offset), HaveStatus five `signed char` at 0x16, and
  BaseStatus a `level_` at 0x13 (the saved record's level; DQIV has no
  such byte). DQV keeps PlayerStatus's C1 constructor (ov005 calls it).

### A global used before its definition is created at its definition (2026-10-29)

Under `#pragma ipa file` a file-scope object declared `extern` at the top, used
by a function and defined after that function (or after other functions) is
created where it is defined, not at the first use: in scratch/so/mmd_extern_exp.py
four equal-size `.data` arrays come out as the heap sort of the definition order
(A C B D), not of the first-use order (C B A D). So a data-order search may put a
list in any gap between functions, before or after its user, with an extern
declaration at the top; MaterielMenuDraw's search (scratch/o19mmd/anneal11.c)
had required each list in the gap right above its user, which was a style
assumption, not a compiler rule. The relaxed search removed every list
placement violation and left only same-size rodata initializer images whose
DQV order the heap sort does not reproduce (best states: 2 to 3 wrong pairs);
with those images' order as the only objective the search still ends at one wrong
pair, so the wall is the images' creation order, not the lists.

### When mwcc creates a file's objects (BillboardItem probes, 2026-10-30)

Checked on ov001's BillboardItem compiled without `#pragma ipa file` (scratch/bbi/,
tools/heap_order.py's reverse heap sort fits every probe):
- the class's vtable is created first (with its header), before every static;
- a static with a dynamic initializer is created at its definition, the float
  literal temporary of `s_scale(1.0f)` (Fix32(const float&)) right before s_scale;
- unreferenced zero-initialised statics and const arrays (which the link drops) are
  created at the end of the file, after every dynamic static, not at their
  definitions; an unused scalar `static const int` takes no part;
- a file of external objects (ov001's town command file 0x0212c630) without
  `ipa file` is not sorted at all: its objects and destructor records come out in
  definition order.

### An unreferenced static kept by a dropped function (2026-10-30)

mwcc drops an unreferenced static before the data sort, but keeps one that a function
of the file uses, even a global function nobody calls (the link then drops the function).
So an object DQV keeps with no reference in its code may come from a dead function left
in the source: BattleExecVictory's two Velorinman statics come back with DQIV's
InitBattleExecEvent00, and the first then serves as the code's base symbol for the .bss,
as in DQV. A .bss object stays in the ROM that way (the .bss is one section), while a
.data or .rodata object only that function uses would be dropped by the link with it.

### Static initializers alone (2026-10-30)

- ov018 BattleMenu.cpp (static initializer 0x02176714): the battle menus' 21
  instances, DQIV's ov015 BattleMenu.cpp in DQV's order. The .bss layout showed
  two class sizes the code never shows: BattleMenu_ATTACK is 0x88 (8 unused
  bytes after its item) and BattleMenu_ROOT 0xF8 (no isSimpleMenu_).
- ov005: seven 0x2C ARM initializers, each building one DataObject nothing
  uses, one per file (as DQIV's UnusedGlobalObjects). Under `#pragma ipa file`
  the static initializer is compiled at the end of the file, in the Thumb/ARM
  state then in force: a Thumb file whose initializer is ARM defines the
  object last under `ARM` (defining it first gives a Thumb initializer).
  Without the pragma (FieldLargeMap) the initializer takes the state at the
  objects.
- A static initializer that belongs to a parked file (ov000 0x0213ca00,
  BattleExecVictory's) waits for that file.

with those images' order as the only objective a longer run does reach zero (so the
images' order is reachable), yet with the lists' places added the floor stays at 2
over about 35 runs, including runs seeded from that solution: the lists' legal places
and the images' order are not jointly satisfiable under the model, which is exact for
our own compile. Parked for good; a source freedom the model lacks would be needed.

### A header's static in seven files (ov005, 2026-10-30)

- Seven ARM static initializers in a row (ov005 0x02135B50-0x02135C84), each building
  one DataObject that no code reads, with its destructor record (0x1C bytes of .bss
  each), between the .bss of FieldWindowSystem and DqvFieldUnk02134da0: a static
  defined in a header, one copy per file that includes it. They went to the seven
  files in that link stretch (include/ov005/fld/FieldUnkData.hpp).
- A file's static initializer takes the Thumb/ARM state at the END of the file, with
  or without `#pragma ipa file`: the state where the static is defined does not
  matter (a `#pragma thumb off` around the definition at the top still gave Thumb).
  DQV's are ARM in Thumb files, so the header goes after the functions and leaves
  ARM on.

### The vector constructor's zero temporaries (2026-10-30, parked-2)

- `dss::Vector3<T>::Vector3() : a(0L), b(0L), c(0L)` inlined gives three 4-byte .data words
  (the `const long&` temporaries), created in the written order of the initializers (not the
  members' declaration order: the first written gets the lowest id), shared by every inline
  copy in the file, and sorted with the file's objects. Their permutation after the heapsort
  depends on where they are created: in the board file the same written order came out A C B
  created at the top, C B A / B A C / C A B between the four statics, B A C from the first
  function to drawTimer, B C A from showTimer to the end and for the template instantiated at
  the end (the include's place makes no difference: a template is instantiated at the end; an
  explicit specialization is compiled where it stands, scratch/so/bd_pos*.cpp).
- No single written order fits every file under the template-at-the-end rule: DQV's board
  wants vx, vz, vy at the end, ScreenEffect/RenderObject/CasinoPokerDraw/PokerCard/DqvParticle/
  BillboardItem vz, vy, vx (scratch/so/worder_sweep.sh built all six orders), DqvSugorokuParts
  vx, vy, vz. The files encode this with per-file definitions (and BillboardCharacter with named
  literals). Open: the rule that makes one definition fit all (something else in DQV's
  sequence near the temporaries, or a creation point we do not reproduce).
- Arguments to `unsigned short` parameters: int locals are truncated (`lsls`/`lsrs` 16) at
  the call; DQV's locals were unsigned short (board setup's addSquare, 20 bytes).
- A compare of a global with a record's field: `global == rec->f` and `rec->f == global` both
  give `cmp global, field`; DQV's `cmp field, global` came from the field in a local first
  (`int mapNo = rec->mapNo_; if (mapNo == global)`, board loadBoard).

### The model holds on an original 267-object file: DQIV's TownCommand.cpp (2026-11-04, overlays-4)

DQIV-DECOMP's `src/ov000/Commands/TownCommand.cpp` (84 command classes, 84
objects with destructor records, a const Fix32, a function-local static
vector with its guard and a static int, four literal temporaries, three
`const int` locals, 85 vtables) is matched to DQIV's ROM, and our mwcc 2.0
sp2p2 compiles it to the same object as DQIV's sp1p6 (267 of 267 data
slots). It is the biggest original-source data layout we have, and the
model of this Part reproduces it exactly, with one placement corrected:

- creation sequence: `defaultSpeed` (a const object with a constructor,
  at its declaration); each object's destructor record then the object at
  the definition, in file order; the literal temporaries and the
  function-local statics at their functions (the compiler's ids, @NNNN and
  name$NNNN, number parse-time events in file order: a literal's temporary
  belongs to the first function whose own body holds it, inline
  expansions reuse it later); the vtables after everything, in reverse
  header declaration order (ScriptCommand's after them); and the
  functions' `const int` locals AFTER THE VTABLES, in declaration order.
  Their ids are parse-time ids, but the .rodata objects are created when
  the functions are compiled, after the vtables. Placed by id they wreck
  the whole sort (23 of 170 .bss slots); placed last, 170/170, 91/91,
  3/3.
- one heapsort of the reversed list over every section, as before.
- what does not matter, measured on the real file: the header's `extern`
  declaration order (reversed: same layout), the objects' names (three
  renamed: same layout); what does: the definitions' places (moved to
  the end: another layout).
- the skeleton test: the same file with every function body replaced by
  a stub keeps the layout the model predicts (168/168, 86/86); adding
  the real bodies back by eighths, only the eighth with the three `const
  int` locals (`cmd_opening_backcolor`) moves the layout.
- synthetic files of 20 to 84 classes with a base class, inline
  destructors, extern declarations in a header, no in-file use of the
  objects, foreign extern declarations, a const object, function-local
  statics, literal temporaries and a static const array all follow the
  model (`scratch/so/sortprobe5.py` to `sortprobe8.py`).

The second original file, DQIV's BattleExecVictory.cpp (14 objects with
records, five statics, 42 vtables, three local `const int x[4]` tables,
81 slots), reproduces the same way (`scratch/so/dqivbev_bisect.py`): its
skeleton matches at once, and the full file matches with two more
placements measured by brute force: a file-scope `const int` (DQIV's
`velorinmanUnknown`, unreferenced, which its authors note is "needed for
the TU data layout") is created at its declaration like any static, and
a function's local `const int x[4] = {...}` table (a 16-byte .rodata
image) is created at its FUNCTION, parse time, in function order (all
three right after g_BattleExecEncount, where setupSleep, setupConfusion
and setupSpazz stand), not after the vtables like the scalar `const int`
locals. So: parse-time events in file order (objects with their records,
statics, const objects, file-scope consts, literal temporaries, local
statics, local const tables), then the vtables in reverse header order,
then the scalar `const int` locals in declaration order.

So the dead `const int` locals are the ghost the walls need: they are in
the sort, the link drops them (DQIV's TownCommand has no .rodata in the
ROM), and nothing in the ROM shows them. For DQV's 0x0212c630 file an
unconstrained search reaches DQV's 76 slots with our objects alone
(`scratch/so/c630_free.py`), and under the source rules the only
relaxation that reaches it is records away from their objects
(`c630_relax.py`: 76 with free records, 37 strict), which a few 4-byte
objects created after the vtables imitate. Note on the earlier compiler
sweep (`sweep_layout_results.txt`): its TownCommand lines read 0/0
because the order file's `returnPos$NNNN` names did not match the
compile's; the BattleExecVictory and BillboardItem lines are real.

Tools: `scratch/so/objsyms.py OBJ` (an object's data objects by section
offset with sizes and symbol index), `objinit.py OBJ` (its static
initializer's pool: which record goes with which object, which function
holds each temporary), `dqivx_bisect.py` (DQIV's TownCommand with chosen
function bodies kept, the rest stubbed, scored by the model),
`dqivx_model.py` (the model on a compiled variant), `sortlab.py`
(candidate sorts and vtable placements against the matched object).

### The town command file 0x0212C630 (2026-11-04, overlays-4): the wall falls to two dead const ints

`src/ov001/Commands/TownCommand_0212c630.cpp` (24 command classes, 53
free commands, 0x0212C630-0x0212D84C with its .init, .ctor, .data and
.bss) had matched in code since 2026-10-29 and stayed parked on its data
order through three searches (`c630_search.py`, `c630_anneal.py`,
`c630_extras.py`, parked-2's `sweep_layout.py`). With the model validated
on DQIV's files (above) the search became exact instead of a random walk:

- the (record, object) pair order is DQV's registration order (its static
  initializer, `scratch/bbi/sinit2.py`), so it is known;
- the function-local statics (`returnPos` with its guard, `firstFlag`)
  sit where their function is, after the last object definition; the
  const Fix32 `defaultSpeed` at the top;
- the vtables come last, so the header's class order is SOLVED from DQV's
  .data by inverting the sort, never searched;
- the only free parameter left is the number K of dead scalar `const
  int` locals after the vtables (`c630_exact.py`: every placement of the
  three free items times K = 0..8, about 160k layouts).

One configuration gives all 50 .bss and 26 .data slots: K = 2. The two
consts went into cmd_set_camera_limit, whose two literals (0x1e000 and
-0x1000) now read `const int limitWide` and `limitNarrow`; the link
drops them (no .rodata in the ROM, as DQIV's TownCommand). The header's
24 classes took the solved order (map_set_back_color and
map_restore_back_color moved up after map_flash, world_image_map_open
and _close after map_blend_init), which changes nothing else: the other
command files' classes keep their relative order, and the inline stubs'
.text order did not move (132 of 132 functions still pair as the same).
The compile reproduces DQV's layout, and the gate passes.

Landing notes: the dispatcher (main's ScriptCommand.cpp) named the 24
objects and 19 free functions by address; they take the real names,
TownScriptCommand.hpp gains the two missing externs (world_image_map_open
and _close), TownCommand.hpp five prototypes. In ov001's relocs.txt the
init's 24 vtable loads become `to:<vtable> add:0x8` (dsd's symbol sits at
the vptr target), as for 0x02149D74. Pitfall met on the way: pairing
records with objects from the initializer's pool words, the record of an
object whose constructor builds a member (map_blend_color, map_blend_init:
a Fix32Vector3 rate_) comes AFTER its block, the others before it; the
record still counts as created just before the object. The lesson for
the other walls: a dead `const int` local is invisible in the ROM but
shifts every tie; search its count, not its place.

### The inverse of the sort (tools/inverse_order.py, 2026-11-05)

What the sort does is fixed (reverse the creation list, Floyd build-heap,
then swap the root out and sift, strict comparisons), so it can be run
backwards: each sift moved the root's value down one path, and it is
undone by choosing the node where that value landed, lifting the path
back one step and checking with the forward sift; the extraction swaps
are undone by swapping back. `inverse_order.preimages(output, size)`
enumerates every input array whose sort is `output`, depth first over
those choices. Two prunings keep it honest and fast: before each
extraction swap the array on [0, end] must be a max-heap, and during the
build every node past the current start must already head a heap; without
them a locally valid undo can lead to a state the previous forward step
could not have produced, and the search spends its time in dead ends.
Self-tested on random arrays (the input is among its own preimages and
every preimage sorts back); on the town file's real output the first
preimage comes in 0.01 s.

What it says about these files: the preimage set is enormous. The
extraction phase alone, inverted layer by layer with distinct states kept
in a set, has 83 states at 16 heap items, 4742 at 20 and 595,370 at 26 on
the town output (76 items; the records and objects carry their names, the
vtables one label), still growing; the full set of creation sequences
behind one layout is far beyond enumeration. A useful fact for later
work: in the build phase's inverse the input positions become final in
increasing index order, which is the creation sequence read from its end,
so constraints on the last-created items (the vtables, the objects in
reverse registration order) could prune there; the extraction phase,
which comes first in the inverse, has no such handle. So the exact tool
for a wall stays the structured forward enumeration (the pairs in the
registration order DQV's initializer gives, the header order solved from
.data, every placement of the few free items, the count and kind of dead
items), which this Part's town-file section used; the inverse serves to
check reachability and to sample what the free solutions share.

Validation of the forward model on the originals is in the two sections
above (267 and 81 slots). On our own town command file the structured
enumeration returned the landed sequence as its single hit.

### Ties, vtables and template statics: three checks of the model (2026-11-05)

- Equal sizes. Files of two to five 12-byte globals with destructors
  (`scratch/so/sortprobe14.py`) looked wrong under the model until the
  vtables were put back into the creation list: every unit's sort includes
  its .data vtables, so a .bss order read alone is the sort of the whole
  list with the vtables removed. With them in, exactly one of the 32 sort
  variants (input reversed, output not, max-heap, strict comparisons for the
  child choice and the swap, the model's) fits all four probes
  (`sortvariants.py`). With all keys equal the sort is one fixed
  permutation, so a layout of equal-size items gives its creation order
  outright (`eqkeys.py`); a quick read of a layout must still count the
  vtables.
- A class template's static data member (`template <class T> T
  Holder<T>::s_held;` used in a function) is not in the sort. Its
  destructor record, its guard and the object are laid out in front of the
  file's sorted objects, unsorted (12, 4, 12 in `sortprobe11.py`,
  `sortprobe12.py`), whether it is used early or late, and no creation
  order of them inside the sort reproduces the layout (`sortprobe15.py`,
  vtables included). Without `#pragma ipa file` they come last, after the
  file's objects, as record, object, guard. A plain class's static member
  defined out of line is created at its definition like any global (probe
  10, read with eqkeys). The victory file has no template statics, so this
  rule does not touch its wall; it matters for any unit with a
  `Singleton<T>`-style static.

### The battle victory file (ov000 0x021375AC): bounded by the same exact method (2026-11-04, night)

`scratch/BattleExecVictory_wip.cpp` matches in code (73 of 73) and stays
parked on its data order. With the model validated on DQIV's own
BattleExecVictory.cpp (81 slots, above) and self-consistent on our wip's
compile (30 .bss and 34 .data slots, also under three structural variants:
the objects defined at the end, the statics at the top, one object defined
before its class's functions), the search is exact: the 13 (record,
object) pairs in DQV's registration order (its initializer; verolinmanPos
is built between FirstAttack and MonsterEscape, so it is declared there),
the vtables last with the header order solved from DQV's .data, and the
rest searched exhaustively. Nothing found yet. Excluded:

- dead scalar `const int` locals, 0 to 30, with the other three statics
  anywhere (`scratch/bev_exact.py`);
- one or two dead objects of any size 4 to 64 at any place, with 0 to 4
  scalars (`bev_exact2.py`, `bev_exact3b.py`);
- DQIV's dead statics block in any order: its const table, preReal, the
  4-byte const its authors planted (`bev_exact4b.py`);
- one or two dropped base-class vtable copies among the vtables
  (`bev_exact5.py`); DQIV's 14 event-class vtables kept as dead code
  (`bev_exact9.py`);
- the two 4-byte words at the .bss start as one 8-byte object, or the
  first absent (`bev_exact6.py`); records after their objects, for all or
  for the nine managers, records as one block at four times
  (`bev_exact7.py`); runs of 1 to 8 same-size dead objects at five places;
  up to three dead objects at the canonical places (`bev_exact8.py`); the
  unit compiled without `#pragma ipa file` (`bev_noipa.py`).

What does reach DQV's order: every .bss item free with the vtables last
(`bev_free2.py`, 3 wrong at best in a short anneal), and the records free
with the objects in registration order (`bev_relax.py recfree`, 0 wrong),
so the hidden items act on the records' ties, as the town file's two
consts did; they are not that kind here. The .data and .bss boundaries are
tight against matched neighbours (AutoAction, AutoActionParam,
BattleAutoFeed), so no object of ours hides in another file. Also excluded since: every before/after placement of each of the 13 records
(`bev_exact11.py`, 8192 masks with the statics in DQIV's gap in any order),
three dead objects of sizes 4 to 16 anywhere and four 4-byte dead objects
anywhere (`bev_exact10.py`), one to six dead objects of free size and
place by annealing (`bev_ghostanneal.py`: 8, 7, 6, 4, 3, 2 wrong, which
is the freedom growing, not a fit). Twenty-three distinct records-free
solutions (`bev_solutions.py`) share 88 precedence relations, none of
which the structured sequence violates; in them the early objects'
records (Encount's in 22 of 23) sit after their objects and the late
ones' (Demolition's, Escape's, Reorder's) before, which no per-object
before/after assignment reproduces either. Open: hidden items of a kind
not yet modelled (odd sizes, three or more objects at free places), or a
creation rule for this file's records that our compiles do not show.

### The town command file 0x02149D74 (2026-10-29): what decides the data orders

`src/ov001/Commands/TownCommand_02149d74.cpp` (fourteen command classes, sixteen
player and party commands, 0x02149D74-0x0214A884 with its .rodata, .init, .ctor,
.data and .bss) matches byte for byte. Its data orders were pinned down with a
synthetic file (scratch/so/orderexp.py: fourteen classes, the orders varied one at
a time):

- The vtable (.data) order is a fixed permutation of the classes' declaration
  order in the header (equal sizes, a heap sort), and the in-class stubs come out
  in reverse declaration order. The extern declarations, the object definitions,
  the names and other classes declared between do not move it. DQV's header
  declares player_move_to, player_move2_to, player_wait, player_rot, the rise-up,
  player_move_jump, player_move2_jump, player_line_move, player_line_move2,
  set_party_order, the move to first, party_move2_formation, the raft ride and
  the member jump in that order (DQIV's header has player_wait first and
  party_move2_formation fourth).
- The .bss order is a size sort (4-byte objects, then 8, then 12: the
  registration records and player_wait) whose ties fall from the insertion
  sequence: each object where it is defined, the functions' local array images
  (`int order[4] = {-1}` makes a 16-byte rodata image) when their functions are
  compiled, the records at the end. So where the objects are defined among the
  functions matters: DQV defines each command object right after its class's
  member functions (DQIV's layout), not at the end of the file; defined at the
  end, the same objects came out in another order. With no image in the file
  the order changes again (rod0 vs rod2 in orderexp.py). The two images are laid
  out in reverse function order (0x0214EE10 belongs to the later function).
- Names play no part (random names gave the same orders).
- A loop counter declared once at the top of the function (`int i;` reused by
  three loops) keeps the parameter in r4 and the item list in r5
  (unkfunc_dqv_02149e44); declared per loop, the two swapped.
- `int next = 0;` declared before `int order[4]` in the block (unkfunc_dqv_02149fa4)
  puts the carriage count in a stack slot as DQV has it; after the array, it stays
  in r6 and the frame differs.
- `int order[4] = {-1}; for (i < 4) order[i] = -1;` is the source of the
  rodata-image copy (`{-1, 0, 0, 0}`) followed by a fill loop (both
  set_party_order::initialize and the party join).
- An inline virtual called through the singleton pointer (TownPlayerManager's
  unkVirtual_1c/20) leaves an out-of-line copy in the object; it is dropped at
  the link like ScriptCommand's (the checker skips them).
- A static member read through an object expression
  (`TownPlayerManager::getSingleton()->party_.s_moveType == 3`) keeps the
  getSingleton call before the static's load (the member jump's isEnd).
- The ov001 command file 0x0212C630 (parked on its data order) may yield to the
  same rule: its objects defined after their classes' functions, with the
  functions' rodata images (and any other data a function creates) in the
  insertion sequence.

### The town command file 0x02148F9C (2026-10-29): what it taught

`src/ov001/Commands/TownCommand_02148f9c.cpp` (ten command classes, thirty map
commands, 0x02148F9C-0x02149D74 with its .init, .ctor, .data and .bss) was
written fresh from DQV's code with DQIV's TownCommand.cpp beside it
(tools/fmatch.py over DQIV's compiled object paired the functions). Every
function, the static initializer and the data orders match. Lessons:

- A vtable is `[0, 0][initialize, execute, terminate, isEnd]` and the vptr
  points at +8: dsd puts its symbol at the vptr target, so the two zero words
  before a file's first vtable look like an unclaimed 8-byte object of the
  file before. The file's `.data` starts 8 bytes before dsd's first vtable
  symbol, the `_ZTV` symbols go 8 lower, a boundary symbol marks the next
  file's header words, and the initializer's vptr relocations in relocs.txt
  read `to:<vtable> add:0x8`.
- The class declaration order of the header already gives the vtable order
  when the objects are defined in DQV's order; the ten vtables' heapsort
  permutation came out right at the first compile (check the order by the
  object's section index, llvm-readelf -s, not by the symbol listing, which
  is sorted by name).
- `ScriptCommand`'s inline virtuals (execute, terminate, the destructor) and
  its vtable are emitted in the object and dropped at the link: the file's
  own stubs are the classes that declare `virtual void execute() {}` and
  `terminate() {}` in the class body (one 2-byte function each, emitted in
  reverse class order), the destructors in object order.
- A `dss::Fix32` parameter passed by value: the caller copies it into a
  temporary (`Fix32C1ERKS0_`) and passes the address, the callee reads it
  through the pointer with no copy of its own, so the callee's bytes do not
  tell `dss::Fix32` from `dss::Fix32&`: the caller's copy does
  (DqvTownUnk020f3db8's unkfunc_dqv_0214eab8/ec04 take it by value).
- A value read from the script's words and passed to a call after another
  call: mwcc reloads it into the argument register instead of keeping it in
  a saved one, unless the locals are declared first and assigned later
  (`int ctrl; int uid; int face;` then the assignments), or the value goes
  through a pointer local (`FldCollision* coll = &...->coll_`).
- A value computed before a call to the object it is passed to
  (`alpha` then `getSingleton()->mask_.set(alpha)`) is sunk below the call
  unless the call goes through an inline wrapper (`setMaskAlpha(expr)`).
- A bool-returning callee folds `if (f()) return true; return false;` into
  a bare return; DQV's `cmp r0, #0; beq` after FldStage::IsCommonAnimationEnd
  means it returns int, and so must TownStageManager's inline wrapper
  (TownDoorAction, TownFurnitureObject and TownStageManager grew by 20, 20
  and 8 bytes with an int callee behind a bool wrapper).
- A `bool` parameter normalises an int argument (cmp/beq/movs); a raw word
  passed means int (TownCamera::setCameraLock). A `short` parameter makes
  the caller sign-extend; a raw word passed means int (the rails' prev).
- Memory objects read before the singleton call (`int enable = param[0]`)
  keep the load early; written as the call's argument the load moves after
  the call.
- DQIV's file-static `defaultSpeed(0x66)` is a global of its own file in DQV
  (`src/ov001/Commands/TownCommandSpeed.cpp`, 0x0215183C, initializer
  0x0214FAA0), shared by the command files that scale rates.
- DqvActionCheck (main 0x02039B8C-0x0203B854, 2026-10-29; src/main/status/
  DqvActionCheck.cpp, not in DQIV): an action's checks on its current
  target, each a free function of the UseActionParam. Codegen levers found:
  - the order of the action/actor/target locals decides the prologue's
    scheduling: the functions that test the actor first want `action, actor,
    target` (actor kept in a register), the others `action, target`; a
    function that reloads `param->actorCharacterStatus_` each time wants no
    actor local at all. Search the 6 orders with scratch-style variants.
  - a constant 0x1CC (the status change's offset) kept in a register and
    added to the character each time is a `StatusChange*` local
    (`&target->haveStatusInfo_.statusChange_`); the same for 0x1AC and a
    `HaveEquipment*` local.
  - an early return whose condition jumps to a `b end` trampoline of its
    own (not shared with the next test) is the next test written as a
    positive `if (...) { body }` instead of `if (!...) return;`.
  - `ratio * x / 10` and `x * ratio / 10` give different `muls` operands.
  - UseActionParam's unk_dqv_bc/c0/c4 are DQIV's BaseActionStatus effect
    values (effect, player's, monster's): DQV's stores to all three are
    the inline UseActionParam::setEffectValue(effect, player, monster).

- base_action and DqvActionEffect (main 0x0203CEC8-0x0203E380, 2026-10-29;
  src/main/status/base_action.cpp and DqvActionEffect.cpp): DQV's BaseAction
  is gone; its rules are free functions of the UseActionParam (DQIV's
  execBefore, execAfterOne, execAfter, setEffectValueException and the
  equipment checks), all 31 C.
  - where one file ends: a global the file defines is reached from the
    .bss section base, one it only declares (or defines after its first
    use) through a pool word of its own. data_020df424 sits right after
    base_action's .bss but every function from 0x0203DA08 reaches it, and
    BaseAction::timeReverseFlag_, through their own pool words: the file
    boundary is 0x0203DA08 and data_020df424 belongs to the second file.
  - the bss order of base_action came from tools/object_order.py's layout
    (the definition order in the source decides it under `#pragma ipa file`).
  - loops over `param->message_[i]`: a walking `UseActionMessage*` on
    param + 0xC8 with small offsets is a `&param->message_[i]` local in
    the loop (indexing param directly walks param itself with offsets
    over 0x7C, an `adds` per store); a loop invariant `message =
    param->message_` inside the loop gives the two preheaders (two
    `cmp count, #0; ble`) of 0x0203E204. Each loop's counter in its own
    scope (`for (int j = 0; ...)`) gave DQV's registers; one `int i`
    shared by the loops did not.

- ShopList, DqvStageFlags, DqvMenuBg, MemberStore (main 0x020314E8-0x02032FEC,
  2026-10-29): four files, all C.
  - port_tu.py rewrites other files' references to a file's global as
    "the file's first .bss object + offset" when that is how the file's own
    code reaches it. When the first object is a local (a static's
    __register_global_object node, `@1464`), those relocations resolve to the
    bare offset (0xC) and the gate fails: write them back as
    `to:<global> add:<offset>` (DqvMenuBg: 77 of them; DqvStageFlags: 234).
  - Other files' "globals" can be members of one object: DQV reaches a
    member of a large global through a pool word of global + a multiple of
    0x80 (or the member's address), and dsd names those addresses
    (data_020d45f8, data_020d4678, data_020d46f8 are data_020d4478 + 0x180,
    + 0x200, + 0x280). config/eur/aliases.txt gives the link those names
    (`NAME BASE OFFSET`; tools/configure.py writes `NAME = BASE + OFFSET;`
    at the end of the linker script's SECTIONS: at its start the base has
    no address yet and the names come out as the bare offsets).
  - A link that keeps one function less moves everything after it: when
    the gate fails with hundreds of KB of differences, compare each
    object's .text start in build/eur/arm9.o.xMAP with delinks.txt. Here
    0x02015B88 (named DqvUnk020a1618's D2) lost its only caller; it is an
    empty DqvUnk020a1618::initialize, and D2 went to dropped.txt. A
    qualified explicit destructor call (`p->T::~T()`) still calls D1.
  - An empty constructor and destructor look alike to tools/textmap.py:
    list the unused twins (ShopList's C2 and D2) in dropped.txt.
  - A switch whose jump table has entries for cases with no code of their
    own: write those cases out (`case 0: case 1: case 2: case 3: break;`,
    DqvMenuBg's `case 4: break;`), or mwcc compares instead of a table.
  - A pair read into locals before the test (`battle = ...; usually =
    ...; if (battle || usually) add(battle, usually, 1);`), written out
    eight times (MemberStore::setup), not a loop.
  - Stack slots follow the locals' declaration order: the first declared
    gets the highest slot (DqvStageFlags::unkfunc_dqv_02032078 declares
    mapNo before index).

### An inline ARM constructor's copy before the constructor that takes its address (2026-10-29)

A Thumb constructor with an array member of a class whose constructor is inline
and ARM (DSSAScreenObject anim_[12], dssa_[3]) passes the inline constructor's
address to __cxa_vec_ctor, so the compiler emits an out-of-line copy. In the
object it comes after the constructor's C2 body and before its C1 body (with
`#pragma ipa file`; without it, after both), and the link drops the unreferenced
C2 (members are built with C1) and the copy of the class's destructor (main's
weak copy wins), so the kept order is copy, constructor, destructor, as in DQV's
EndingPetalPart and sugoroku die. Not a wall; check such orders at the link.

- DqvMuseum (main 0x020422E0-0x02042B88, 2026-10-29): 24 of 26 C, two parked.
  - The museum is one 0x2030-byte object; other files' data_020f2490 (its
    towns) and data_020f2dd8 (its points, from 0x1F00) are aliases. port_tu
    again wrote other files' references relative to the static-init node
    (82 relocations put back to data_020f0ed8 + offset).
  - A chain of compares that ends in a `b` to the default is a switch
    (`beq` to each case first); an if/else chain branches past each case.
  - Walking pointers: `town = town_` before the loop and `town++` as the
    body's last statement gave DQV's increment order (`i++, town++` in the
    for gave the other); `count = MeisanhinData::s_table.count_` in a local
    when DQV loads the count once.
  - `signed char* count = &counts[item];` when DQV keeps the element's
    address for the test and the increment.
- DqvUnk020c3d30, DqvSoundCommand (main 0x0203092C-0x02030B24,
  0x02035A38-0x02035B50, 2026-10-29): all C.
  - A ScriptCommand subclass's file without `#pragma ipa file` puts the base
    class's (unused) vtable copy into the file's one .data section, which
    then overruns the next file's: with ipa file each vtable has a section
    of its own and the link drops the unused one (as DqvMessageCommand's).
  - The vtable's range runs to the next symbol: the next file's first .data
    object needed a boundary symbol (data_02096ba0) in symbols.txt.
  - port_tu again wrote other files' references relative to this file's
    objects (past the vtable into ItemList's data, and to the static
    init's node): put back to the real targets.
- EncountTile (main 0x02035080-0x02035A38, 2026-10-29): encount::Encount::Tile
  and Encount::Special, all 24 functions C.
  - A local array given `= {0}` and then cleared by a loop as well
    (`unsigned char weights[11] = {0}; for (...) weights[i] = 0;`): DQV does
    both (the byte stores or the stm block, then the loop).
  - The zero the clearing loop stores came from the next counter's register:
    `int n = 0;` declared after the loop.
  - `list[n] = i; n++;` where DQV's walking pointer starts after the loop's
    guard (strength reduction); a pointer written in the source starts
    before it.
  - An `i < max` test that jumps to the loop's increment is `if (i < max)
    { ... }` around the body, not `if (i >= max) break;`.
  - `for (;;) { if (!f()) break; ... }` when DQV's loop tests at the top
    and branches back (`while (f())` is rotated).

### DqvSugorokuParts (ov001 0x0214d290-0x0214da98, 2026-10-29)

- The sugoroku board's panels, die and arrows: 19 functions and the .data in C
  (src/ov001/town/DqvSugorokuParts.cpp; dropped.txt: the die's C2, PolygonObject's D1).
- Its inline DSSAScreenObject constructor copy (0x0214d5a8, only loaded by the die's
  array constructor) has the same name as ov004's (EndingPetalPart, 0x02128060): the one
  link kept one and ov004 lost its own. config/eur/localize.txt now renames this
  object's copy (tools/cc_localize.py), as for ov005's FieldParty; symbols.txt keeps
  the plain name. A file compiled alone that matches but breaks another overlay at
  the link: check its weak inline copies against the other modules first.

### ov028's command vtables (2026-10-31)

- The three SugorokuCommand_*.cpp files claim their .data (0x0218b554-0x0218c154, 128
  vtables) and localize.txt's stand-ins are gone. Our vtable order was already DQV's;
  what differed were the 2-byte inline copies (`execute() {}`, some `initialize() {}`) at
  each file's end, all `bx lr`, so only the vtables' pointers to them showed it.
- Probe (scratch/ov028vt/inline_order_probe.py, classes A-D with an inline execute and an out-of-line
  key function): without the pragma both the vtables and the inline copies come out in
  declaration order (where the functions are defined does not matter); with `#pragma ipa
  file` the inline copies come out in the reverse of the declarations (members too) and
  the vtables in declaration order with the first class's moved to the end.
- DQV's 02186fb8 and 02188d8c files fit only the second: they are `#pragma ipa file`
  files, their headers declaring the class with the last vtable first and the others by
  ascending vtable address. The third file has one class with copies, so either way.
- The copies' names in ov028's symbols.txt were renamed from DQV's vtables (87: they
  had followed our old order).

### Menu instance files (ov019 town, ov018 battle, 2026-10-30)

- A static initializer that only builds menu objects (MenuBase's C2, then each vptr and
  CursorMoveGridLoop vptr) is a DQIV-style instances file: ov019's 0x0217E3A8 is
  TownMenuInstances.cpp (26 menus), ov018's 0x02176714 is btl/BattleMenu.cpp (21).
  scratch/bbi/sinit2.py lists an initializer's objects and vtables, names resolved
  through each pool word's relocation (other overlays included).
- The objects' .bss order (ipa file, size sort) came out as DQV's at once; where it did
  not, a class size was wrong: DQV's BattleMenu_ATTACK is 0x88 (two unread words) and
  BattleMenu_ROOT 0xF8 (no isSimpleMenu_).
- port_tu on a data-only file writes an empty .text range at the .init address, which
  makes dsd report a link order cycle: delete that line. It also rewrites every
  relocation into the new .bss as "previous object + its size" when it points at an
  object's start; scratch/bbi/fixrel.py (from the relocs in git) points each at the
  object that contains it, for one overlay only (overlays share addresses).
- Each instances file emits the weak CursorMoveBase vtable. ov019's is DQV's real copy
  (0x0217F5A0, its .data range); ov018's DQV has none, so localize.txt renames it or the
  one link keeps ov018's and ov019's .data shifts. TownMenu_OPERATION_SETTING's own
  vtable (0x0218014C) had been left out of its .data range (unused until now).
- ov019's 0x0217E698 is MaterielMenuInstances.cpp (75 menus). Three class sizes came from
  the initializer (each a MenuItem then a cursor no function reads): DqvJisanRenameMenu
  0x90, DqvEnvoyEditMenu 0x120; MaterielMenuPokerSelectcard is DQV's 0x104 with the
  casino game's kind at 0x100. 0x0218410C is a DqvTagModeMenu (its vtable shares
  0x02186E40 with ov023's inn menu: the relocation was ambiguous, now pinned), and
  0x02184088 the slime race counter menu (the header had it as the result menu).
  The window manager's and CommonCommand's stand-in structs at addresses inside these
  objects are member accesses now (the compiler picks the same object + 0x80/+0xA0
  pool words). The sugoroku menus' and three poker menus' vtables joined their files'
  .data ranges (the initializer is their first user).

## Part 3: Code residues: registers, scheduling, inline copies

### Register residue: temporaries are coloured in creation order (2026-10-29)

Two parks closed and one moved by the same lever: when two temporaries of
a statement get the "wrong" registers (r1/r2, r2/r3, r4/r5 swapped), the
compiler created them in the other order, and an inline accessor from the
header changes that order without changing the code.

- Profile func_0204088c: `data_020f2490.entry_[i].unk_04 = save[i]` creates
  the save's offset before the entry pointer (r1 offset, r2 entry); DQV has
  the entry in r1. `DqvUnk020f2490::Entry* entry = data_020f2490.getEntry(i);
  entry->unk_04 = save[i];` (the header's accessor into a pointer local)
  creates the entry pointer first and matches. The same accessor written
  without the local (`getEntry(i)->unk_04 = ...`), a pointer outside the
  loop, a walking pointer or a temporary for the value do not.
- HaveAction::setup: `*this = g_MemberStore[index].haveAction_` folds the
  three trailing shorts' addresses into pool constants; a record pointer
  (`MemberStore* rec = &g_MemberStore[index]`) gives DQV's shape with the
  record/source registers swapped (r2/r3); `HaveAction* src =
  storedActions(index)` with `static inline storedActions` returning
  `&g_MemberStore[index].haveAction_` gets within 9 halfwords (only the
  record and source temporaries swapped). Still a wall (docs/TODO.md).
- MD5's transform: the step `kk = *k++; xx = *p++; a = ROTL(a + F(b, c, d)
  + xx + kk, s) + b;` gives DQV's stack slots and order; `a += F + x + k`
  spills differently and adds `a` last, `a = a + F + ...` keeps the context
  in r0; only the single expression with the rotate matches (and the
  temporaries' declaration order sets their slots).
- A scheduling tie (two independent prologue moves, a load placed before or
  after two others) is not reached by any of this: the rail function
  0212bbf0 (2 halfwords) and FieldData::drawBlock (12) stay parked.
- The score is bdiff.py's "N halfwords differ" header, never its listing
  (capped at 40 lines) and never side.py's aligned diff.
- BaseActionMessage (main 0x0203B854-0x0203CDF8, 2026-10-29; src/main/status/
  BaseActionMessage.cpp): DQIV's file rewritten for DQV's LevelData tables
  (ActionData, SplitMessageData); every function is static and takes the
  action index; the split message getters grew from 36 to 49 (party and
  target counts, more statuses, the Inpas's coffers and pots, a random pick).
  Its .bss is messageData_ (0x020DE718, 16 bytes; UseAction sets its
  useActionParam_). The record reader at 0x0203B820 and data_020de710 belong
  to the file before: mwcc addresses a file's globals in one .bss from one
  base, and DQV loads 0x020DE710 and 0x020DE718 through pool words of their
  own, so they are two files' objects (a file boundary in .bss shows that
  way). Also: a call DQV makes with r0 left over from the previous call
  (func_0202128c after a void function) takes no arguments; DQIV's
  getExecMessage tests `index == 2` twice and DQV kept it.

### An unread counter kept on the stack is a reused variable (2026-10-29)

DQV's cmd_dqv_0202bfc4, cmd_dqv_0202db80 (main/Commands) and
BasePartyStatus::unkfunc_dqv_02034818 each keep a count on the stack that is set
to 0, incremented in a loop and never read after it; every spelling of a fresh
local was dropped by mwcc (an array or `volatile` kept a slot but moved the
frame). The count is a variable the function reads elsewhere: mwcc eliminates a
local only when nothing reads it, and keeps every store of one that is read
somewhere, even stores a later reset makes dead. So:

- cmd_dqv_0202bfc4: the humans/monsters counts of the first sort are reset to 0
  and count the living and the dead in the second (where they are read as the
  copy loops' bounds); in the first loop they live on the stack (r4-r7 hold the
  index, the list pointers and n), in the second in r6/r7. Index form
  (`monsters[monsterCount] = i; monsterCount++`), not pointer walks.
- cmd_dqv_0202db80: the wagon list's count (unsigned) is reset and counts the
  members matched by the switch, then compared with the parameter; the result
  goes through a local initialised to 0 (`mov r0, #0` before the switch, the
  `return 1` arms share the epilogue). In the search loop `int found; int j;`
  are declared before the player index local and `found = 0` assigned after it
  (the address of the index is computed before the zero).
- unkfunc_dqv_02034818: the first loop's index `i` is reset to 0 and counts the
  members found; the compared player index goes into a local before the test
  (`int player = ...; if (player == data_02096a2c[m])`), which puts it in r1 and
  the table value in r0.

The tell: a stack word set to 0 and incremented with load/add/store, with the
loop's other variables in registers, and a variable of the same role zeroed
again later in registers.

- DqvOpeningPart, DqvUnk020f3348, DqvSaveInfo, DqvMessageQueueMenu,
  DqvPartPresets (main 0x0204390C-0x02044BA0, 2026-10-29): all C.
  - A game part's overlay numbers come from the pool (`loadOverlay((int)
    &OVERLAY_4_ID)`, the link's absolute symbols), not `loadOverlay(4)`.
  - A singleton's static guard reached through a pool word with offset 0 is
    the start of its file's .bss: the singleton (DqvSaveInfo,
    unkfunc_dqv_02043afc) is a file of its own; in the same file as the
    data before it, mwcc reaches the guard as base + 0x80 + 0x64.
  - A static init that tail-calls a function on its object (`ldr r3, =f;
    ldr r0, =obj; bx r3`) is an inline constructor that calls a
    non-inline member (DqvUnk020f3348() { unkfunc_dqv_02043a30(); }): a
    real constructor returns this and cannot end in a tail call.
  - Swapping a value with a record's field: DQV's order was `tmp = a; a =
    rec.x; rec.x = tmp;` with one `tmp` for both fields (the other order,
    or a temp per field, keeps the registers but not the moves).
  - A source file left in src/ before its delinks entry is in the build
    links twice over: commit the file and its delinks entry together
    (2f40c1e, DqvMessageQueueMenu without its entry, does not pass the
    gate on its own; 8ca5d11 after it does).
- DqvActionEffectExec, DqvSlimeRacePart, DqvTownRails, DqvSpecialty (main
  0x02041D14-0x020422E0, 0x02043B38-0x02044330, 2026-10-29): all C.
  - A call that sets no r0 is a call without arguments: BaseActionStatus's
    0x020208DC and 0x020208E0 (return 1, return 0) had a target parameter
    nobody passes; they take none now (their bytes are the same).
  - A member another file reaches through a pool word of its own address
    (DqvActionMessageData's unk_04 at 0x020DE714 here, base + 4 in
    BaseActionMessage.cpp) gets a link name in aliases.txt, declared
    `extern int data_020de714;` where it is used that way.
  - A local array copied from .rodata (`int kinds[2] = {2, 4};`) is copied
    where it is declared: declare it where DQV's copy happens.
  - DQV's add-effect messages: when the target's message already has an add
    message the new one goes in its second slot, else to message_[0]
    (`setAddMessage(param->message_, ...)`), with `&message_[index]` in a
    local for the test.

### An argument read before the singleton call is an inline member's parameter (2026-10-29)

cmd_dqv_0202f9d0 / cmd_dqv_0202fa30 (DqvPartyLinkCommand): DQV loads param[0]
into a saved register before `bl getSingleton`, then addresses the party
character and calls setShadowFlag; the count's pool offset is reloaded each
time round. Written out (`getSingleton()->partyDraw_.partyCharacter_[i]
.setShadowFlag(param[0])`) mwcc evaluates the object expression (the call)
first and loads param[0] straight into r1; a local `flag = param[0]` before
the statement is propagated past the call, and an inline helper that holds
the getSingleton call in its body is the same. What gives DQV's order is an
inline member of the draw object taking the index and the flag
(`partyDraw_.setShadowFlag(i, param[0])`, body `partyCharacter_[i]
.setShadowFlag(flag)`): the inline's arguments are evaluated before its body,
the flag before the index, so the load precedes the object's call and lives
in a saved register, which also costs the register that kept the offset
(scratch/so/argorder_probe.py, plc_try.py). The same shape explains the
"argument evaluated before getSingleton() is an inline setter" rule from the
menus lane. The town command's loop needs its own counter (`int i`), with the
index from param[1] kept for the single-member branch.

### A register "swap" that is a wrong argument slot (2026-10-29)

DqvActionCheck's unkfunc_dqv_0203a5b4 looked like a register residue (the
target index in r2 and the target in r1, ours the other way round). The call
at its end told the story: DQV sets r1 = 0 and loads the message id into r2,
ours the reverse, because the C passed `setExecMessage(message, 0xAAE66, 0, 0,
0)` where DQV passes `(message, 0, 0xAAE66, 0, 0)` (the id is mes1). With the
argument in its slot the registers above fall into place. Before calling a
residue "scheduling", read the constants' positions in the call sequence.

### Register parks reopened (ov003 SlimeRace, ov000, 2026-10-30)

- Four parks matched by changing where values are created:
  - SlimeRace 0x0212a6f8: `int same = 0;` after the stamina clamp (declared first, the
    clamp's 0 reused its register).
  - SlimeRace 0x0212ac60: the ranks array through a pointer local (`int* ranks = s_ranks;`)
    and the shifts storing the distance first.
  - SlimeRace 0x02128f4c: `flags` an int (not signed char), declared after `i` and
    `count`: the order of declaration picks the callee-saved registers, and the type
    changes which value the allocator places first.
  - BattleActorEffect::setMegazaruEffect: the first test reads the target through the
    inline UseActionParam::getCurrentTarget(); every later read indexed. All reads
    through the accessor, or none, give the swapped base/index registers.
- Tools: scratch/sr/vt.py (variants of one function, byte-scored), declsearch.py (all
  orders of a function's leading declarations, or random ones above six), score2.py
  (named methods by their symbols.txt address), unpark.py (keeps the C, drops the asm).

### A shared zero register from `&&` (2026-10-30)

NormalControl::checkCamera (0x02019354) inlines TownCamera::areLimitsUnset
(`int unset = 0; if (limitL == Fix32(-1L) && limitR == Fix32(-1L)) unset = 1;
return unset;`). Written with `&&`, mwcc materialises one zero register (r6) for
the two `-1L` arguments (`sub r1, r6, #1`) and copies it into the flag (`mov r5,
r6`): 111 halfwords off, an extra saved register. Written as two nested ifs the
flag's own register, still 0, supplies the -1s (`mov r5, #0; sub r1, r5, #1`),
which is DQV's code to the byte. So when DQV forms a constant from a variable's
register that happens to hold 0, look for an `&&` or `||` in the source that mwcc
would lower with a shared constant, and split it.

GameFlag's three flags (2026-10-30): defining `status::GameFlag data_020d432c;
data_020d42ac; data_020d43ac;` in construction order and claiming the file's
.init, .ctor and .bss passed the gate at once: tools/object_order.py's plain rule
(a record before each object, one size sort) already gives DQV's order for
three objects with three records (rA A rB B rC C -> rA rC rB B A C). A lane's
"swapped records" came from pairing the records with the wrong objects.

DqvParticle (2026-10-30): a data-order wall of a new kind. The layout alone is
reachable (seven definition orders give DQV's .bss and .data and all 29
functions then match, scratch/DqvParticle_layout.cpp), the construction order
alone is known (the static initializer, which runs in definition order both for
DQV and for us), and no definition order satisfies both (best 4 objects off,
even with statics allowed between functions). Checked and excluded: ghosts
(the sections tile DQV's byte for byte, the rodata neighbours touch), class
statics (created at their definition like file statics), a different record or
guard rule (the model reproduces our compile). Also learnt there: an inline
constructor that is only declared in the class and defined in another header
(Vector2<T>::Vector2() in DssVectorDefault.hpp) is called out of line unless
that header is included; DQV's BillboardTexCoord constructor has it inlined.

### An array element reached by its own literal is a pointer local (2026-10-30)

DqvTownUnk0212bf64::unkfunc_dqv_0212bd20 (ov001 0x0212bd20) sets and ors the
four words of data_020d4678.unk_00. DQV loads each word's address from its own
pool entry (data_020d467c, data_020d4680, data_020d4684), never base + offset,
and reloads it at every `|=`. Written as `data_020d4678.unk_00[1] |= bit` mwcc
uses the struct's address plus an offset (207 halfwords off); a probe shows the
folded address only appears for a pointer to the element (`int* p =
&s.a[1]` gives the relocation `s+0x4`), so the source holds pointers to the
four words (`int* switchBits = &data_020d4678.unk_00[1];` ...): 7 halfwords,
then 0 with the goal loop's `int i;` declared before `int goals` (the two
stack slots). The tell: a literal pool with several addresses a few bytes
apart inside one object, each reloaded before use.

### A literal pool placed later than ours: look at the loop before it (2026-10-30)

DqvTownUnk0212bf64::unkfunc_dqv_0212b204 (ov001 0x0212b204) matched up to its
first literal pool, which DQV places 0x4C bytes later than ours (every
pc-relative load before it then differs). The pool follows the code: DQV's
last loop keeps 0x3DE in r7 and reaches the record through r4 with the pool
right after the loop's entry branch, ours reloaded the constant each time and
emitted a small pool mid-function. Writing the loop body through a record
pointer (`DqvTownAction19Record* record = &records_[i]; if (record->uid_ ==
0x3de) ...`) gives DQV's loop and, with it, DQV's pool placement: 107 -> 0.
So a shifted pool is a symptom; find the loop or block whose register use
differs and fix that.

### MPExchangePart, DebugConsole, DqvPartyActionBase (2026-10-29)

- MPExchangePart (main 0x02042E64-0x02043430), DebugConsole (0x02043430-
  0x0204358C), DqvPartyActionBase (0x02035C24-0x02036410): all C.
  - A local copy whose address DQV keeps in a callee-saved register (`add r5,
    sp, #0` once, then `adds r0, r5, #0; adds r0, #off` for each field) is a
    temporary bound to a const reference: `const T& ref = T(src); T* p =
    (T*)&ref;`. A plain `T copy = src;` (with or without a pointer to it, a
    reference, a helper) folds every field address into `add r0, sp, #off`.
  - An inline function's out-of-line copy is emitted right after the first
    function that needs it (setMemberPosition after unkfunc_dqv_02035d18). The
    link keeps one copy of each weak function, the first in link order, so
    DQV's vtables in several overlays can all point at one main file's copy.
    Do not make such a virtual non-inline to place it: mwcc then treats it as
    the class's key function and the overlays stop emitting the vtable (and
    the inline copies tools/cc_localize.py renames).
  - The copy's mode is the mode where the header was read: `#pragma thumb on`
    before the includes (THUMB is a state pragma) makes the header's inline
    copies Thumb, as DQV's are.
  - port_tu stops on a file whose object carries inline copies that the link
    drops ("the code differs" at the first one): compare the functions with
    tools/fdiff.py, then add the delinks entry by hand.
  - Statics order: tools/object_order.py's random search found nothing with
    the static initializer's objects grouped; an exhaustive search (the
    initialized objects in their initializer's order, the plain scalars in
    every position, sizes as a multiset) found orders at once. The order
    changes with the objects the file emits (the vtable is one of them).
  - An object emitted by a complete file but unused (MPExchangeState.o's
    MPExchange vtable, dropped by the link) can be DQV's real one, left in a
    gap under a dsd name: when another file needs it by its real name, start
    the owner's .data range at it.
  - The gap asm's names for fields of a static array (data_020d7974, 78:
    s_member[0].dirIdx_, unk_24) go to config/eur/aliases.txt; without them
    the pool words link as 0 with no error.

### ov005 movement files (2026-10-29, overlays-4)

- One gap, two files: in 0x0212ae84-0x0212d070 some functions load a static
  through a base that is not the object (`ldr r0, =data_02136da4; ldr r2,
  [r0, #0x14]` for positionN_.vy) and others through the object's own symbol
  (`=data_02136db4; [r0, #4]`). mwcc addresses a file's own statics from its
  section's start and other files' by symbol, so the first kind marks the
  defining file and the base is that file's .bss/.rodata start; here the
  boundary was 0x0212be64 (the base's helpers, then three actions that use
  its statics as externs). The same split showed in .rodata (a template at
  section start reached with offset 0) and in the guard word of a local
  static (`[r0]` against our `[r0, #4]`). Check this before searching a data
  order: our one-file build put everything in one sorted block.
- A value DQV loads before a singleton call and passes after it
  (`ldr r6, =position_; ldr r6, [r6]; bl manager; ... ship_[i].setPosition(r6)`,
  or the index read before the call) is an inline member function of the
  manager with parameters: mwcc binds the arguments, right to left, before it
  evaluates the object (`manager()->setShipPos(index, position_)`, DQIV's
  setShipPos with DQV's second ship). The same call written out
  (`manager()->ship_[index].setPosition(position_)`) loads them after; a free
  inline helper too, unless its body keeps the manager in a local.
- A short recomputed at every call (`lsls r0, r4, #16; asrs r0, r0, #16` before
  each `getDir8RotIdx`) is the callee's `short` parameter: FieldActionCalculate's
  getDir8RotIdx is `(short idx, int rot)` (its body's `(short)(idx + next)` was
  `idx += next`). With an int parameter and a cast mwcc computes it once.
- `#pragma ipa file` and statics defined between functions: the base file's
  .data/.bss order (a 4-byte float literal of the first function among the
  sorted Fix32 constants, the 12-byte statics in an order the sinit's
  definition order does not give) came out of the size-sort model only with
  the 9-int block, FieldCollInfo and the two vectors defined after the
  function holding the first local array template and before the second's.
  The model reproduces our build; without the pragma our build fitted no
  creation order.
- `asm` parks from llvm-objdump (scratch/ovl/to_asm.py): llvm shows a jump
  table's halfwords (lsls rd, rm, #0) as `movs rd, rm`, which mwcc's asm
  assembles as `adds rd, rm, #0`: write `lsl rd, rm, #0x0`; `[rX]` must be
  `[rX, #0x0]` (mwcc read `[r0]` as `[r0, #0x40]`); `adds rX, #imm` stays two
  operands.
- Inline copies per overlay (2026-10-29, FieldParty.cpp): DQV's link kept
  one copy of a header's inline function (and of an inline-only base's
  vtable) per overlay: ov005's FieldParty has its own cmn::DqvPartyActionBase
  vtable and getters, ov001's TownPlayerManager another set. Our one link
  keeps the first multidef copy (ov001's) and drops ov005's, so everything
  after them moves. config/eur/localize.txt lists objects whose copies the
  link must keep; tools/cc_localize.py (the `mwcc_local` rule in
  configure.py) compiles them and appends `$<suffix>` to those symbols'
  names in the object (nothing outside it refers to them by name). Rerun
  configure.py after editing the list.
- A derived class's override that only calls the base's inline version
  (`return DqvPartyActionBase::getMemberPosition(index);`) is how the
  base's copies come out right after each override (FieldParty's four
  member accessors: D get, B get, D set, [B set], ...); overrides written
  inline in the class come out after the first function that calls them.
- The whole FieldParty file is Thumb (`#pragma thumb on` before the
  includes), like TownPlayerManager: the base's inline copies take the
  mode in force where they are defined.

### SlimeTouch's parks, second look (2026-10-30)

- A park's "register residue" can be a missing argument: the parked caller called an asm
  function declared `()` while DQV left the argument in r0 (0x02128658 calls 0x021284c0
  with mode 0; the note blamed the 0's register). Read what the callee does with r0-r3.
- A C function written `void` whose callers read r0 returns a value: a tail call's result
  (0x02129398) or a value left in r0 (0x02129200's alpha, its caller's next argument).
- A two-value test DQV keeps as `cmp #3; cmpne #4` (ours folds `x == 3 || x == 4` into a range
  check): a switch with the two case labels.
- A switch's case blocks follow the source's case order: DQV's layout (4, 3, 1) is the order
  the source lists them.
- Registers that follow statement order inside a block (0x0212c994, 0x0212c090): an
  exhaustive search over the block's statement orders found them in minutes.
- `stage = game->stage = stage / 1000;` keeps the quotient in the variable's register (the
  other two spellings copy it first); a checked pointer kept in a local for its first store
  only (0x0212b820); two locals loaded in their declaration order (0x02129e68).
- Asm-only functions with a clear job matched on the first or second C try (0x0212b8cc,
  0x0212b590, 0x02128108): the parked ones needed the lessons above.
- The case blocks' order again: 0x0212ae08's switch lays out case 17/18 first, so the source
  lists them first; 0x0212d83c's setup case comes before the cases that only return TRUE.
- A callee whose C takes fewer arguments than DQV passes: 0x0212d83c passes TRUE (r1) to
  its queued NNS_G3dTexLoad/PlttLoad copies, so those take the (unused) second parameter.
- A pointer read once into r0 and read again from the stack after the next call is an
  address-taken local used through an inline helper's parameter (0x0212b9d0's character
  data); a plain local copy goes to a callee-saved register, the variable itself is reread
  after every store.
- `~mask & 0xff` against `mask ^ 0xff` (0x0212a238): the eor form made ours hoist the
  loop's constants out of the loop, which DQV does not.
- Searches over declaration orders closed 0x0212b9d0, 0x0212d83c and 0x0212bfd0 (a local
  for h / 2 used in both calls): sizes declared between two status flags, the file pointer
  declared first.

- A product stored back in its own variable (`cell *= 24`) compiles to `mul rA, rB, rC; mov rB, rA`:
  ARMv5 wants a multiply's destination apart from its first operand, so the result is moved back.
  A new local (`int u = cell * 24`) gives the product its own register and loses the move
  (SlimeTouch 0x0212c198). The same function wanted the `if (cell == 3)` test right after the
  cell: a load written before the test is scheduled above it, one written after stays below.

### An inline accessor swaps a compare's operands (2026-11-04)

DqvGameStart::checkTownMapLink (0x020138e8) compares each map link record's
`nowMapNo` with the global map number inside its loop. Read as the member
(`data_0209d6cc.mapNo_ == mapLinkData_[i].nowMapNo`, either way round, through
a local, a reference or a pointer: 36 spellings) mwcc hoists the load and emits
`cmp r6, r0` (the hoisted global first); DQV has `cmp r0, r6`. Read through an
inline accessor (`data_0209d6cc.getMapNo()`, in-class `int getMapNo() { return
mapNo_; }`, no copy in the ROM) the compare is DQV's, either way round: the
inlined call's result is a temporary, and a temporary goes second. DQIV's
checkTownMapLink reads the name through `g_Global.getMapName()` too. So when a
compare of a field against a global member has the operands crossed and no
spelling turns it, read the member through an inline accessor.

### A difference used twice, held in a local, moves a hoisted address (2026-11-04)

DqvTownUnk0214da98::placeBlock (0x0214db50) adds `(x - i) * 0x8000` to two
vectors in its inner loop and `(z - j) * 0x8000` to the same two. Written out
twice, mwcc hoists the product out of the j loop first and takes `move`'s
address (`add r7, sp, #0x10`) after it; DQV takes the address first. With the
differences in locals (`int dx = x - i; int dz = z - j;`, inside the if, used
in the four lines) the order is DQV's and the function matches; `dx` alone
does too, the products in locals (`dx * 0x8000`) do not, and the locals above
the if are 51 off. Found by decomp-permuter (the Tools section): its zero
state was exactly the `x - i` local. So when two hoisted computations come out
in the wrong order, a repeated expression written once as a local can swap
them.

### A store placed before the next value's computation (2026-11-04)

DqvTownUnk02152b9c::setMaskAround (0x0212f268) grows each hole: `size +=
step / 2; step = 0x40 - size; hole_[i].size_ = size;` gave i and size the
other way round in r6/r7 (declaration orders, loop forms and types could not
turn it). DQV's order is `size += step / 2; hole_[i].size_ = size; step =
0x40 - size;`: the store right after the value it stores, the next step after.
The instructions are the same either way; only the register colouring of the
two loop-carried values follows the statement order. Found by decomp-permuter
(its zero wrote the store as `size_ = (size += step / 2)`).

### Two inline accessors colour a record copy (2026-11-04)

HaveAction::setup (0x0200d884) copies a member record's HaveAction into
itself: `MemberStore* rec = &g_MemberStore[index]; *this = rec->haveAction_;`
gave the record r0 and the copy's source r1, the loop pointers r2/r3; DQV has
the record in r2, the source in r3 and the loop in r0/r1 (37 halfwords; every
pointer, reference and loop spelling kept it). Through inline accessors it is
DQV's: `MemberStore* rec = getMemberStore(index); *this = *rec->getHaveAction();`
(both new in MemberStore.hpp, no copies in the ROM). One accessor alone
(the HaveAction's) gives 35; the record through `getMemberStore(index)` twice
gives 9; both as locals, 0. decomp-permuter pointed the way: its best state
(630 to 220 in its score) wrapped `&rec->haveAction` in an inline function.
Same family as checkTownMapLink's getMapNo(): an inlined call's result is a
temporary and takes its register after the values already live.

### Object boundaries decide what a store can alias (Slime Touch, 2026-11-04)

The fade update (ov002 0x0212829c) read `s_unk_060` after the byte store of the
fade's alpha in ours and before it in DQV; every spelling that read it earlier
was folded into the read before the division (kept in r5), and `volatile`
reproduced DQV's order but with the base registers swapped. The cause was the
data model, not the function: the alpha byte sat inside our `s_settings`
(0xA0 bytes, one object), while in DQV it is the twelfth byte of a separate
object right after it, `s_fade` (the slime race's SlimeRaceFade without the
stamina costs: x, y, w, h, z, alpha, color, 0x1C bytes). A byte store into
the same object as other fields may alias anything, so mwcc re-reads after
it; a byte store into another static cannot touch `s_unk_060`, so the load
moves above it (and no `volatile` is needed). With `s_fade` split off the
function matched at once, and the file's other 149 functions stayed
byte-identical: the objects are created after the first function, so .data
keeps creation order, and the two declarations in place keep the bytes.

Lesson for the generated SlimeTouch/SlimeRace modules: a block of .data that
one pool word reaches is not one object; the race's four objects (`s_unk924`,
`s_config`, `s_state`, `s_fade`) are the guide for `s_settings`. A park whose
residue is "DQV reads X again" or "DQV keeps the first read" is a question
about which object X and the stores around it belong to, before it is a
register question.

### Three small levers from the piece countdown (ov002 0x0212ad74, 2026-11-04)

- A constant derived from a register: DQV sets `se = 0` (`mov r2, #0`) and then
  `time = -1` as `sub r1, r2, #1`; ours had `mvn r1, #0` first. mwcc's
  materialiser derives a constant from a register that holds a known one when
  that value was assigned *after* it; so `int time; int se = 0; time = -1;`
  (declared first for its register, assigned after `se`). Ours did the same
  trick the other way round for 0x1F5 (`rsb r2, r1, #500` from the -1).
- A compare with no consumer: `ldr r0, [r4, #0x6c]; ...; cmp r0, #0` with
  nothing reading the flags is a conditional assignment of a value the
  variable already has: `se = 0x1f5; if (piece->unk_6c == 0) se = 0x1f5;`.
  The front end keeps it, the back end drops the redundant move and keeps the
  compare. Two arms with the same statements, a ternary, dead locals and an
  empty `if` all fold away completely.
- Case order: with `case 4` before `case 3` the two constants of case 4 come
  out as `moveq` then `ldreq`; the other order schedules the pool load first.

### The permuter's first crack: the stage mark (ov002 0x021292d4, 2026-11-04)

Four locals and four parameters kept across calls, ours coloured r5-r8 in another
order than DQV's. decomp-permuter (a local checkout, its
compile hook on our mwcc, a C extraction of the function in scratch/perm/) found
in ten minutes a state at a quarter of the base score whose two changes were
honest: in the fade-in branch `alpha` is assigned before `unk`, and in the last
branch the division goes through a temporary. Carried into the real file, the
first change alone fixed the colouring; declaring `unk` before `scale` then put
`mvn r8, #0` before `mov r4, #0x1000`, and the function matched. So the
permuter is a lever for register residues when it is read as a hint, not
copied: its best states also carried a semantic change (`alpha > unk`) that
was the same register effect in dishonest form. Setup for a function:
scratch/sr/mkperm.py SRC ASMFUNC MANGLED DIR writes target.s, compile.sh and
settings.toml from the asm block; base.c is a C extraction compiled in C++
mode (pycparser reads it, mwcc mangles the calls the same).

### mwcc folds two reads of one expression, not a read through another (2026-11-04)

The piece timer (ov002 0x0212aa88) reads `piece->unk_58` for the limit and again
for the switch; DQV loads it twice, ours once. The slime's action step (ov003
0x0212a748) switches on `slime->stretch` and passes it to a call in the inner
default; DQV loads it again for the call. No store or call sits between the
reads, and `volatile`, locals, inline helpers and reorderings all keep the one
load (an inline helper's `p->unk_58` is folded with `piece->unk_58` across the
parameter copy). The permuter found the state: a pointer to the field taken
earlier, and the second read through it (`switch (*state)`). mwcc's common
subexpression elimination is by expression: `*state` and `piece->unk_58` are
not the same expression, so the second is loaded again, while the pointer
itself costs nothing (folded into the addressing). In the timer the pointer is
the state's handle, used for the switch and the stores (`*state = 3`), which
reads as source; in the action step it is `*stretch` in the call. Both
matched with it, and the taking of the pointer at the top also gave DQV's
callee-saved pair (piece r5, object r4). So a residue "DQV reads X again" with
nothing between the reads is a second lvalue for X in the original, most
likely a pointer or reference to it.

### The in-place clear of a static array: what mwcc does not do (2026-11-04)

Three parks share one shape: `mov r0-r3, #0; mov r4, #20; loop: stmia r5!, {r0-r3}
x2; subs r4; bne` over a static (the race's and Slime Touch's effect slots,
640 bytes, 0x02128cc0/0x0212cb9c twins; the two entry starts clear their work
the same way). Probed in scratch/sr/c/fill*.c with the game flags: that loop
is mwcc's own clear routine, and it only ever clears stack storage: a local
aggregate `= {0}` (then copied to the static with ldm/stm), a temporary from
`s = T()`, an array element assignment, a 32-byte chunk assignment. `memset`
is a tail call at every size (64 to 640; no intrinsic, `#pragma intrinsic`
does nothing, `__memset` is a plain call); `MI_CpuClear32/Fast` are calls;
placement new of a POD does not zero (mwcc 2.0 treats `T()` as default
initialisation), a constructor `: e()` leaves the temporary uninitialised,
an array placement new calls `__clear`, explicit word stores come out as
`str` runs, and a 20-iteration loop of 32-byte zero structs builds a stack
temporary too. So the original has a construct not yet found that makes the
compiler clear at the static's address with its stack routine; a reference
or pointer parameter of an inline helper is the next thing to try. Until
then those three stay asm.
### A typed record keeps the entry's address out of the compare (2026-11-04)

func_02061b08 (0x02061b08, ARM, the map link index search) read the index
through byte offsets: `off = lo * 6; if (key == *(u16*)(index + off)) {
exits = *(u16*)(index + off + 2); ... (index + off + 4)`. mwcc shares
`index + off` between the compare and the two loads, so it adds it before the
compare and loads the key through that register; DQV loads the key with a
register offset (`ldrh r3, [r4, r12]`) and adds only after the `bne`. With
the index typed as its 6-byte record (`const Index* index`, `index[mid].key`,
`index[lo].key`, `index[lo].exits`, `index[lo].name`) the compare's address is
`index + lo * 6` as one scaled index and the field loads are separate
expressions, and the function matches. The permuter's zero cast the compare's
offset to unsigned, which breaks the same sharing dishonestly; the typed record
is the honest form.

### The implicit copy gives the source the first register (2026-11-04)

HaveAction::store (0x0200d8f0) writes the member's actions into its save
record. `rec->haveAction_ = *this;` (mwcc's memberwise copy: a loop over the
18 Action records, then the three fields) walks the destination in r4 and the
source in r1; DQV has the destination in r1 and the source in r4 (17
halfwords, every pointer, reference and accessor form the same). The implicit
copy evaluates the source first, so it takes the first register. DQV's code is
a hand-written copy: `Action* d = rec->haveAction_.newAction_; const Action*
s = newAction_; Action* end = rec->haveAction_.newAction_ + 18; do { the four
members } while (d < end);` then the three fields through rec. The destination
declared first takes r1; `end` must come from the record's array again (from
`d + 18` it is 3 off), and the fields must go through rec (through a HaveAction
pointer: 35). setup, the copy the other way, is the implicit copy with the two
accessors (above); as a hand loop it is 42 off. decomp-permuter found the
loop's shape on the C seed.

### One reference for two calls on the same member (2026-11-04)

AfterActionTask::isMessageStatusChangeRelease (ov000 0x0213b484) calls
`isRelease()` on the actor's status change at the top and
`getReleaseMessage()` on it at the end. Written as two member paths
(`actor->haveStatusInfo_.statusChange_.isRelease()`), mwcc forms the member's
offset (0x73 << 2) before the actor's loads and adds it to the actor's
register; DQV loads the actor, copies it, and forms the offset into r0 after,
both times (125 halfwords, with every accessor and re-read form the same).
Through one reference (`status::StatusChange& change =
actor->haveStatusInfo_.statusChange_;`, or a pointer) used by both calls the
function matches: the reference is one address computed where it is declared
and kept, so each call takes the base from it. So when a member's offset is
hoisted above the loads around it and DQV forms it afterwards, look for a
reference or pointer local the original took once.

### Three things read off one function's branches (calcEffectValueException, 2026-11-04)

AttackAutoActionParam::calcEffectValueException (ov000 0x0213b690, 106
halfwords off) fell to three readings of DQV's branches, none a register
residue. (1) Its `== 0x5e || == 0x5f` and `== 0x10 || == 0x11` tests are
`subs r0, #0x5e; cmp r0, #1; bhi`: a range check on the difference, which
`a >= 0x5e && a <= 0x5f` and a switch with the two cases do not give (two
compares); `(unsigned int)(actionIndex_ - 0x5e) <= 1` does (an inline
helper with the same body too). (2) The `== 19 || == 21` test has a third,
redundant branch: `cmp #21; beq body; bne skip`. A duplicated term in the
source, `|| actionIndex_ == 21` twice, gives exactly that: mwcc folds the
repeated compare and keeps its branch. (3) The `s_rateEnable_ == 0` branch
jumps past the 0x10/0x11 halving too, so that block is inside the rate
check, not after it: our C had it outside, a behaviour difference the bytes
exposed (a branch target is one halfword; always read where a skip lands).
The -O3 drop the flag sweep showed (106 to 55) was the two range checks.

### Open: counters DQV keeps in memory and never reads (2026-11-04)

Two parks share a shape no spelling has reached. unkfunc_dqv_02034818
(BasePartyStatus, 79 halfwords) and cmd_dqv_0202db80 (DqvMemberCommand, 205)
each fill a list through a walking pointer (`*p++ = j`, kept on the stack in
both compiles) and count what they put in; DQV stores the count's zero at its
declaration, increments it in memory (`ldr; add; str`) and never reads it,
ours drops the dead counter. In 02034818 the outer loop's index lives on the
stack the same way while the table it indexes is walked by a pointer. Tried:
the count read after the loop (a `>= 4` break as DQIV's forceReorder has),
narrow and unsigned types for it and the index, an inline helper taking both
by reference, the index kept in the array write, a template-copied
initialiser. FLDObject::draw (17, ARM) is a cousin: after
`func_0206b294(&x1, &y1, &x2, &y2)` DQV increments x2 and y2 in their stack
slots and reloads them for each use, ours keeps them in registers. Something
makes these locals memory-resident for mwcc (address taken in a way we do not
write, a struct, a reference parameter); the next lever is to find a matched
function in this ROM with the same shape and read its source.

The twin search (every built object scanned for `ldr rN, [sp, #k]; adds
rN, #1; str rN, [sp, #k]`: 34 matched functions have it, unkfunc_dqv_02034284
and BattleSelectTarget::setTargetGroup among them) says the shape itself is
ordinary register pressure: in every twin the counter is read later (an
array index, a comparison). The parks' counters are never read, so DQV's
source read them somewhere we do not see, most likely under a statement that
compiled to nothing but kept the variable live (the kind of stripped debug
use BillboardItem's two unreferenced .rodata objects also show). Parked on
that evidence; 02034818's parked C keeps DQV's loop shape.

The pragma evidence (2026-11-04, later): `#pragma opt_dead_assignments off`
around the function reproduces the kept counters (0202db80 205 -> 64,
02034818 79 -> 20, the rest other residue), so the shape is the dead-store
pass left undone; but the same pragma over a whole unit breaks matched
functions (3 of BasePartyStatus's 54 zeros, 3 of DqvMemberCommand's 27, 10
of FLDObject's 81, 3 of HaveStatus's 45, 4 of FieldData's 35;
`scratch/so/unit_pragma_check.py FILE MODULE PRAGMA`), so DQV's build ran
the pass and the counters were live in its source. Not live enough: a no-op
read (`found;`, `(void)found`, `(void)(found <= 4)`, an empty `if`,
`(void)&found`) and a local struct holding the pointer and the count (plain
fields, an initialiser, an inline add method) all leave 79: mwcc scalarises
struct locals and drops a dead field as it drops a dead local. Outside
twins say the same as this ROM's: pokeplatinum's 26 functions with the
in-place increment all read the counter later (CapsuleGraphics_
PopulateSealPage: `sealIndex++` then `if (sealIndex >= 8) break`). pokeheartgold's 18 the same (loop indices and
walked pointers read later), and an address escaping through an empty
inline taking `int&` or `int*`, or an unused pointer to the counter, leaves
79. initSjisTables's two-instruction schedule (the sizeE0 store between the
buffer's address load and the zero) has no twin in either corpus or in this
ROM in either order. Thirty-minute permuter runs on checkTargetJouk (15,759
candidates), setArrayPos (32,527) and levelup (15,076): no state below the
seeds (2026-11-04, later).

From DQIV's side (2026-11-04, later): DQIV's matched twins spell their
counters read (PartyStatus::forceReorder: `*p++ = ...; j++; if (j >= 4)
break;`, a compare DQV's 02034818 asm does not have; CommonCommand's
member match: `match[matchCount] = i; matchCount++` then `matchCount`
compared), and its one case of dead stores kept is FLDObject::draw's four
`near.z = z` (DQIV's own "wtf this match" comment): `near` is an aggregate
whose address went to calls, and mwcc leaves stores into such an object
alone. Tried on ours: the order list and its count in one struct whose
array a pointer walks (02034818: 74, the array's initialisation changed,
the count not kept); x1..y2 as a rectangle struct passed by member address
(FLDObject::draw: 35 to 38 against 17; DQIV's statement order alone 22).
The counters stay open: DQV kept them without a read and without an
address we can find.

### Loop locals at function scope: the register order follows the declarations (ov003 0x0212b1a0, 2026-11-04)

The race's draw (unkfunc_dqv_ov003_0212b1a0, 122 instructions) sat at 17
lines off for a week: the loop counter and the animation number had swapped
registers (DQV i in r7, anim in r6; ours the other way), and the slime's time
was read a little later in DQV. Every order of the loop body's declarations
(`int anim; SlimeRaceSlime* slime = ...; SlimeRaceSprite* sprite = ...; int
frame;` inside the `for`) left it at 17.

The lever is the scope. With the four loop locals declared at function scope,
next to `i`, mwcc colours them in declaration order together with the rest:
`int anim; int i; SlimeRaceSlime* slime; SlimeRaceSprite* sprite; int frame;`
is DQV's order (anim r6, i r7, slime r8, sprite r9, frame r10; a sweep of
the 120 orders found exactly one at zero). The second half was the read of
`slime->time`: DQV reads it after `if (anim == 0) anim = 6;`, so the
statement `frame = slime->time >> FX32_SHIFT;` goes after that fix, not
before it (before it, the best order is 8 off). Byte-identical.

The general shape: when a loop body's locals take the wrong registers and no
order inside the loop helps, hoist the declarations to the function's top and
sweep the order there (`scratch/sr/vt2.py` with an `itertools.permutations`
variant file does the 120 compiles in four minutes). The original programmer
declared everything at the top, C89 style; the register order is the fossil
of that.

### A select inside a shift: the shift moves the flag read (ov003 slimeRaceDrawPartQuad, 2026-11-04)

The race's part quad (69 instructions) picks its four texture corners by two
flip bits and scales them to fx16 texels. Ours, 57 lines off: `u0 =
(part->flipH ? cell->u1 : cell->u0) << 4;` and three more like it. DQV
reads the flip byte twice at the top (`ldrb r2, [r0, #1]; ldrb r0, [r0,
#1]`), tests one bit, does both u selects, tests the other, does both v
selects, and only then shifts all four. Ours read the byte, selected and
shifted u0, then u1, then read the byte again for v. Declaration orders, flip
locals, int or bool temporaries: 48 to 84 off.

The shape that matches is the plain select with the shift as its own
statement: `u0 = part->flipH ? cell->u1 : cell->u0;` (four times) then
`u0 <<= 4;` (four times). With the shift inside the expression mwcc treats
each line as one unit (load the flag, select, shift, store to the local);
with the selects alone it sees four conditional loads sharing two flags and
groups them by flag, which is DQV's schedule. Byte-identical; the only
"difference" left in the side-by-side was `lsrs r2, r2, #31` against `movs
r2, r2, lsr #31`, the same instruction in two spellings (scratch/sr/sbs.py
now folds the `movs ... lsr` form too).

The reading: when a function computes several values that each pick by the
same flag, and DQV tests the flag once per group, the original wrote the
picks as bare assignments and the arithmetic on them afterwards.

### One epilogue for every return: the value is already in r0 (ov028 0x0218a234, 2026-11-04)

The sugoroku pad step (__cmd_dqv_0218a114::unkfunc_dqv_ov028_0218a234, Thumb,
277 instructions) tries up to six moves and returns 1 on the first that
works: `if (unkfunc_dqv_ov028_0218a4c0(...) == 1) { return 1; }` six times.
Ours gave each site its own exit (`add sp, #84; mov r0, #1; pop`), 205
halfwords off. DQV has one exit for all six: `cmp r0, #1; beq EXIT`, and
EXIT is just `add sp, #84; pop`, with no `mov r0, #1` anywhere. The return
value is the call's result, still in r0, which the compare has just shown
to be 1.

mwcc writes that when the source returns the compared value itself:
`ret = unkfunc_dqv_ov028_0218a4c0(...); if (ret == 1) { return ret; }`
(one `int ret` for the function). Every `return ret` then means "return r0
as it is", the six returns are identical, and the compiler merges them into
one epilogue. With `return 1` the sites are not identical to the compiler
(each needs its own constant) and no merging happens, except at one site
where mwcc noticed r0 already held 1. A `goto` to a single `return 1` gets
within 9 lines (the branch polarities differ); the result variable is exact.
The function's seventh exit, `return moved;` in the fork branch, had the
same shape in our source all along, which is the hint that the original
programmer wrote the others that way too.

The second half: `unsigned short index = 0x8000 - padDir + angle;
getParamDir4ByIdx((short)index)` gave `lsl/lsr` (a zero extension) then
`lsl/asr`; DQV sign-extends twice. `int index = (short)(0x8000 - padDir +
angle); getParamDir4ByIdx(index);` is the form: the cast to short cuts the
sum once, and the short parameter cuts the int again. A `short index` cuts
only once (the compiler knows the local is already short).

### Struct copies through reference accessors (MonsterStatus 0x02129618, 2026-11-04)

MonsterStatus::unkfunc_dqv_0200bb30 (ov000, 660 halfwords and 0x120 bytes
too long) copies the target's HaveStatus, HaveAction and HaveBattleStatus
into the monster. As plain member assignments mwcc formed each field's
address from `this` and `target` again (`add r0, r5, #0; add r0, #196;
ldrh ...`, the offsets being past Thumb's immediate range); DQV holds the two
objects' addresses in registers and copies field by field from them. The
accessor lever (checkTownMapLink, HaveAction::setup) does it: an inlined
accessor's reference is a temporary held in a register. Exact form:
`haveStatusInfo_.getHaveStatus() = target->haveStatusInfo_.getHaveStatus();`
and the same for `getHaveAction()`, both sides through the accessor
(HaveStatusInfo.hpp, beside its getStatusChange()); the HaveBattleStatus copy
only on the source side, `haveBattleStatus_ = target->getHaveBattleStatus();`
(CharacterStatus.hpp): DQV writes that one through `this` plus the field's
offset in a register while reading from the held source. With the accessor on
both sides of all three, 273; the memberwise operator= and copy helpers of the
earlier looks never held the bases. Twelve matched functions needed no change.

### Four moves on the piece helper: argument locals, a zero default, an index before its counter (ov002 0x0212a4fc, 2026-11-04)

The Slime Touch piece helper (func_ov002_0212a4fc, 70 instructions) picks a
move row by the move and the piece's state, an animation, and calls the
move starter with six arguments, two of them on the stack. 18 lines off for
a week ("DQV reads the object again and keeps se, speed in r4, r5"). Four
small moves took it to zero, each worth remembering:

- DQV loads `piece->object` once for the `>= 4` test and again for the
  call argument. mwcc folds two reads of one expression, so the second
  read is through another: `int* object = &piece->object;` and the call
  passes `*object` (the test keeps `piece->object`). 18 to 13. The lever is
  the same as the piece timer's (above, "mwcc folds two reads").
- The sixth argument `a != 2 ? s_settings.unk_2c << FX32_SHIFT : 0` as a
  conditional expression branched; DQV has `mov r5, #0; lslne r5, ...`: a
  variable with a zero default and an if (`speed = 0; if (a != 2) speed =
  ...;`). 13 to 10.
- DQV loads the row's first two fields (the register arguments) before
  the speed and the sound, ours after. Two locals read before the speed
  statement (`p0 = row->unk_00; p1 = row->unk_04;`) give that order, and
  with it the stack pair lands in r4/r5. 10 to 5. The original surely
  named them; we have no names for the fields yet.
- `row->anim[piece->unk_70++ & 1]` had the increment's temporary and the
  index in swapped registers. `int index = piece->unk_70 & 1;
  piece->unk_70++; anim = row->anim[index];` is exact: the index is taken
  first, then the counter steps. The one-statement post-increment, `+= 1`
  after the read, a copy incremented and stored back: 5 to 12.

The sprite step next door (func_ov002_0212ae08, "the sprite pointer in r3
against our r4", bounded in the morning) fell to the same kind of move: `int
count = sprite->frameCount;` read before `int frame = piece->unk_14[0] +
dt / 2;`. The two reads in the other order (the count inside the compare)
put the sprite in r4; read first, the count's register frees the sprite's.
When a park is "one pointer in the wrong register", look for a field of it
that DQV reads earlier than our expression does.

### The texture setup: a pointer kept across a call, stack slots by declaration, case order sets the exits (ov003 0x0212b5a0, 2026-11-04)

The race's texture setup (unkfunc_dqv_ov003_0212b5a0, 182 instructions, a
changed NNS_G3dResDefaultSetup that gives each texture its own VRAM block)
was 84 lines off with "a frame 8 bytes larger". Three moves, in order:

- Each loop iteration reads the entry's texture parameter twice and writes
  it once, around the GX_LoadTex call. Ours called the inline accessor
  (`TexParam(tex, i)`: the dictionary's ofsEntry and entry size) three
  times, and mwcc recomputed it after the call. DQV computes the address
  once and keeps it across the call in r6/r5: `unsigned int* param =
  TexParam(tex, i);` at the top of the loop body, `*param` for all three.
  79 to 20. (The accessor for the next entry stays a call of its own: DQV
  shares its ofsEntry and entry size with the first, which the compiler
  does by itself.)
- The four scalars that live on the stack (texSize, plttSize, ok, texKey)
  sit at sp+16, +12, +8, +4: mwcc gives the first declared the highest
  slot, so they are declared in that order, after `keys[256]`. 20 to 10.
- The switch's animation cases (`'BCA0'` and four more: nothing to load,
  return TRUE) came first in our source and their exit sat right after the
  dispatch. In DQV that exit is the second-to-last block, after the
  BMD0/BTX0 case's own return TRUE and before the default's return FALSE:
  the animation cases are listed after the model and texture cases. The
  dispatch itself is a value-ordered binary search and does not care. 10
  to 0 (with the case's `return TRUE` kept; a `break` to one return after
  the switch merges the two exits, which DQV does not have).

A case's position in a switch is visible in the layout of its exit block
even when the dispatch is value-sorted: when the tails come out in the
wrong order, reorder the cases.

### The matched twin's shape: an index computed in the loop, not stepped (ov019 drawMemberIconPages, 2026-11-04)

drawMemberIconPages (83 instructions) draws twelve member faces of a page.
Ours stepped an index: `int index = page * 12;` before the loop and
`index++` at its end, with `members[index]` inside. mwcc turned that into a
pointer walk (`add r6, r6, #2`) and kept the index too; DQV indexes the
array by a register it steps by one (`lsl r0, r6, #1; ldrsh r0, [r7, r0]`,
`add r6, r6, #1`). Every index type, a const pointer copy, a while loop:
11 to 28 lines off.

The matched function next to it, drawPartyIconPages, had the answer: `int
index = page * 5 + i;` as the first line of the loop body. Written that way
in ours (`int index = page * 12 + i;`, the count as `count - page * 12`),
mwcc hoists `page * 12` and makes `page * 12 + i` the induction variable it
steps, which is DQV's code to the byte. The programmer wrote both the same
way; the twin is the source.

Before spelling a residue by hand, read the matched function of the same
shape in the same file (here: the other icon page). The ov019 menu file has
several such pairs.

The same evening the race's sheet loader (slimeRaceLoadSheet, 188
instructions, "found split across r12 and r6", 120 declaration orders and
the permuter without effect) fell to its twin in the other minigame,
slimeTouchLoadSheet, which is matched: the slots walked by index with `int
fileNo = s_textures[i].fileNo;`, not by a stepped pointer; a `void* file`
for both loaded files (the race's reused `found`); the declarations in the
twin's order (size, character, palette, path, file, slot, index, found,
i). The twin's form alone was 41 lines off, because the race's version
keeps a `chr` alias of the character data for the parameter fields; with
that line back it is exact. Slime Touch and Slime Race are two copies of
one code base: for every park in one, read the other's matched copy first.

### An inline accessor is not its expression: the walk's execute (ov028 0x0218a114, 2026-11-04)

The sugoroku walk's execute (Thumb, 95 instructions) sat at 23 lines, then
13: the squares-left byte tested straight from the global at the top (no
local), and in the fork branch the local for it declared after the square
and the panel number. The last 13 lines were the panel and the byte in
r0/r1 the wrong way round, and every order that read the byte first undid
the prologue.

The line that closed it: `int panel = square->panel_ + 0x1b;` in place of
`int panel = square->getPanelNo();`. The accessor is a one-line inline
(`return panel_ + 0x1b;`); the generated code is the same two instructions,
but mwcc gives an inlined call's result a temporary of its own before the
local, and that temporary's lifetime is what put the panel in r1. Written
as the expression, the panel goes to r0 and the byte to r1 as in DQV, and
the two reads land in DQV's order. The matched code in the same file uses
`getPanelNo()` freely inside conditions and switches; it is the assignment
to a local that differs.

When a one-line accessor's result goes into a local and the registers of
that block are swapped, try the field expression in its place (and the
other way round where ours already spells the field).

### A different type is a different expression: the monster book page (ov019 drawMonsterBookPage, 2026-11-04)

drawMonsterBookPage (Thumb, 95 instructions) was 21 lines off: DQV holds
`page << 4` twice, once in r7 for getMonsterNo's index and once on the
stack, computed after the clamp call, for isEncount's. Every second
variable we wrote for it (`int first = page << 4;`, `page * 16`, a local
in the loop) was folded into the first by mwcc's common-subexpression pass,
91 instructions instead of 95.

isEncount takes an `unsigned int`. Written `isEncount(i + ((unsigned
int)page << 4))`, the shift is an unsigned expression, which mwcc does not
fold with the signed `page << 4` of `top`; the loop-invariant unsigned
value is hoisted after the clamp and spilled, exactly DQV's stack copy (21
to 11). The last ten lines were which of the two gets the register: `int
count = 0xca - (page << 4);` first, then `int top = page << 4;` (the count
was declared from `top` before) gives top the register (11 to 0).

The reading: when DQV keeps two copies of one value and mwcc folds every
second spelling, look at the callee's parameter types; a signedness
difference on the argument makes the expression its own.

### The pass that moved it: per-function pragmas on the ov005 player move and drawBlock (2026-11-04)

A sweep (`scratch/so/pragma_sweep.py`, results in `scratch/so/pragma_results.txt`)
wraps each park's NONMATCHING block in `#pragma push` / one toggle / `#pragma pop`
for 21 toggles (opt_strength_reduction, opt_loop_invariants, opt_common_subs,
opt_lifetimes, opt_propagation, opt_dead_assignments, opt_dead_code,
opt_unroll_loops off; optimization_level 0-3; optimize_for_size on/off;
scheduling off/946e; peephole off; global_optimizer off; opt_vectorize_loops
off; inline_depth(0), auto_inline off, dont_inline on). Two zeros:

- The player's move, DqvFieldUnk02130e54::unkfunc_dqv_021314fc (3 -> 0 with
  `opt_common_subs off`): in the locked branch DQV builds position_'s offset
  (0xfe0) in r1 before the stage flags' call; the common-subexpression pass
  gives the shared address r0. Every statement form had been tried.
- FieldData::drawBlock (12 -> 0 with `opt_propagation off`, also with
  `opt_dead_assignments off`): G3_TexImageParam's inline shifts the texture
  height (`sizeT_ << 23`); when the parameter copy is propagated the shift is
  scheduled right after its load, DQV shifts it after the other bits. A
  pointer local for pBlockTexture_, unsigned casts on the sizes, the height
  in a local, DQIV's declaration placement (36): all 12.

Both were put in C under `#pragma push` / the toggle / `#pragma pop` with a
"not original" comment (5b610de6; drawBlock's pragma is gone since the SDK's
enum parameter types, below), as the matched tree already does:
`opt_propagation off` on cmd_dqv_02030158 (DqvPartyLinkCommand),
DisplayPlugin_DOUBLE3D::update and MenuFrameRequest::draw, `dont_inline on`
on DqvPoisonMonsterTask::setup and FieldPartyDraw::setup, `optimization_level
3` on the TownShipAction2 unit, the unroll pragmas on ScreenEffectRiremito;
DQIV's sources carry `opt_common_subs off` on MPExchangePart and
TownShipAction2 with the same comment. `scratch/so/pragma_diff.py FILE
MODULE SYMQ MARK TOGGLE...` prints what a toggle moved (the residue to spell
in source first; the pragma is the last resort).

The rest of the sweep: the counter family (the open note above); drawKazan
80 -> 16 with `opt_common_subs off` (DQV computes `grow + shake * 2 + 12`
for setSize and again for setPosition after the call, ours keeps it in r7;
36 operand orders, a size local, unsigned casts on the size and on the
position's copy, a half local: 80); museum 0204265c 34 -> 30 with
`opt_strength_reduction off` (the loop's two walked pointers become
multiplied indices, a different function) and 22 with inlining off (a
shorter function, not comparable); checkNoSpazzGrowType 3 -> 2 with inlining
off (the same, 32 bytes against 66); everything else unchanged or worse.
`register` on locals changes nothing (actionTypeRebirth 10, the ov001 draw
3, identical bytes): mwccarm 2.0 sp2p2 ignores it.
### A pragma as a probe: the race line check (ov003 0x0212ab44, 2026-11-04)

The race's line check (70 instructions) sat at 9 lines, then 7: DQV finishes
the fixed-point product (`smull; adds; adc; lsr; orr`) before it loads the
slime's dir and z, ours loaded them between. Operand orders, a local for the
product, the multiply spelled out, dir or z locals: 7 to 21. The permuter's
best state needed a volatile return of FX_Mul, which says "finish the
product first" without saying how.

The per-function pragma sweep (scratch/sr/pragsweep.py: `#pragma push`,
one optimisation pragma, the function, `#pragma pop`) gave the mechanism:
`opt_propagation off` takes the function to 4 lines, with the product
finished first. What propagation folds here is the product temporary into
the expression that multiplies it by dir and adds it to z, after which the
scheduler hoists the two loads above the multiply. The source that gives
the same code without the pragma keeps the three steps apart:

    move = FX_Mul(slimeRaceActionField(slime->action, 2), step);
    move *= slime->dir;
    slime->z += move;

Byte-identical. `slime->z += move * slime->dir;` (two statements) is 8
off; the three-statement form is the one. The reading: a pragma that
lowers a residue is not a lever (the ROM was built with the game's flags),
but it names the pass that differs, and the pass names the source shape.

### An unsigned index is not reduced to a pointer: the museum's envoy loop (main 0x0204265c, 2026-11-04)

DqvMuseum020f0ed8::unkfunc_dqv_0204265c (34 halfwords, two sweeps) copies
24 envoys' picture ids into town_[27 + i]. DQV walks envoy_ by a pointer
(r5 = &envoy_[i], `ldrb r1, [r5, #0xc]`, `+= 0xcc`) and multiplies the town
index each time (`adds r2, r4, #0x1b; movs r1, #0x30; muls`); ours reduced
both to walked pointers. The strength-reduction probe (`#pragma
opt_strength_reduction off`, 30) named the pass; the source shape that
stops it for one array only is the index's type: `town_[(unsigned int)(27 +
i)]` keeps the multiply (an unsigned conversion of the induction expression
is not an induction variable to mwcc; `27u + i` is a different expression
again, 33), the envoy side needs an explicit walking pointer (`DqvEnvoy* e =
envoy_; ... e++`: through `envoy_[i]` or getEnvoy(i) mwcc folds the field
into one offset from this, 0xd8), and `int i = 0;` declared before `e` gives
i r4 and e r5 (the pointer first: 8; `i` declared without its initialiser
or at the top: 2). 34 -> 27 -> 8 -> 0, in C.

### Open: the museum's initialize (main 0x02042344, 37 halfwords, 2026-11-04)

The second loop copies 51 (map, uid) pairs from data_02097788 into town_ and
zeroes unk_04. DQV loads uid then map through explicit pointer copies
(`adds r2, r4, #2; adds r0, r4, #0; ldrh r3, [r2]; ldrh r2, [r0]`, r4 the
walked table row), stores map, uid (the 0x15b8 offset from the pool each
iteration, +2) and the zero kept in r1 (copied from i's 0), with i in r5 and
the row in r4; ours loads with immediate offsets and keeps 0x15b8 in a
register. The explicit adds are the shape of a pointer rvalue being
dereferenced, not a field access, but no spelling gives it: the table as
a flat halfword array (`[i * 2]`, `[i * 2 + 1]`: 120 bytes), as `[51][2]`
(37), a halfword pointer stepped by 2 in either load order (37), a 2D row
pointer (37), two walking pointers (not merged, 120), a 4-byte struct copy
through a cast (field by field with immediates, 39), an inline two-argument
setter in both orders (37, right size 112), source locals in both orders
(37, right size), the zero store first (37). No single or paired
optimisation pragma lowers it (`scratch/so/pragma_pairs.txt`). The right
sizes come from the setter and the locals forms; the load addressing is the
residue. Seeds and variants: scratch/perm/musi, scratch/so/musi_vars*.py.
Later the same day: a row pointer declared before the loop and stepped in
its header, with uid read first into a local, gives DQV's registers (r4 the
row, r5 i) and load order: 35, the park's C now. The permuter's best
(scratch/perm/musi, musi2: 680 twice, a row pointer and a uid local) is
that same state. Left: the two `adds` that form the load addresses (an
inline taking the address, byte-pointer casts, a reference, a two-element
array in the record: all folded into `ldrh [r4, #2]`) and the row stepped
before the town (an explicit town pointer in the header: 39).
### Two statements that propagation folds differently: BattleMonsterArray::add (ov000 0x02139888, 2026-11-04)

add (187 instructions, parked for good on 2026-10-29 at 130 lines) places a
joining monster in the free cell nearer the middle: it computes the two
candidate positions, compares their absolute values and fills one side.
Its pragma sweep gave the pass (`opt_propagation off`: 130 -> 20), and under
that pragma the residue was spelling: the two positions' stack slots the
other way round and an extra `cmp r7, #12` at the loop's end. Under the
pragma, `int rightPos;` declared before `int leftPos`, and a do/while or
the for loop, gave 0. Then, without the pragma, the shape propagation
treats differently is the position written as two statements:

    int leftPos = left - width / 2;     // 130 lines
    leftPos -= 0x80;

With the two statements mwcc propagates the second into every use (the
call argument gets `sub r0, #128`, the store after fill recomputes `right
+ width / 2 - 128` from the spilled operands), the positions need no
register, and `group` gets r6 while `index` is spilled. DQV did none of
that: `index` is r7, `group` is stored at entry, each position is computed
once into its slot. The one expression gives exactly that:

    int rightPos;
    int leftPos;
    leftPos = left - width / 2 - 0x80;
    rightPos = right + width / 2 - 0x80;

Byte-identical, no pragma. The declaration order is the slot order (first
declared, highest slot: rightPos at sp+0x14, leftPos at sp+0x10;
`int leftPos = ...; int rightPos = ...;` is 14, rightPos initialised first
32); the loop form is free (for and do/while give the same bytes). A
position as a struct, an array, a short, an address-taken local, an
`i = index` loop start, a `hw = width / 2` local: 26-130, none of it the
point. The reading: `x = a; x -= b;` and `x = a - b;` are different
expressions to the propagation pass (two definitions it may sink into the
uses, against one value it keeps), and when a pragma that turns propagation
off matches, look for a local assigned in steps.

### The SDK's types are the source: FieldData::drawBlock (ov005 0x0212ea7c, 2026-11-04)

drawBlock (160 instructions) was in C under `#pragma opt_propagation off`
(5b610de6). Without the pragma, 4 lines: DQV loads the texture height
(`ldr r1, [r2, #40]`) into its final register right after the width and
shifts it (`lsl r1, r1, #23`) after the other parameter bits; ours loads
it into r0 and shifts at once. The inline is G3_TexImageParam, whose
parameters our header had as `int`: the parameter copy `tSize =
pBlockTexture_->sizeT_` is a plain copy, propagation folds it into the
shift, and the scheduler puts load and shift together. The real SDK
(gx/g3.h, g3imm.h) types them GXTexFmt, GXTexGen, GXTexSizeS, GXTexSizeT,
GXTexRepeat, GXTexFlip, GXTexPlttColor0: enums. An int field passed to an
enum parameter (`(GXTexSizeT)pBlockTexture_->sizeT_`, the cast C++ needs)
is a conversion, not a copy, so the parameter keeps its own value and its
load stays where the argument is evaluated. With the SDK's enum types on
the inline: 0 lines, no pragma. Casts alone onto `int` parameters change
nothing (4); the enum type on the size parameters alone, 3; on all of
them, 0, with either body order. The enums now live in
`libs/NitroSDK/include/nitro/gx/g3.h` (the SDK's name), included by gx.h
and g3.hpp (gx.h itself reaches card.h, which SaveLoad's card.hpp
contradicts); the eleven callers pass the enum constants or cast their
int fields, and every one of them still matches (the gate). The reading:
an inline from the SDK should carry the SDK's parameter types, because a
conversion at the parameter is a different expression to the propagation
pass than a copy, and the ROM can tell.
### Open: two volatile reads, one register swap (DqvActionExecute 0x0201e388, 7 halfwords, 2026-11-04)

The Megazaru block reads the volatile BaseActionStatus::flag_ twice before
its first test (two `ldr` from the same address: volatile, so no CSE), the
first read for the `& 3` test and the `& ~1` clear, the second for the `& 1`
test. DQV has the first read in r1 and the second in r2; ours gives the
first-assigned local r2 whatever its name: reads in DQV's order are 7
halfwords (r2/r1), reads in the other order give DQV's registers with the
two `ldr` swapped (2). Tried: one declaration with two initialisers, both
locals declared at function scope (first or second), unsigned types, a
direct re-read of the volatile for the `& 1` test (15: the clear then
reloads), a const reference (22). The park's C keeps DQV's order of
reads. No single or paired pragma lowers it.

### HaveStatus::levelup: the generator groups the next statement's load through a shared address (2026-11-05)

The residue (8 sbs lines, 14 halfwords) is in two of the seven stat
sections: after the protection and the HP max sections DQV reads the base
stat before the local one and loads the next section's `levelupAdd`
argument after the diff store; in the strength section (and in our build in
every short section) the local is read first and that next load sits
between the two reads, before the subtraction. The mechanism, measured
with the harnesses in `scratch/hs/` (pattern.py reports, per short section,
the load order and whether the next load is hoisted; micro/m*.py rebuild the
shape in a 40-line file):

- It is not a pass. The per-function pragma sweep is flat (every toggle 8,
  `opt_common_subs off` 88); the hoist stays with every O2+ pass pragma off
  at once (scheduling, CSE, propagation, lifetimes, dead assignments, dead
  code, loop invariants, strength reduction, peephole, global optimizer,
  pooling, classresults, unrolling), with `-O2`, `-O3`, `-O4,s` and without
  `-g`; it is absent at `optimization_level 1` and 0.
- It is the code generator's linearisation. When the local's address needs
  an add (`add r1, sp, #132`), the generator evaluates that operand first
  and pulls the next statement's load through the same address register up
  to it, so the register dies early; with the local at sp+0 (the micro
  shape) no add is needed and every section comes out in DQV's protection
  form: base first, next load after the store. In the real frame the local
  sits at sp+0x84 in both compiles, so the frame is not the difference.
- Only a store between the two statements stops it: a store to the global,
  to the local or through `this` placed before the wisdom section gives
  DQV's protection form at once (the protection region then matches), but
  every such store is kept in the code (mwcc does not drop a dead store to
  memory, not even to the escaped local). Nothing code-free blocks it: a
  label, an empty block, `(void)0`, an empty `asm`, an empty or reading
  inline call, `if (0)`, a dead scalar assignment, a `const int` or static
  const local, a typedef, a self-store, a volatile read (emits code and does
  not block), the statements on one line or far apart, `#line` directives.
- Respelling either statement does not move it: the diff as a byte cast,
  `% 256`, int-cast operands, `-local + base`, a byte or int temporary, a
  stepped local, the base or the local or the diff through a pointer or a
  const reference, a comma expression; the next statement's argument cast,
  `+ 0`, through a pointer or a reference, copied to a byte, short or int
  local, the call as `this->`, the result in a temporary, `& 0xFF` on the
  byte store (all "same code" in micro/m3.py).
- Distant edits do not move it (the prefix, the exp and next blocks, the
  tail, extra statements before other sections), so it is not a window of
  the block.

So the bound is sharp: the original has, between the protection and wisdom
sections and between the HP max and MP max sections, something the
generator treats as a store (or a statement boundary of that strength) that
leaves no instruction. A DQIV-style per-section subtraction is not it (its
store is kept). What that construct is stays open; the harness runs one
form in four seconds. The same mechanism explains a class of one-line
residues elsewhere: a load of the next statement that sits early in ours
and late in DQV, with the two operands of the previous statement swapped,
is this grouping, and the lever is a store between them, not a pragma.

### A weak copy whose place the source cannot give (main 0x020555c4, 2026-11-04)

`LZDataObject::~LZDataObject` at 0x020555c4 (Thumb, 12 bytes) is not a function of its
own: it is the weak copy of the inline `~LZDataObject() {}` in DataObject.hpp, so the
source already has it. GameMonsterData.cpp (0x02057d6c) and ov004 use it, and
GameMonsterData.o emits its own copy, but the link keeps the first copy in link order, and
DQV's sits between DqvPartManager.cpp (ARM, ends 0x020555c4) and BillboardCharacter.cpp
(0x020555d0). No .data, .bss or .init gap marks a file of its own there, and neither
neighbour uses LZDataObject in DQV's code (DqvPartManager is ARM, the copy Thumb). So the
unit that emitted it had using code the link dropped as unused. An out-of-line
definition in DataObject.cpp would move it (and the ROM); a made-up dead function to
emit it would be invented code. It stays in the dsd gap.

### Register colouring, measured (mwccarm 2.0 sp2p2, Thumb, 2026-11-05)

The study the owner asked for: controlled functions compiled with the game
flags and read back (`scratch/so/regs/regtest.py FILE.cpp` prints a file's
functions; `readregs.py OBJ` reads each local's register off the global it
loads; `gen_random.py` makes random samples; `fit.py` scores candidate
rules; the exhaustive designs are `x2`, `x3`, `x4*`, the directed ones
`a_order` to `n_ranks3`, `t3`, `t3b`). Setting: int locals loaded from
globals (or struct fields: same results) before one call, used after it
through `sink(x)`, so every local lives across the call and needs a
callee-saved register; Thumb has four (r4-r7), the fifth spills. What holds:

- Names of locals and globals, the externs' declaration order and the
  loads' emission order (always the definition order) play no part.
- Two locals: the one DEFINED first takes r4, the other r5; declaration
  and use orders change nothing (8 of 8 orders, 66 of 66 random cases).
- Three or four locals with one use each, all equal: the DECLARATION
  order decides, not definition or use: the last two declared take r4
  and r5 in declaration order, the earlier ones take r6, r7 in reverse
  declaration order (three: positions 0 1 2 -> r6 r4 r5; four: 0 1 2 3 ->
  r7 r6 r4 r5; the 216 and 576 exhaustive orders). With five, the first
  declared spills; with nine, the five earliest declared spill (`d_pressure`).
- Use counts rank: the locals are ordered by use count descending, ties
  to the later declared; the two highest take r4 and r5 in DECLARATION
  order (not rank: the heaviest at r5 when declared after the second), the
  rest take r6, r7 in rank order (`m_ranks`: 24 of 24 permutations of
  weights 10 5 2 1; `f_weight`, `g_spill`: a heavier local pulls the pair
  to itself, the lightest spills).
- A value born after the call (a call result) is coloured after every
  loaded local and takes what is left, or spills (`a_order`, `e_count`,
  `k_born`); two call results take registers in reverse order of birth.
- A local defined LAST before the call and used FIRST after it, with that
  single use, ranks above the equal-weight ones (the 216 table reversed by
  it; `t3` t0): the shortest range wins its tie. Interval length otherwise
  does not rank (`l_length`, and a length-based cost scores worse than the
  count-based one on 354 random cases).
- Loops: a loop counter takes r4 wherever declared, a walked pointer r5,
  body locals rank by their uses per iteration over function locals used
  once (`c_loop`, `h_loopweight`); declaring a body local at function scope
  changes nothing when weights already order it.
- `register` is ignored.

Scratch registers in a block without calls (`s3`, `s4_shapes`): declaration
and definition orders play no part at all; the expression's evaluation
order is everything. In `out = a + b + c` the loads are emitted in operand
order, the first operand takes r2, the second r1 (the accumulator the adds
write), the third r3; a value used in two expressions is allocated after
the single-use ones (`out = a + b; out2 = a + c;`: b r1, c r2, a r3). A
compare `if (a == b)` loads the left operand into r1 and the right into r0,
the right one's load reusing the base register that the same instruction
frees (`ldr r1, [r0]; ldr r0, [r0, #4]; cmp r1, r0`), both orders. The
0201e388 block replicated alone (two reads of a volatile field, `& 3`,
`& 1`, the clear) gives DQV's r1 then r2 for the reads in our source order,
so that residue lives in the surrounding register state, not in the two
reads.

Loops (`l1_loops`): loop-carried locals are coloured in DECLARATION order
(two sums: r3 and r4 without a call, swapped when declared the other way;
r4 and r5 with a call); a body temporary takes the lowest scratch register
(r2) without a call and the last callee-saved one with a call; the counter
and the walked pointer come after the loop-carried locals (without a call:
counter then pointer; with a call: pointer then counter).

Open: a local defined last before the call whose first use after it is a
call argument and which has exactly one more argument use is demoted to
the last register (`t3` t1-t3, `t3b` s1, `t3c` u0 u6 u7); a store as the
second use (u1), a third use (u2), or the call's result kept live (`t3b`
s6) undo it, and a heavier neighbour changes it (random r022). Not reduced
to a rule yet.

First prediction tried on a park (`l2_rebirth`, actionTypeRebirth's
death-log loop: counter i against a `short log` loaded inside an `if` in
the body, DQV i r4 and log r5, ours the reverse): the replica of the loop
alone reproduces ours with `log` declared in the `if` or at the body's top,
and gives DQV's pair with `log` declared at function scope BEFORE `i`, or
with `log` an int; the real function moves for neither (10 either way; the
int changes the code, 48). The replica lacks the function's other live
values (target, hp, ret, rebirth and the monster branch's locals), and the
pair's order depends on what else is live, so the next phase is replicas
that carry a park's live set, or the rule for how extra live values shift
the pair (`reb_log_vars*.py`). A replica carrying the live set (`l3_rebirth_live`:
target, hp, ret, rebirth live across the loop) still gives ours, so that
pair is not a live-set effect either; it stays open.

The demotion, generated (`t4`: b defined last and used first as an argument,
then a and c once, then k more uses of b, as arguments or as stores, and
0-2 extra uses of a): with a used once, b takes r4 at 1, 3, 4 and 5 uses but
r6 at 2 (argument) and at 2-4 (stores); with a used twice or more, b takes
r6 except at 1 use (r5, the pair) and at 4 argument uses (r5). Not
monotonic in the count; a cost with a parity or a coalescing effect of the
consecutive argument moves, unnamed. A replica of checkTargetJouk's top
(`s5_jouk`) keeps `action` in a register (no spill at that pressure), so it
is not faithful; that residue needs the function's pressure.

Where this stands: the controlled rules are solid in isolation (declaration
order for the pair, use counts, evaluation order for scratch registers,
declaration order for loop-carried locals), the parks' residues sit in
interactions the synthetic replicas do not carry. The matched functions of
this ROM are the corpus that does carry them: mwcc writes DWARF for locals
(`-g`), so each matched compile gives (local, scope, uses) -> register with
full context; reading that corpus is the way to fit the interaction rules.

The corpus (2026-11-05): `scratch/so/regs/dwarf_locals.py OBJ...|@LIST -o
OUT.json` reads mwcc's DWARF 2 (pyelftools with the RELA relocations left
unapplied) and lists every function's parameters and locals with the DIE
order, the lexical depth and one location each: `rN` or `fp+k` (no location
lists: one register per local for its whole life, as the controlled tests
showed). Over the 793 objects: 11,956 functions, 9,594 with locals, 25,859
locals, 21,974 in registers. The DIE order is the declaration order
reversed (1,278 of 1,288 functions checked against the text), so it gives
the declaration rank with full coverage. `srcfeat.py CORPUS OUT` finds each
function's body in its .cpp and tokenises it for the uses per local
(statement index and loop depth of each), the definition, calls crossed;
member accesses and same-named calls are not uses; same-named locals in
sibling scopes get their own declaration. Checked by hand on forceReorder
and isDemolition; `p` in forceReorder is recorded in r0 where the code keeps
it in r5, so a walked pointer's single location can be stale. The pushed
callee-saved set comes from the disassembly (`pushmasks.json`); a pushed
register no DWARF local covers is an invisible holder: the implicit `this`
(no DIE), a parameter copy, a compiler temporary. First reading, on the
functions whose r4-r7 are all covered or whose one uncovered register is
`this` (74 functions): the pair rule holds as measured (the two heaviest by
loop-weighted uses take r4 and r5, in declaration order: the pair's set is
right in 56, its order in 55 of 74), the rest's order is right in 52 of 74
with ties to the earlier last use, and `this` ranks LAST (coloured after
the locals: weight 0 fits, any weight above the locals' breaks the fit).
Open: the sample is small because the extractor finds uses for 17,531 of
24,472 locals and most functions carry a parameter or two in r4-r7; the
next steps are the uses' coverage and parameters as ranked items.

With parameters as items and the names normalised (2026-11-05, 1,228
functions whose pushed r4-r7 are all covered, 3,426 pairs of items): the
rules are tendencies in real code, not laws. Of two locals, the one with
the higher loop-weighted use count takes the lower register in 237 against
76 (76%); with close weights the earlier declared does in 165 against 83
(67%); a local takes a lower register than a parameter in 503 against 210
(71%); `this` is below the other item in 677 of 1,192 pairs; of two
parameters the earlier declared is lower in 929 against 708. Exact
prediction of a whole function's r4-r7 by the pair rule: two items 494 of
624, three 79 of 274, four 69 of 330. The parks need exactness, so a
statistical rule over text features will not close them; what the corpus
can still do is twin lookups per park (matched functions of the same
shape, read for how their registers came out and how they are written),
which is the next use of it. The random samples (354 functions, `rand1`-`rand3`) are 87%
predicted by count, tight bonus and declaration with the pair rule; the
misses are of this kind. Scratch registers (r0-r3 inside a basic block)
and loop-carried values are not covered yet; those are where the parked
functions' residues sit, so the next step is the same method on blocks
without calls and on loops.

Twin lookup for actionTypeRebirth's shape (2026-11-05): a loop counter in
r4 or r5 against a local declared after it and used inside the loop, in the
other of the two. In the corpus's real nested cases (the inner local
declared within a few statements of the counter and live inside its loop)
the counter takes r4 and the inner local r5 in every case read (the
museum's envoy loop, getTrapIndex's `surface`, getObjectIn's `maxZ`,
setupChurch's `time` at equal use counts, 020579e8's `texture` and
setGroupMove's `mask` at higher counts than the counter): the weights do
not flip it. The "inner r4" cases are all sequential, not nested: a local
of a later region that does not overlap the counter (setEventAnimation's
`light` after j's loops; getPlayerVoice's `charaNo` inside an `if` that
returns, after i's last read), or same-named counters of sibling loops,
whose mapping the extractor cannot vouch for. So DQV's pair in
actionTypeRebirth (i r4, `short log` r5) is the corpus's ordinary order and
OURS is the odd one. The reader now records each local's type
(`dwarf_locals.py`: mwcc writes `DW_AT_type` as a zero with a REL
relocation against a symbol named `.dwarf_type.<name>` whose value is the
type DIE's offset; the reader follows it). An int counter against a short
or char inner local is rare (8 pairs) and mixed (the short takes the lower
register in 3), so the type alone is no rule either.

In the real function the pair rides on the whole function's colouring:
`int log` keeps the loop's code (ldrsh, tst, eor, strh are the same) and
puts i in r4, but moves `target` from r6 to r5, `hp` from r5 to r6 and
`log` to r6 (48). Twenty-two code-preserving rewrites outside the loop
(`scratch/so/regs/reb_webs.py`, `reb_log_type.py`: `group = 0`,
initialisers at the declarations, `rebirth = 0` before the call, `hp` or
`ret` declared elsewhere, `log`, `i` or `ctrl` declared at the top, a
`hpMax`, `dead`, `mgr` or `m` local, the bit on the left of the `&`, a
while loop, `bool` for `ret` or `rebirth`, `unsigned short log`) leave the
pair as it is: 10 when the code holds, 13-18 when a rewrite moves stack
slots or an instruction, 48-249 when it changes the code. mwcc's
colouring order is therefore a global numbering the loop's spelling cannot
reach: changing a local's type elsewhere reorders unrelated webs (`target`
against `hp`), which fits an order by web number (a count that the
conversions of a `short` local shift) rather than by cost or program
order. For the parks this means a residue of this kind is not a spelling
of the lines that show it; the lever would be a rewrite that shifts the
web count by the right amount without changing the code, which has no
honest form once the obvious ones are spent. actionTypeRebirth stays open
at 10 with that diagnosis.

## Part 4: The big walls and how they fell

### MaterielMenuDraw in the build (ov019 0x02178ff8-0x0217be3c, 2026-10-30)

- The data-order wall (two same-size image pairs never both right under Fable's model) is
  down: src/ov019/menu/MaterielMenuDraw.cpp links with DQV's .rodata (0x0217dec8-0x0217e340)
  and .data (0x021802c8-0x02181ce4); 56 functions C, the five known parks asm; gate OK.
- The freedom the model lacked: the 20-byte "image" of 0x02179ea8 (the bet buttons' x
  positions) is not a local initializer but a file-scope const struct (`s_betX`) defined
  after the last function, declared `extern` above its user. mwcc copies it to the stack
  with the same ldmia/stmia as an initializer image (0 halfwords differ), and a file-scope
  object is created where it is defined (Fable's extern probe), so it sorts as if created
  last. Found by moving one function's image to the front or the end of the creation list
  for every image owner (scratch/mm/anneal14.c; function 18 at the end reached -1 in
  several ways, each failing a different single pair) and polishing those -1 states at
  low temperature (anneal16.c, START=state T0=0.4): seed 51 from best14_18_end_2 found 0.
- Probes that closed other ideas (scratch/mm/note.txt, p1-p9): under ipa file the code and
  image order is the definition order whatever the linkage or call graph; initializer
  literals are a parse-time pool shared among initializers, expression literals a
  codegen-time pool at the end (DQV has both pools too); identical images are not shared;
  a compound literal does not convert to a pointer in mwcc's C++; a template instantiated
  at the end puts its code at the end as well; free initializer strings and extra dead
  consts in the search made it worse.
- The dead const D (a 4-byte .rodata object DQV keeps at rank 0) is `const int none = 0`
  in the last function, used as `-1 + none` (folds; the state wants D last). The unused
  `unkfunc_unused_14` keeps the seven parts lists no live code references.
- Header drift since Fable's compile: DqvTally::pairIndex_ is unsigned short (DQV loads it
  with ldrh); MeisanhinRecord's getFlagsBit0/1 restored. MaterielMenuScreens.cpp calls
  the real names (Fable's .new: drawShopBuyList(flag), drawShopSackCount(item)).
- When dsd delinks to objects (build/eur/delinks/*.o, no .s), mkpark.py has no input; the
  five asm bodies came from scratch/o19mmd/MaterielMenuDraw.parked-wip.cpp.

### The sugoroku board in the build (ov001 0x0214ad44-0x0214d290, 2026-10-30)

- src/ov001/town/DqvTownUnk0214baa8.cpp (26 functions C, three asm parks: draw 0x0214b9a0,
  setup 0x0214bb7c, loadBoard 0x0214c2e0) and src/ov001/town/DqvSugorokuCommand.cpp link
  with DQV's .data (0x021522bc-0x02152434), .bss and .rodata; gate OK.
- The .data wall: DQV has the DqvSugorokuCommand vtable (0x18) FIRST, then the block of
  variables (three 4-byte zeros, the four timer tables, ascending), then the strings. Probes
  (scratch/mm/p11*.cpp): within one translation unit mwcc never puts a vtable before the
  block, under ipa file (its own section right after the block, whatever constructs the
  class, where its virtuals are defined, or whether any variable precedes the first
  function) or without (inside the block, appended last). So the 8 bytes of code (the two
  inline copies, Thumb `bx lr`) and the 0x18 of data before the board are a translation unit
  of their own: DqvSugorokuCommand.cpp, a file that needs the class's vtable and nothing
  else (its only function, never called, dies at -dead; the base is abstract, so a local
  derived class constructs). The board's own weak copies lose to it at the link.
- The three zeros are the `0L` temporaries of dss::Vector3<Fix16>'s default constructor
  (bound to Fix16(const long&)); setup, the only user, is asm, so three named zero statics
  under `#pragma explicit_zero_data on` stand in (an explicitly zero-initialized static goes
  to .bss without it). Defined in the order 0, 2, 1: the heap sort places the first-defined
  at the lowest address, the third next, the second last.
- The board's constructor stores 128 ov028 command vtables. Their .data sections were never
  written before (the three ov028 command files claim no .data, so the linker script left the
  C objects' vtables out: "referenced but has not been written", and the pool words linked
  as 0 + 8 with no error). They stay DQV's bytes: symbols.txt names the 128 vtables at DQV's
  addresses (the start, the +8 labels gone, relocations as start add:0x8), and localize.txt
  renames the C objects' copies `$ov028`. Open for the ov028 lane: those three files' vtable
  order within 0x0218b554-0x0218c154 differs from DQV's in 53 + 32 places (the last file's 24
  are right); the classes' declaration order sets it (docs: "vtables come out in the reverse
  of the order their classes are declared").
- DQV's ov028 vtables point at ov001's `terminate` copy (dsd writes the relocation as
  `to:0x021485d8 add:0x2771` = 0x0214ad49), so no localize for that copy.
- Header drift met: the WIP's `func_02038xxx(&data_020dc07c, ...)` calls are now
  DqvUnk020dc07c's methods (addSquare's unsigned short parameters make the caller convert:
  setup grew 20 bytes in C, parked as asm anyway); DqvSugorokuSquare's back_/unk_20 are
  prev_[0]/prev_[1]; data_020de378/388 are data_020dc07c.unk_22fc/unk_230c. ov028's
  SugorokuCommand_02189bb0.cpp calls the board's methods by name now.

### BillboardItem in the build (ov001 0x0214e7f4-0x0214ea44, 2026-10-30)

- src/ov001/town/BillboardItem.cpp links: 8 functions, __sinit_ov001_02150194 and DQV's
  .data (s_scale, the 1.0f literal, the vtable) and .bss (vertices RT RB LT LB, texture
  coordinates LT RT RB LB, s_vertex, s_texCoord); the statics stay in DQV's construction
  order (LB RB RT LT, LT RT RB LB). DQV's initializer reaches the four vertices from one
  base literal at offsets 0xc, 4, 0, 8: their order in DQV's .bss, read straight off.
- The earlier fits modelled the non-ipa compile. With `#pragma ipa file` the .data was
  already right; fitting tools/object_order.py to the ipa compile (8 creation orders
  reproduce it) and adding objects created at the end gave (12, 12, 6) for one of them,
  and the real compile agreed (scratch/bb/fit_ipa.py, ghost4.py).
- Objects created at the end, by probe (scratch/bb/ghost*.py): an unreferenced static is
  not emitted at all and changes nothing; a function's const local arrays are .rodata
  images created at the end of the file in the sort; folded into a live function they
  changed its code (a char table did not fold: 200 bytes against 96). In a never-called
  function listed in config/eur/dropped.txt the link removes the function and its
  .rodata, so only the order remains: a stand-in for tables DQV's file had and does not
  link (same idea as MaterielMenuDraw's dead `none`).
- A named file-scope float in place of the 1.0f literal (the DqvParticle probe) moves the
  float in the creation order but gives no match here (scratch/bb/search_float.py).
- Re-checked 2026-11-04 (parked-2) for a source without the stand-in function: a
  constrained search over the modelled sort (scratch/so/bbi_constrained.py: each
  aggregate after its four parts, the vtable first, the 1.0f temporary before
  s_scale, the dropped const arrays last) finds 264 definition orders, and the real
  compiler without `ipa file` confirms two of them (texture coordinates LT RT RB LB,
  s_texCoord, vertices LB RB RT LT, s_scale, s_vertex; or s_scale between RT and LT):
  DQV's .bss and .data (s_scale, the temporary, the vtable) exactly, every function
  still matching (scratch/so/bbi_reorder.py, bbi_clean.py). But only with the wip's two
  8-byte .rodata stand-ins in the sort: without any stand-in object the same order
  gives 4 .bss pairs out (non-ipa) and the wrong .data (ipa). DQV's file had tables the
  link dropped; the stand-in stays, in either compile.
- Resolved 2026-11-04 (parked-2) with the validated method (above, "The model holds on
  an original 267-object file"): the registration order from DQV's initializer
  (`scratch/bbi/sinit2.py ov001 0x02150194 0x021503d4`: vertices LB RB RT LT, texture
  coordinates LT RT RB LB, s_vertex, s_texCoord, s_scale last with its 1.0f temporary),
  the vtable after everything, and K dead scalar `const int` locals after the vtable as
  the only free parameter: `tools/object_order.py predict` on the spec gives DQV's .bss
  and .data (s_scale, the temporary, the vtable) at K = 5 and at no other K in 0..8
  (`scratch/so/bbi_spec_*.txt`; K = 3 has the .bss but the temporary before s_scale).
  The real compile agrees (`scratch/so/bbi_consts.py iconH=4 iconW=8 tileH=4 tileW=8
  paletteSize=0x200`): the five consts are setup(name, icon)'s icon geometry and palette
  size, read as `const int` locals in place of their literals; the stand-in function and
  its dropped.txt line are gone, every function still matches, the gate passes.

### The map particles in the build (main 0x02044d14-0x02045eec, 2026-10-30)

- src/main/fld/DqvParticle.cpp links: 29 functions, the static initializer
  (__sinit_0208c1c4, 0x284 bytes) and DQV's .data and .bss. The statics are defined in
  DQV's construction order (corners 0-3, s_vertex, s_textureData, the bounds, s_cosFov,
  s_texCoord), with the constant-initialised ones between them where a creation order
  that gives DQV's layout puts them.
- The "construction order and layout not jointly reachable" verdict was a search failure:
  scratch/DqvParticle_anneal.py multiplied its temperature by 0.9997 per step, so it sat
  at its floor (0.05) after about 14,000 of 1.2M steps and every run was a greedy descent
  (floor 4). With the temperature lowered geometrically over the whole run (3.0 to 0.03),
  3 of 10 seeds of the same model, constraints and objects reached 0 in 2M steps. Check
  an annealer's schedule before trusting its floor; BillboardItem and the other walls
  marked "same class as DqvParticle" may deserve the same rerun.
- Probes on the way (scratch/pt/probe.py, probe2.py): `dss::Fix32(const float&)` binds a
  float literal's temporary, created in the codegen pool at the end; a named file-scope
  `const float` goes to .rodata instead; a non-const file-scope `float` stays in .data and
  is created at its definition, with the same instructions as the literal (0 halfwords in
  0x02045710). Not needed here, but a way to move a float literal in the creation order.

## Part 5: Overlay reference notes

### Town overlay (ov001) notes

Ported from DQIV's ov000: TownCharacterBase/Storage, TownActionCalculate,
TownDamageFloor, TownExtraCollManager, TownStageManager,
TownExtraMapObjManager, TownShopListMap, TownMapEffect, and the furniture
files (Object, Gold, Item, Message, Nothing, Encount, the controls and
their manager and storage). DQV-only: TownFurnitureControlRot,
GroupMove, GroupRot. `scratch/survey.py` compiles every DQIV ov000 file
as thumb and counts its functions that match one of DQV's (a quick way to
pick the next file).

Things that cost time:
- `idiff.py` shows calls as `bl X`: a call to the wrong function passes.
  port_tu's full ROM check catches it (TownShopListMap::openBlack calls
  initialize in DQV, not checkData).
- Constructor and destructor twins: DQV keeps the one that is called. A
  base class's destructor called by derived destructors is D2, a class
  only made by a singleton or an array keeps C1/D1. List the other one
  (and every D0) in dropped.txt, or our build keeps both and every address
  after them moves.
- Weak inline functions (getType, isEnd) come at the end of the file that
  emits them first. DQV's TownFurnitureControlBase::isEnd is a normal ARM
  function in GroupRot's file (an inline one came after getType).
- A member read before a call (uid_ loaded before getSingleton()) comes
  from an inline wrapper on the callee's class
  (TownStageManager::addGroupRot), not from a local variable.
- .data order: constants of the functions and statics come out in the
  reverse of their creation (TownStageManager's dataPad1, dataPad0, the
  radius static, then TOWN_MAP_PATH defined after the code).
- TownShipAction2 (0x02137048-0x02137ae4, all C): the whole file matches at
  `#pragma optimization_level 3` (2 too), not the usual 4. At 4 update's
  two docking angle sums (idx +/- 0x4000 - shipDirection_) are scheduled
  apart; DQIV turned opt_common_subs off around update for the same thing,
  which gets within 14 bytes here. Its vtable (0x02151398) is stored only by
  TownPlayerManager's constructor, so port_tu leaves it in the gap (like
  TownRopeAction2's at 0x02151370).
- Town command file 0x0214a884 (speak and materiel menus): its nine command
  vtables come out in an order set by where each class is declared in
  TownScriptCommand.hpp, not by the function order; moving one class
  (__cmd_speak_to_player_self_closing) to the end of the block gave DQV's
  order. Recompile and compare `llvm-readelf -s` section indices of the
  _ZTV symbols while moving declarations.
- A delinks file name must be unique over all modules (dsd lcf: "Delink
  file name ... already used in ARM9 main"): the ov001 half of main's
  DqvTownUnk020f3db8.cpp is DqvTownUnk020f3db8_ov001.cpp. After renaming
  a source file run `python tools/configure.py eur` again.
- The sliding map object (0x0214eaa8): an argument loaded before
  getSingleton() (`ldr r4, [r5]` then `bl getSingleton`) came out right only
  through an inline TownStageManager helper (collAddPolyPosByMapUid); the
  same call written through `stage_.m_fld` loads it after.
- TownPlayerManager (0x0213ce30-0x0213edb8, all C): the whole file is
  Thumb (`#pragma thumb on` after FLDObject.hpp, whose asm inline is ARM),
  because the header's inline virtuals it emits must be Thumb too: an
  inline function takes the mode in force where it is defined, not where
  it is emitted. Three of them come out at the file's end in the reverse
  of their declaration order (the header declares unkVirtual_34, _38, _30
  for DQV's 30, 38, 34); the others' DQV copies are in main
  (CommonPartyInfo's neighbours) and in ARM command files, marked weak in
  symbols.txt. main's party base has only inline virtuals, so its vtable
  (0x021517B4) and its two getters are emitted here. A switch of one byte
  (`alpha = (unsigned char)alpha;` as its own statement) and declarations
  at the top in another order (unkfunc_dqv_0213e9e8) fixed the last
  register differences. tools/idiff.py needs dsd's UAL disassembly:
  `tools/dsd.exe dis -u -c config/eur/arm9/config.yaml -a build/eur/asm`
  (a fresh worktree has none).
- TownActionWalk (0x0213387c-0x02133d70): DQV's execute repeats the five
  stores of unkfunc_dqv_02133cf8 instead of calling it (not inlined).
- Vtables without `#pragma ipa file` (checked with probes and the town's
  parts, 0x02130f94): they come after all of the file's other data, in the
  reverse of the order the classes are declared, and nothing is size
  sorted (a 128-byte static defined after a function stays before a
  4-byte float literal). With ipa file each vtable gets a section of its
  own, also in the reverse order. Ten of TownSystem's parts matched with
  their classes declared in the reverse of DQV's vtable order; the
  characters' part had to be a file of its own (its floats sit before its
  vtable). An unused out-of-line D0 and implicit destructors the compiler
  emits go in config/eur/dropped.txt.
- Global data and `#pragma ipa file`: with ipa file every global object
  (class statics included) gets a .rodata/.data section of its own, which the
  link pads to 4 (ALIGNALL); without it a file's globals share one section,
  packed. So two `const unsigned short` 2 bytes apart in DQV come from a file
  without ipa file: the world map's poison and barrier tints (DQIV:
  FieldPartyDraw's, an ipa file unit in DQV) are the player manager's
  (FieldPlayerManager.cpp, defined after getDamageColor so its loads stay).
- A file without ipa file whose data must not be size sorted: declare the
  objects `extern` before the functions and define them after the first
  function; an extern declaration creates no object, so they come in the
  order they are defined (DqvFieldBattleTables.cpp's grids: static ones
  defined before the function were sorted, and no order of definitions
  gave DQV's).
- Script command classes with an inline empty `execute` (ov001
  DqvTownCommand021287d0.cpp, `#pragma ipa file`): the inline copies come out
  in the reverse of the classes' declaration order and the vtables take a
  heap-sort permutation of it, so declaring the classes in the order their
  objects are defined gave DQV's function order and DQV's vtable order at once.
- A class's constant statics in .data with a constructor (`static const
  dss::Fix32`, built by the static initializer) follow the file's other data
  when they are defined after the functions (no ipa file); a non-const one goes
  to .bss (DqvTownTrigger021286b0.cpp).
- TownSystem (0x0213c6a8): its first part keeps the Render as a base class
  declared before DemoPart (`struct DqvTownRenderPart : Render, DemoPart`):
  mwcc builds the bases in declaration order (Render first, as DQV does)
  but lays out the polymorphic one first (the vtable at +0, Render at +4).
- TownPlayerAction (0x02143ad0): its 26 Fix32 constants come out in DQV's
  order (collR first, then the others last first) only with DQIV's unused
  checkAbortPos back in the file (its static table takes part in the
  layout; the function goes to dropped.txt, and the table is stripped).
  Its constructor refers to every action's vtable, so the action files'
  vtables (each a section of its own after their statics) had to join
  their .data ranges (TownFallAction, TownIkadaAction2, TownKaidanAction2,
  TownRopeAction2, TownShipAction2, TownSubeAction, TownActionRuraFailed);
  before, our linker dropped them as unused. port_tu said "its .init not
  found" although the initializer matched; the ranges went in by hand.
- Parked: ov001's BillboardItem (0x0214e7f4-0x0214ea44, DQIV's
  riseup/BillboardItem.cpp; .init 0x02150194-0x021503d4, .data
  0x02152688-0x021526cc, .bss 0x0216eea0-0x0216ef00). All nine functions
  match (DQV also calls setAlpha(0x1F), copies icon pixels without DQIV's
  0x9E test, copies a 0x200-byte palette, and has two 8-byte helpers at
  0x0214e8a0/0x0214e8a8 that call Billboard's setVertex/setTexCoord; D0
  goes to dropped.txt). Open: the statics' order. DQV's .bss has the
  texture coordinates as LeftTop, RightTop, RightBottom, LeftBottom
  (0x0216eeb0..), the vertices RightTop, RightBottom, LeftTop, LeftBottom,
  .data s_scale before its 1.0f literal, and the initializer builds
  s_texCoord before s_scale. Five texcoord declaration orders give the .bss
  but none also gives the .data order, and tools/heap_order.py's model
  does not reproduce our own compile of this file. Source and header diff:
  scratch/o1/park/ in the ov001 worktree (not committed).
- TownPartyDraw (0x02142728-0x02143508, all C): `#pragma ipa file` (only
  the .data order showed it: the 0.01f literal before the path string).
  Three of its functions are reached only from main's tables, whose
  relocations dsd left ambiguous (overlays(0,1)): pin them to overlay(1)
  in main's relocs.txt or our linker strips the functions. A spill-slot
  order difference went away with `g_MemberStore[no]` written twice
  instead of a MemberStore* local.
- TownCamera (0x0213edb8-0x021407ec, all C): the .data shorts DQV keeps
  around cameraFov/cameraDirOffset are the literal temporaries of
  Vector3<short>(const short&, ...) constructors (default_angle(-8556, 0,
  0) and DQIV's unused `angle(0, 0, 0)` in resetCameraMove): each literal
  bound to a const reference becomes a 2-byte .data object that takes part
  in the size sort, so the unused local must stay for DQV's order. A
  stack-slot difference in a temp-heavy function (unkfunc_dqv_021404c0)
  went away with the ternary inline in the expression instead of an int
  local, and a named Fix32 for the first length().
- GlobalDQ4 (main 0x020516b4-0x020518e8, src/main/global/GlobalDQ4.cpp,
  done 2026-10-28): DQV's hook is 12 bytes (vtable, part change and frame
  functions) and the task-end function a 4-byte static of its own, so
  the .bss is the size order 4, 12, 12 (g_GlobalDQ4's destructor
  record), 0x80; the part bound is checked with >= 24.
- DQV layouts found on the way: FldStage 0x8C0 long (FLDObject 8 bytes
  longer before clipping, render pointer at 0xC), FldCollision 0x2A0
  (22 surface types, a filter object), COLL_POLY's surface id an int at
  0x44, CommonParam's checkMsg at 0x10, encountMapUid_ in DqvTownState
  (0x020D4678), item flags in dq5ds_item_list.dat (ItemList).
- Session 3 (2026-10-29, branch ov001-3): TownModelDraw, TownObjectDraw
  (DQV's copy of it), TownFurnitureManager, TownImageMap and DQV's world
  image map, the riseup files (Base, Icon, Medal, Sprite, ScriptMove,
  BillboardItemResource, Storage, Manager and DQV's 3D effect and icon
  cell), the specialty marks, parts 19 and 20, the church trigger. What
  cost time:
  - Literal temporaries again: `modelIdx3d_.set(0, 0, 0)` (Vector3<short>
    by const reference) makes three 2-byte .data objects per call; they
    sort before the file's Fix32 statics.
  - Inline virtuals from a header come out at the end of the file in
    declaration order without `#pragma ipa file`, and in the reverse of
    it with the pragma (DqvTownRiseup02129858's getType/getResorceType).
  - port_tu cannot place an .init whose statics only the initializer
    refers to (a .bss that no code reaches first): "its .init not found".
    Place .init/.ctor/.bss by hand (the .ctor entry is the .p__sinit_
    word), keep a symbol at the start of the .bss and run fix_relocs over
    it. tools/object_order.py predicted the statics' order right
    (DqvTownRiseup02129858: BillboardItem's four vertices and s_vertex,
    order LB RB RT LT only with ipa file).
  - A base class destructor that DQV keeps as D2 (TownRiseupBase): our
    derived destructor calls D2, so DQV's symbol is renamed D2 and D1 goes
    to dropped.txt; a class whose only constructor call is a singleton's
    keeps C1 (DqvTownUnk021296d0: C2 to dropped.txt).
  - Range checks: `x == 1 || x == 2 || x == 3` on an unsigned char gives
    DQV's `(u8)(x + 0xff) <= 2`; `x >= 1 && x <= 3` and a switch do not.
  - Partly unfolded member offsets (`this+0x24`, then `+8`, then `+4`)
    come from an inlined member function (BillboardTexCoord::set), not
    from the same assignments written in the caller.
  - Single-pass `for` loops over one-element arrays stay loops only with
    `#pragma opt_removeemptyloops off` (TownRiseupStorage, as in DQIV).
  - Overlay references dsd left ambiguous (overlays(18,19)) to objects of
    ov019 (gMaterielMenu_SlotEnter, ChurchMessageData::s_file): pin them
    to overlay(19) in ov001's relocs.txt.
  - (2026-10-29) A constant compared each pass after a discarded
    `getSingleton()` call (bl, then `cmp r4, #0x20`) is an inline getter
    (`getSingleton()->getCharacterMax()`): `obj->STATIC_CONST` loads the
    constant from memory, an enum member drops the call.
  - mwcc evaluates an out-of-line call's object first, but an inline
    member function's arguments before its object: a field read before
    `getSingleton()` points at an inline helper (setMaskAlpha).
  - `a == b` with a call on each side: mwcc calls the inline record getter
    first whatever the order; locals (`int surface = ...; Rec* rec = ...`)
    give DQV's order.
  - Dynamically initialized file statics: `const` ones go to .data next to
    their float temporaries, non-const ones to .bss; a `const` scalar is
    also hoisted out of loops (DQV reloads it each pass if it is not const).
  - With `#pragma ipa file` a function-local static's guard, destructor
    record and object are created first when the function is defined
    before the file statics (DqvTownUnk02152b9c: statics after
    getSingleton gave DQV's .data order; object_order.py predicts it).
  - A temporary passed to `operator=` and a by-value `lengthsq()` result
    get stack slots by naming: name the one DQV keeps higher.
  - Two .cpp files for one class: an inline virtual (ARM) emitted mid-range
    marks the end of the first (TownPlayerManager::getPartyCount at
    0x0212DBF8 splits the booby traps).
  - A switch's jump table covers DQV's case list: an empty `case 2: break;`
    is needed when states 0 and 2 do nothing.
  - Without `#pragma ipa file` a file's vtables come out in the reverse of
    their classes' order in the header (DqvTownTriggers.hpp lists the
    triggers backwards for DqvTownTriggers1.cpp); with it they are
    heap-sorted, which no order turns into DQV's for 13 equal vtables.
  - An ARM 8-byte `return 1` between Thumb functions is a member defined in
    the .cpp with `ARM` (two town triggers' isEnd), not an inline.
  - A file-static object constructed by a twin-ctor class shows which
    twin DQV kept: the static calls C1, so TownShopListMap's C2 goes to
    dropped.txt (both linked shifted every later section by 0x38).
  - SoundManager::stopSe0 is (int, int) in DQV: callers set r1 = 0.
  - A command file's vtables (each its own .data section) take part in the
    `#pragma ipa file` heap sort with the .bss objects: our TownCommand_0212c630
    compile is exactly the model with defaultSpeed, the record/object pairs in
    definition order, the function-local statics at the function's
    definition (their @ numbers come after the records'), firstFlag, then 25
    vtables (ScriptCommand's too). The record names' @ numbers give their
    creation order, which names a compiled file's .bss for a search.
  - Part 3's file (DqvTownPart0212d8bc.cpp): with TownSystem.hpp included
    before DqvTownTriggers.hpp the part's vtable lands after the triggers'
    (the reverse rule counts the include order).
  - With `#pragma ipa file` equal-size vtables come out in a fixed
    permutation of their classes' declaration order: compile three or four
    probe orders, read the permutation off the object's .data sections, and
    solve for the order DQV needs (part 1's eight triggers: P = 0 2 1 4 5 6
    7 3). object_order.py's model did not predict it here.
  - A file's sort counts only its own objects: action 19's rails file ends
    with a trigger (0x0212BFA0) whose vtable comes before the wipe-out
    trigger's, but with both in one file the wipe-out check's four .rodata
    templates sort wrong; alone they fit (DqvTownTrigger0212c004.cpp).
  - Action 19 (DqvTownAction19.cpp) needs `#pragma ipa file` for its six
    Fix32 statics (the vtable joins their sort and puts the unused last one
    first) and `#pragma thumb on` before TownPlayerManager.hpp: the inline
    virtuals it emits (unkVirtual_1c/20, weak) take the mode where they are
    defined. Several of its record and cart accesses go through inline
    getters (the rails' getRecord, the cart's setPos/setRotY/setMapNo):
    their arguments are evaluated before the object, which spelled out
    in place they are not.

### Battle overlay (ov000) notes

DQV's battle code is ov000 (DQIV's ov003). `DQ_MODULE=ov000
DQIV_DIR=ref/dqiv/src/ov003 PYTHONPATH=tools python scratch/survey.py
"btl/*.cpp" "status/*.cpp"` ranks DQIV's battle files; `scratch/cp_dqiv.sh
DQIV_SRC DQV_SRC` copies one to its DQV path for `tools/setup_tu.sh`.

- BattleCamera (0x0212b27c): sixteen CameraControls run at once (their
  moves add up) instead of two; camera file names come from a
  LevelDataTable (`BattleCameraFile`, its statics are another file's);
  the main camera is at offset 0, a start-view camera at 0x70. The file
  needs `#pragma thumb on` so its array destructor is Thumb.
- CameraControl is in ov000 too (0x021280b0-, Thumb, DQIV had it in main
  as ARM): constructor 0x021280b0, `isPlaying` (seqPhase_ < maxSeqPhase_)
  is new.
- Status layouts (from DQV's constructors and flag accessors): HaveStatusInfo
  0x42C (battle values and four flag words before haveStatus_, actionDefence_
  at 0x4C, drawCtrlId_ 0x94), PlayerStatus 0x51C, MonsterStatus 0x524
  (mosyasIndex_ 0x514, a monster to draw instead at 0x518). DQV's flag
  bits differ from DQIV's: compare the accessor lists (scratch/hsi/flags.py).
- BattleMonsterMask (0x0212abc4): DQV draws a monster as another one when
  battleFlag_ bit 3 is set; ScreenPosition is switched on and off here.
- BattleExecVictory (0x021375ac-0x02138658) is heavily rewritten (DQV's own
  boss events).
- MonsterParty (0x02129dc8): DQV adds getAliveCount, drops setCtrlId and
  getMonsterStatusWithCtrlId; g_monsterDrawPos and specialItem are not in
  its data. DQV reaches a monster's HaveStatusInfo through the inline
  getHaveStatusInfo() (the address is rebuilt from the monster each time:
  writing `.haveStatusInfo_` lets the compiler keep a second pointer).
- BattleStage, BattleSystem2 (runs a "battle" script; its tables are
  DqvBattleTables, not DQIV's excelParam), BattleSelectTargetParam,
  BattleMessage (UseActionParam has two target arrays in DQV, messages at
  0xC8), BattleMenuFace: matching.
- BattleEffectManager (0x0212a784-0x0212aaa0) and BattleEffectStorage
  (0x0212aaa0-0x0212ab44), done 2026-10-29: DQIV's files without `#pragma
  profile on`. The storage holds 12 groups of 0x3F4 bytes (DQIV 0xF24; DQV's
  CommonEffectFlat is 0xD0, CommonEffectCubic 0x314, the headers have them),
  the counter at 0x2F70; the manager: storage 0, resource 0x2F74 (0x870), units
  0x37E4, wait_ 0x40A4, no effectParam_ (unkfunc_dqv_0212a9d8 finds an effect's
  EffectParamData record by id; BattleEffectUnit::setup takes the record's index)
  and no transform_; weapons 0x102 and 0x103 have effects 0x170 and 0x171. A
  main reloc (0x020303dc, a pointer to ov001's TownPartyDraw::setDrawPartyNone)
  was listed against ov000's symbol at 0x02141984 as overlays(0,1): it is
  overlay(1) now. MonsterStatus (0x021292d0-, scratch/MonsterStatus_wip.cpp):
  DQV's CharacterStatus has a sixth virtual between setMosyasChange and
  setMosyasRelease (PlayerStatus's vtable at 0x02093ea8); the one at 0x02129618 is 0x484 bytes.
- HaveBattleStatus (0x0201160c-0x020129cc, src/main/status): laid out by
  scratch/hbs_gen.py (DQV's order, DQIV's C where fmatch says 1.00, DQV's
  instructions for the rest as Thumb asm), then turned into C one function
  at a time (scratch/hbs_swap.py tries scratch/hbs_fn_ADDR.cpp in place of
  the asm and compares bytes; scratch/hbs_keep.py keeps it and names the
  symbols). DQV's layout: no tarot fields, the chosen item at 0x68
  (selectItem_), a new int at 0x94, same size 0xB0. DQV reads monsters' and
  characters' records from data/leveldata (MonsterLevelData,
  CharacterInitData) with two ARM loaders at the file's start, into statics
  that mwcc lays out by name, not by definition order (scratch/hbs_bss.py
  searched the order that gives DQV's). PlayerFlag's constructor is here
  (0x020116b8, for groupControl_). Status numbers differ from DQIV's (51
  statuses: Mahoton 0x1D, FizzleZone 0x29). All of it is C now (the last,
  setActionPatternForMonster, needed its two pattern copies declared in
  DQV's stack order and the table offset stored before the copy, through
  a volatile pointer as in DQIV). The 0x02012948 weighted pick is
  dss::arrayToIndex, its own file.
- Data order: mwcc places a file's initialized tables and its .bss statics
  in an order of its own (by name, it seems), not the source order; search
  the definition order that gives DQV's (TextConvert, HaveBattleStatus).
- A member function in mwcc asm can name its class's statics (`dcd
  monsterData_`); a free asm function cannot (no qualified names in asm).
- scratch/thumb_to_asm.py handles jump tables (halfwords as lsl encodings)
  and the two-operand hi register add.
- scratch/thumb_to_asm.py: `blx rN` (a virtual call) is 2 bytes.
- A new file's functions and statics must all be named in symbols.txt: gap code that
  still calls a `func_` address the new object does not define links to 0
  through a 16-byte Thumb-to-ARM veneer the linker adds after the caller's
  object (the map does not list it; the ROM grows by 0x10). And a vtable
  starts 8 bytes before the address its constructor stores: name it there
  and give the constructor's reloc `add:0x8` (BattleMenuPart).
- ov000, 2026-10-28 (worktree ov000): DQIV's thumb-built battle objects
  (ref/dqiv/build/eur_thumb/src/ov003, ov015) give likeness to DQV's code
  without compiling DQIV's sources against DQV's headers (they no longer
  compile): scratch/survey_thumb.py pairs them. Few files are
  unchanged; most were rewritten, so the work is reading DQV's code.
  - BattleRootTask: the battle's 18 tasks are DqvTasks (start, end, update,
    isEnd: DQIV's PartTask) in a DqvTaskSwitcher (data_ov000_02147848, ids in
    include/ov003/btl/BattleRootTask.hpp). Their vtables are the file's .data
    (0x0213d010-0x0213d1c0); BattleRoot's constructor stores them: its
    relocs use `add:0x8` on the vtable symbols. Statics: DQIV's two first,
    then DQV's two.
  - BattleSelectTarget and BattleSecondCheck (DQIV's ov015) are in ov000.
    An action's target check is a number in ActionData (fool +0x33, human
    +0x34, god +0x35, by the actor's brains 0/1/2), dispatched by
    BattleSecondCheck. BattleSelectTarget needs `#pragma ipa file` (its
    rodata order: the group table, a const local, sorts with the rate
    tables). It constructs BattleSelectTargetParam with C1: DQV's symbol is
    C1 now and C2 is in dropped.txt.
  - Register walls in these files went away when locals were declared at
    first use (C99 style) in DQV's order, not at the top: scratch/tryfn.py
    compiles variants of one function and pairs each. Also seen: a result
    variable (`r = check(); if (r) r = next(); return r;`) where DQV jumps
    to a shared epilogue; `(unsigned int)(x - a) <= 1` for DQV's
    subs/cmp/bhi range test; case order in a switch decides the block order.
  - Open: in four BattleSecondCheck checks DQV loads the status table's
    offset 0x1CC into a callee-saved register once and adds it for each
    StatusChange call; no source form reproduces it (docs/TODO.md).
  - MonsterPartyWithDraw: g_monster (0x0213dbbc) and its sinit are here; the
    first .bss word (0x0213dba0) is the destructor chain record.
    MonsterParty +0x3DC4 is a defeated monster that may join
    (MonsterLevelData +0x20); BattleMonsterDraw2 (setup/cleanup/isCallFriend)
    is in overlay 18.
  - BattleActorManager2 (0x02133f1c-, not decompiled yet): actors are 0x1530
    bytes (20 of them), count at 0x1A7C0; setActorOrder (0x02134378) bubble
    sorts them by agility (+0x1524), action 0x49/0x4A first; its swap
    (0x02134420, 0x914 bytes) is dss::swap<BattleActor2> copying every member.
- ov000, 2026-10-29 (worktree ov000-3): an action's tasks (0x021285e0-0x0212929c)
  are one file each, as in DQIV: DqvActionSound (DQV-only: the action's and a
  target's sound effects from ActionData +0x1E/+0x20/+0x2C/+0x2E, the critical
  hit sound), BeforeMessageTask, ExecActionTask (with DqvActionTask02128b7c, its
  first-target-only subclass), ExecMessageTask (has DQIV's checkCommonExec),
  ResultMessageTask, SpecialMessageTask, AfterMessageTask. Each is a DqvTask
  whose UseActionParam is a static (DQIV: a member); the task list's initialize
  (0x02139e5c) sets them, ExecAction's and ExecMessage's inline. One file each
  shows in the code: every static is loaded at offset 0 (mwcc addresses a file's
  statics from its first one). Their vtables are the files' .data
  (0x0213ce88-0x0213cf30; ExecActionTask.cpp: the subclass's first); BattleActor2's
  constructor (0x021318d0) and BattleActorManager2's (0x02134850) load them with
  add:0x8. Matching notes: `if (call() != 0) { return true; } else { return false; }`
  with the else blocks kept mwcc from folding a bool call into the return
  (BeforeMessageTask::isEnd); a `b` to the function's end that looks like branch
  relaxation was the jump over an else block (the damage branch of
  unkfunc_dqv_02128708 ends without returns); a static copied to a local before a
  call needs DQIV's `mgr = getSingleton(); mgr->unit_[idx]...` statements or mwcc
  reads the static again after the call; DQIV's declarations at the top (`char v;
  int id; int idx;`) fixed SpecialMessageTask::start's r4/r5. BattleEffectManager's
  unit_ is at 0x37E4 (0x118 each, DQIV's BattleEffectUnit size); setupEffect
  (0x0212aa24) is still `func_ov000_0212aa24` because ov018's
  BattleMenu_MonsterJoin.cpp declares it so.
- BattleActorAnimation (ov000 0x02132524-0x02133184, 2026-10-29): DQIV's file without the
  SE functions (DqvActionSound has them), the event battles and the monster change
  set-up; a Mosyas monster animates as the monster it copies (BattleMonster
  unkfunc_dqv_021391dc); the damage number is its own function with two minimum
  heights (.data 0x0213d1c0). Shapes that mattered: `int animate = 1; if (...) animate
  = 0;` for a flag argument; an early-return `if (a || b || c) return;` followed by
  `if (d) { ... }` (not a second return) keeps DQV's two return trampolines; a local
  for a compared field loaded first; the Mosyas copies keep an unused
  `Fix32Vector3 pos` (its three Fix32 copies are in the code).
- BattleActorManager2 (ov000 0x02133f1c-0x02135c74, 2026-10-29): DQIV's file without the
  event battles and rings, plus three DQV functions (status 0x22 actors, the per-turn
  clean-up, the join check). A compiler template that cannot be C yet (dss::swap) is
  parked as an `extern "C" THUMB asm` function named with the template's mangled name
  (mwcc refuses `asm` on a template specialization), after a declared specialization.
  41 main relocs (func_02024120 and others: ov001's town command globals, the colour
  and camera tables) were `overlays(0,1)` against ov000's gap symbol 0x02153c1c; that
  address is now the manager singleton's local guard, so they link as 0: they point at
  ov001's symbols now (`module:overlay(1)`). The one without a symbol (0x02091e74) and
  its two neighbours were false relocs in a number table (0x0208f021, 0x020ef022,
  0x0215f023, ... at 0x02091e40), removed with BattleActorEffect. Check a
  port's .bss start against `overlays(...)` relocs in main's relocs.txt. Matching
  notes: two compares of a value (0x49, 0x4A) are a `switch` (an `||` of `==` gives a
  range check); a pointer to BattleMonsterDraw2 taken before the first monster use
  (`draw = getSingleton(); draw->monsters_[id]...`) and a HaveStatusInfo pointer for
  three flag clears gave DQV's registers; `ctrlIds[12] = { -1 }` is the .rodata copy.
- BattleActor2 (ov000 0x021318d0-0x02132524) and DqvActionRunner (0x02139cc8-0x02139f78,
  .data 0x0213d4dc-0x0213d530), 2026-10-29, all C: DQV runs an action through two
  DqvTaskLists: DqvActionRunnerList (16 DqvActionRunners of 0xFC bytes, each a
  DqvActionTaskList holding the seven message/action tasks) and DqvActionEndList (one
  task). UseActionParam's 0x428 is an empty class with an out-of-line constructor and
  destructor (main 0x0203cec0/0x0203cec4; 0x0203cec0 had been named
  EffectMessageData::unload): empty, so the implicit copy copies nothing; with it
  dss::swap<BattleActor2> (BattleActorManager2) matches as C. DqvTask::isEnd returns
  int (DqvActionRunner returns its flag unconverted). Implicit destructors of the
  member tasks are emitted out of line by our compiler but inlined in DQV: listed in
  dropped.txt. The runner's constructor and destructor are explicit (empty) in
  BattleActor2.cpp, which puts them before BattleActor2's. Twin names: DqvTask's C1/D1
  and DqvTaskList's C1/D1 are now C2/D2 in main (base-object copies called by derived
  inline constructors). The list file's vtables are reached only from BattleActor2.cpp,
  so port_tu left its .data out: added by hand (with `#pragma ipa file` and the end
  list declared first, the vtables come in DQV's order); relocs into them are
  vtable+8.
- AutoAction family (ov000, 2026-10-29): AutoActionParam (0x02135c74-0x02136574, base,
  vptr at 0, 0x16C bytes, with the static GameFlag usedActionFlag_[5] that
  BattleActorManager2 clears and two statics at 0x0216e42c), AutoAction
  (0x02136574-0x021375ac, 0xB63C bytes; the global autoAction is BattleActor2.cpp's, as
  DQIV's battle_actor_exec.cpp had it), AutoActionParamKinds (0x0213b62c-0x0213c7c0: Attack,
  Recovery, a new Assist, Defence; their vtables and the tactics rates in .data
  0x0213d6b0-0x0213d738, the vtables in reverse include order). Shapes that mattered:
  `#pragma thumb on` for the static array's destructor; a zeroed local array is
  `T a[n] = {0}; for (...) a[i] = 0; int count = 0;` with `a[count] = x; count++;`;
  derived classes' empty constructors/destructors are AutoAction.cpp's (C1/D1 kept);
  `isMosyasTarget() != 0` to keep a bool test as `cmp; beq; movs 1/0`.
- AfterActionTask (0x0213b414-0x0213b62c) and DqvActionTask0213c7c0 (0x0213c7c0-0x0213c874):
  BattleActor2's end task and the runner's last task, DqvTasks with the action in a
  static. Their vtables are reached only from BattleActor2.cpp, so their delinks
  entries (.data, .bss) were written by hand, as for DqvActionRunner.
- BattleActorEffect (ov000 0x02133184-0x02133d38, 2026-10-29): DQIV's file with the
  effects from ActionData (unk_1e a player's, unk_20 a monster's, unk_2c a hit sound)
  and MonsterAnimData; an area action with an interval (ActionData 0x3D & 7 == 4,
  EffectParamData interval) starts the player's effect at the first monster result
  (resultEffect_, .bss 0x02153c18, unkfunc_dqv_02133184); Megazaru starts per target
  (unkfunc_dqv_02133b7c, setMegazaruEffect parked: a register swap, docs/TODO.md). Shapes
  that mattered: DQIV's `mgr = getSingleton(); mgr->unit_[i]...` per call; eager locals
  for a record field written into another record; an `if (i >= 0) {...} else {return 0;}`
  for DQV's late return block.
- BattleMonster (ov000 0x02138d64-0x02139424, 2026-10-29, all C): DQIV's
  battle_monster_draw.cpp first half (BattleMonsterDraw2 is in ov018); getAnimData is
  BookMonsterDraw's (ov009) with monster 0xE8's remap, and a two-key overload for a
  Mosyas copy; DQV's palette animations are data/pam/m%03ds.pam / m%03dl.pam
  (unkfunc_dqv_02139358, the C `sprintf`, not dss::sprintf); the ctor zeroes 0xF6C in
  the init list and again in the body. BattleMonsterDraw2+0xB948 is the next file's
  class (empty ctor/dtor 0x02139424/0x02139428, three 0x13E-byte rows of the monster
  layout: count, width, slot[12], monster[12], group[12], short pos[12], cells[256]).
- BattleEffectUnit (ov000 0x0212bd98-0x0212ccec, 2026-10-29): DQIV's file with the
  effect an EffectParamData record index (-1: none) read through
  EffectParamData::get for every field. Layout: no cameraWait_ (no wait for the
  camera's animation), the other counters move up 4 and a flag at 0x114 (0: the
  target sits lower, monster +0xF6C bit 1). Record (0x16 bytes): scale, index,
  frame, homing, sound, camera, camera2 (u16), interval, color, hold, wait (u8),
  two packed bytes. mwcc's lazy loads: a field read into a local is often loaded
  only where it is used (after the next call), where DQV loaded it at once; what
  gave DQV's early load here: an inline taking the value
  (BattleCamera::setHomingRotateTime, like setHomingWaitTime), two locals in a row
  (execute's interval and frame, waitStart's camera and camera2), an `int` local
  of the packed value (`int range = (char)(x & 0xf)`, then `range << 7`). An early
  `if (a || b) return;` shares the function's return trampoline; DQV's waitStart
  had the body inside `if (!a && !b) { ... }`. setCameraAnimation takes unsigned
  shorts (DQV passes the u16 fields without a mask; BattleCamera.cpp still matches).
- MonsterStatus (ov000 0x0212929c-0x02129dc8, 2026-10-29): DQV reads the monster's
  record into a file static (loadMonsterData, Thumb) and decodes packed fields with
  `(char)((x & mask) >> shift)`; a switch whose case 0 is a bare `b` to the end had
  `case 0: value = 0; break;` (the value already 0), `case 0: break;` leaves case 0
  out of the code. eventFlag_ is a dss::Flag (its constructor's store comes first).
  DQV keeps C1 (C2 and D0 in dropped.txt). The sixth CharacterStatus virtual takes
  the party member to copy (`unkfunc_dqv_0200bb30(CharacterStatus*)`, mangled
  `...EPS0_`). The join chances (unkfunc_dqv_02129b08, by the record's +0x20 and a
  kind 0-2) are three rate tables.
- DQV's data table files (src/main/data/*Data.cpp): `python scratch/gen_tables.py
  ADDR...` writes one per load function (load: the archive from
  data_020d3d40, readHeader, allocBuffer, some read the first page too;
  unload: freeBuffer), with delinks and symbol names; scratch/fixsym.py
  adds a symbol where a string runs into the next file's data (a vtable's
  two leading words). 69 done this way (25 with a heap buffer, 44 with a
  static s_storage). mwcc lays a file's statics out by size: define s_arg
  before s_buffer in the static ones to get DQV's buffer-first order, and
  make a storage smaller than the table a byte array (it then goes to a
  second .bss section after the table: ShopIndex1Data). Not done: the ARM
  loader at 0x02030d04 (another shape). MapChurchData's statics follow
  SaveLoad's: DQV's catalogView_ has 3 entries, and getCatalogView's 4th
  view pointer (one past the end) is MapChurchData::s_buffer.
- Finding library files by bytes: scratch/libfind.py [FILTER] compiles
  DQIV-DECOMP's library files as Thumb and pairs their functions with DQV's
  unported ones by size and bytes (scratch/libfind_hits.txt);
  scratch/applyhits.py renames DQV's func_<addr> symbols after the exact
  matches (and the sources that use them); scratch/rename.py OLD=NEW does
  one rename everywhere. Pitfalls met:
  - identical small functions (wrappers) match one address: the names
    can come out swapped; libport.py's KEEP lines show them, rename the
    range in source order then.
  - a DQIV-DECOMP name like func_0207a428 can be DQV's own name for
    another function at that address: it links silently to the wrong
    one (the ROM check catches it): #define it to DQV's name.
  - a ported file's functions nothing calls are dropped by the link
    (they were kept in the gap): list them in force_active.txt, or check
    whether a caller uses a wrong name.
  - a file that refers to another file's data (DQIV-DECOMP's names) can
    pull that file's unreferenced tables in: the image grows; give that
    file its real range (snd_util.c's tables start at 0x0208dfa0).
- Porting DQIV-DECOMP's library files: scratch/libalign.py lists DQIV
  files whose functions line up one for one with DQV's (by the names DQV's
  symbols already share); scratch/libport.py FILE START END copies one as
  Thumb, renames DQV's func_<addr> symbols in the range to DQIV's names
  (and their callers), adds the delinks entry and compares. Then map the
  callees DQV names differently (#define DQIV-name DQV-name at the top),
  give the file its .data/.bss/.rodata (scratch/absorb.py NAME BASE END
  makes one object of a range: inner symbols dropped, relocations to
  base+offset) and build. scratch/declperm.py tries random orders of a
  function's local declarations (register choice).
- DQV's NitroSystem g3d is a newer version than DQIV's: every resource
  lookup checks for NULL (and the dictionary index against numEntry);
  the key-to-address step is an inline function on a u16 cast (so
  `>> 3` stays an `& 0x1fffffff`). g3d_mdl.c, g3d_res_struct.c and
  g3d_binres.c have the safe helpers; reuse them for the other g3d files.
- DQV's NitroSDK asm functions (cpumem.c) have each conditional
  instruction as `bCC a; b b; a: insn; b:` (real branches, no compiler
  version makes that from `strlth`): DQIV's asm is rewritten that way
  mechanically (labels cNa/cNb). Check other SDK asm for the same.
- A global part with no fields of its own: its sinit loads the vtable
  first (`ldr r1, vtable; ldr r0, obj`). A data member flips that order.
  DqvWirelessPart's "member" at +4 is a separate static (mwcc addresses a
  file's statics from the first one, so the code still reads obj+4).
- DQV's NitroSystem fnd heaps (expheap, frameheap, unitheap) take the
  heap's own header first (`exp = &heap->unk_24`, the heap start built
  as `exp + sizeof(header)`), and its bit setters are two statements
  (`attr &= ~mask; attr |= val & mask`). DQV has functions DQIV-DECOMP
  lacks (DestroyExpHeap, ResizeForMBlockExpHeap, SetGroupIDForExpHeap,
  the frame heap's RecordState/FreeByState): written from NitroSystem's
  shape with DQIV-DECOMP's names. Register swaps there went away when a
  declaration lost its initializer (`T* x; ... x = ...;`).
- dsd's "Last symbol ... is not contained within the file's section
  range": DQV's data after the file's part has no symbol of its own (a
  table nothing in code refers to). Add one at the file's end
  (`data_0209c3dc kind:data(any)`). For .bss before a 32-aligned buffer
  the gap is padding: let the file's range run to the next file.
- MD5 (2026-10-25, all C 2026-10-29): `libs/NitroSDK/src/math/math_md5.c`
  closes the gap 0x020720b0-0x0207251c plus its data 0x0209c210-0x0209c3d4
  (pad byte 0x80, the 48-entry round 2..4 word order, the 64 K constants).
  DQIV had no MD5; DQV's MATH_CalcMD5 is `math.c`'s func_0208a920 (one
  call, 0x58-byte context: state 0x10, u64 byte count 0x18, buffer to
  0x58). The three functions parked as `asm` matched once their source
  took DQV's shape (no compiler build changed them: sp1p2 and every other
  2.0, 1.2 and dsi build give the same residue): Update keeps `data`
  unchanged and walks a second pointer `src = (const u8*)data + partLen`
  (one variable advanced in place gets r4 where DQV has r7 for the
  parameter); GetHash masks the 64-bit count (`context->count & 0x3f`: the
  `and` lands in the loaded word's register, a 32-bit cast first puts it
  in the constant's); the transform's step is one expression with the
  loads first, `kk = *k++; xx = *p++; a = ROTL(a + F(b, c, d) + xx + kk,
  s) + b;` (a `+=` sum spills differently and adds `a` last, a plain
  `a = a + ...` keeps the context pointer in r0; the single expression
  with the rotate gives DQV's `a + F` first, the two temporaries its load
  order and stack slots; `x` is the buffer pointer kept on the stack for
  rounds 2..4, `p` the walker of round 1, `*m++` the word-order index).
- Touch calibration (2026-10-25): DQV's ARM9 `tp.c` is split, and
  `libs/NitroSDK/src/spi/tp.c` now covers both parts (0x02078564-0x02078b30).
  After the callback and TP_Init come TP_GetUserInfo, TP_SetCalibrateParam,
  TP_RequestSamplingAsync, TP_GetCalibratedResult, TP_WaitCalibratedResult,
  TP_GetLatestIndexInAuto, TP_CalcCalibrateParam, TP_GetCalibratedPoint and
  TP_WaitBusy. TP_GetUserInfo reads the firmware user settings at 0x027FFC80
  directly (+0x58..+0x63) instead of through OS_GetSystemWork. The divisors
  use DIVCNT 0x04000280, a 32-bit numerator 0x04000290 and a 64-bit
  denominator 0x04000298, and the wait flag at +0x3a is `vu16` (that is what
  makes TP_WaitBusy's `tst`); the scale shifts are 8 (dot) and 2 (origin).
  The x0/y0 expressions cast the shifted result to `s16` (mwcc emits the
  DQV `lsl #9; asr #16`), and the 64-bit multiply must be signed so it calls
  `_ll_mul`, not `_ull_mul`.
- The NitroSDK C files (sp1p2, ipa file) heap-sort their .bss by size in
  definition order, not reversed: `tools/heap_order.py --forward` (checked on
  pm.c with test files, scratch/bsst/run2.py). An unreferenced variable
  leaves the sort (its own section): a variable only an asm fallback uses
  must be named there (`dcd data_02116164-0x28`) or the layout shifts.
  DQV's pm.c has a new variable at +0x14 (an LED level restored when the
  LCD comes on) and a PMIC register write; PM_GoSleepMode also wakes on
  the timer while the tick runs, halts with OS_Halt and waits after
  restoring the screens.
- ITCM (0x01FF8000) is delinked through config/eur/arm9/itcm/delinks.txt:
  mi_dma_itcm.c (Thumb in DQV, ARM in DQIV) and os_irqhandler.c (ARM asm,
  conditional instructions as branch pairs). `DQ_MODULE=itcm` points the
  tools (fpair, dqvdis) at extract/eur/arm9/itcm.bin.
- DQIV-DECOMP files that mix Thumb C with ARM asm (os_spinlock.c): libfind
  and libport need `#pragma thumb off` around each asm function
  (scratch/refx holds patched copies; libfind LF_ROOT=scratch/refx).
- scratch/libport.py renames callers by word, skips files that #define
  the old name and refuses a DQIV name DQV already uses (CLASH: keep the
  address name and #define); check its "updated" lines anyway.
- scratch/odiff.py OBJ FUNC ADDR: differences at equal offsets (when
  idiff's alignment drifts but the sizes agree).
- DQIV-DECOMP's NitroSystem C often differs in shape from NitroSystem's own
  source; when the registers will not settle, write the function as the SDK
  has it (the animation frame clamp reads obj->frame in each branch, the SRT
  value getters keep separate idx/idxSub variables and gotos, the colour
  packers go through a BOOL temporary like GX_PACK_DIFFAMB_PARAM). DQV's
  NitroSystem also has NNS_G3dResDefaultSetup/Release in g3d_util.c and the
  newer anim blend (NULL checks, ratio clamp, default rotation rows; the
  joint blend and its vector helper are ARM).
- scratch/asmfallback.py FILE FUNC ADDR REASON ... wraps C functions in
  NONMATCHING with DQV's asm (prints the data names the asm uses);
  scratch/declclimb.py hill-climbs a function's declaration order by fpair
  halfwords (declperm.py FPAIR="START END" scores the same way).
- mwcc's Thumb assembler wants `ldmia rN!, {...}` even when rN is in the
  list (same encoding); dsd prints branches to unlabelled targets as
  `b #-0xNN` (add the label by hand).
- scratch/gap.py ADDR lists the functions of the undelinked gap around
  ADDR (a ported file's range is then a slice of it); scratch/permlines.py
  tries every order of a few lines of a function.
- scratch/romdiff.py always shows 8 bytes at 0x02000BEC (BuildInfo's
  autoload list start and end): the ROM builder fills them in after the
  link, so only the sha1 check counts.
- Overlays that load at the same address: another overlay's reloc to such an
  address is listed `module:overlays(23,24)`. When a new file covers that
  address in one of them and has no symbol exactly there (inside a string,
  a table or a storage array), the reference links as 0: point the reloc
  at the other overlay (`module:overlay(24)`), which still has a gap
  symbol there (done for ov019's references into ov023, ov030, ov031).
- PartyTalkEnding/Seinen/Sounen/Younen (0x02039a1c-0x02039b8c, src/main/data):
  DQV's party talk tables, one small file each (load, unload; s_file in
  .data, s_buffer, s_arg, s_table in .bss); which archive comes from
  data_020d3d40's word 0xC8-0xCB.
- StageStatus (0x02038ea0-0x020398e0, all C; g_Stage 0xB0 bytes): DQV keeps
  only DQIV's flag word and map names plus the map's number (0x24) and
  battle map numbers (0x28, 0x2C), the backdrop colour (0x54) and three
  values from g_charaData (0xA0-0xA8). setup reads the map's record
  (unkfunc_dqv_020398e0: 4-bit values from byte 4), battle map records
  (unkfunc_dqv_02039948: colour, name, bit 0 at 0x10 = no time of day);
  the time of day is DqvStageFlags::getTimeZone. Code that named
  g_Stage+0x80 (data_020de670) now has relocs to g_Stage with add:0x80:
  a symbol inside a new object's .bss is otherwise linked as 0.
- BattleMenuPart (0x02009060-0x020096a0, all C): DQV's debug battle starts
  at tile 1, has no backdrop call, no chapter/time zone/party count;
  Encount (DQV) has the monsters at 0x1C/0x2C and the tile's data at 0x78
  (Encount::Tile::setup, 0x020353c0; setTileId is inline).
- BattleExecVictory (ov000 0x021375ac-0x02138658, 73 functions; .init
  0x0213ca00, 0x3D4 bytes; 2026-10-29: all functions match in code, the data
  order is open, docs/TODO.md) is parked in scratch/BattleExecVictory_wip.cpp
  (the battle start, status and first attack functions and notes; the dump
  of DQV's code is scratch/bev_dqv.s, its static init scratch/bev_sinit.s).
  DQV: GlobalDQ4 task 5 where DQIV had 13, message ids moved, 0xF6 where
  DQIV named the group 0x136; BattleExecStatus tells sleeping monsters a
  group at a time (fields 0x10 group, 0x14 all-asleep told); no event
  battles (Velorinman, Pissaro, priests); new steps: a battle menu
  (MenuAPI::openBattleMenuOv018) and the monster-joins questions (a yes/no
  flag at data_ov000_0216e6c0+4); the task managers hold their steps as
  members from 0x4C (DQIV used globals) and the static init builds about
  15 of them; BattleActorManager2::winningStatus_ is at 0x1A7F8.
- BattleRoundEnd (ov000 0x02139f78-0x0213b28c, .data 0x0213d530-0x0213d670,
  2026-10-29, all 48 functions C; DQV only, names ours): the end of a round
  (poison damage, the healing of items 0xA0/0x6E/0xE2, the end of Astron) as
  ExecTaskManager2 sets run by ExecTask2s; BattleRound holds the whole set at
  0x218 and builds it inline. The monster's poison step is compiled without
  inlining (`#pragma dont_inline`, like FieldPartyDraw::setup): its helpers
  defined in the file come before it, the header accessors and the compiler's
  MonsterStatus copy constructor (0x8C4 bytes, by-value argument) after it.
  `#pragma thumb on` makes those copies Thumb. The vtables are reached only
  from BattleRound: the .data entry and names were added by hand. Their order
  (one size sort, `#pragma ipa file`) fixed the class order: of all orders
  that keep members declared first, exactly one gives DQV's.
- BattleCallFriend (ov000 0x0213b28c-0x0213b414, .init 0x0213cdd4, .data
  0x0213d670-0x0213d698, .bss 0x0216eb74-0x0216ebd8, 2026-10-29, all C; DQV
  only, names ours): a monster's called friend joins a free group
  (BaseAction's call-friend state at 0x020DF018, functions 0x0203CF68-0x0203CFB8
  named). Its static init builds ExecTaskManager2 inline, so the file has a
  copy of ExecTaskManager2's vtable (all zero, pure virtuals): DQV keeps
  BattleRound's (0x0213d000, now named and weak). With `#pragma ipa file`
  each vtable gets a section of its own and the linker drops our copy; without
  it the copy sits inside the file's .data. Entry written by hand (port_tu
  matched the zero vtable at 0x0213d000). ExecTask2's destructor in main is D2
  now (the manager's destructor calls it).
- BattleRound (ov000 0x0212d978-0x0212df04, .bss 0x02148598, 2026-10-29, all 9
  functions C): DQIV's file reworked. isEnd is a state machine (BattleCallFriend's
  manager, then the turns through DQIV's old isEnd, now isTurnEnd, then the
  round's end set at 0x218 while a counter at 0x02148598 runs); after the last
  turn the actors are picked once more (selectAgain, 0x0212dd00, flag 0x210).
  The constructor and destructor are the compiler's, in BattleRoot's file.
  Named in main: getCallMonsterCount/Status (0x0202196C/78),
  PartyStatus::execOfRoundInCarriage (static, 0x02033F4C),
  BaseActionStatus::execCallFriend_ (0x020A30E0). data_020a30dc: monster 0x6B
  joins the turns.
- BattleRoot (ov000 0x0212ccec-0x0212d978, .init 0x0213c970, .bss
  0x02147820-0x02148598, 2026-10-29, all 31 functions C): DQIV's file reworked,
  `#pragma ipa file` (the .bss is size-sorted, the guard is addressed on its own,
  the compiler's copies come in DQV's order). DQV has no crusing: initialize and
  terminate call setupBattle and cleanupBattle directly; the tasks run on
  g_BattleTaskSwitcher (0x02147848, defined here); store/restore keep a copy of
  the party, three flag sets, the battle record and the encounter; the
  questions main's script commands ask (0x0212d59c-0x0212d638) are BattleRoot
  members (the callers call getSingleton first). BattleRound's constructor
  (0x0212d6a4) is a function of this file called by the static initializer
  (implicit, it is inlined there); it builds the task sets inline
  (ExecTaskManager2 subclasses with ExecTask2 steps; their code and vtables
  0x0213d538-0x0213d690 are the file at 0x02139f78), then the five task
  constructor/destructor pairs and BattleRound's destructor follow. The task
  and task set destructors our compiler emits besides are inline in DQV
  (dropped.txt). 0x0213d000 is ExecTaskManager2's vtable, emitted here (mwcc
  writes 0 for its two pure virtuals). Data order: the three 12-byte
  destructor records (battleRound_'s 0x02147824, the singleton's 0x02147830,
  the switcher's 0x0214783c) only come in DQV's order with one more object
  before battleRound_ (the model of tools/heap_order.py fits all seven test
  builds); an unused 12-byte global stands for it (dropped at link). Main:
  DqvTaskSwitcher keeps C1 (C2 in dropped.txt), BaseAction::eventBattle_
  (0x020df01c) and BaseActionStatus::eventBattle_ (0x020a30e4) named,
  Encount::Tile::unkfunc_dqv_02035430 (Tile 0x0A eventType_, 0x0C
  eventEncount_).
- The town character command file (ov001 0x021314a8-0x02132bc4, .init 0x0214f514,
  .data 0x02150f64-0x02151174, .bss 0x02152efc-0x02153064, 2026-10-29, all 143
  functions C): `src/ov001/Commands/TownCommand_021314a8.cpp`, DQIV's character
  commands gathered from all over its TownCommand.cpp (scratch/ovl/shapematch.py paired
  DQV's functions with DQIV's compiled object by instruction shape, and most bodies
  were DQIV's as they are). 37 free commands, 22 command objects. The 22 classes are
  declared in DQV's order in TownScriptCommand.hpp (vtables, the class-body stubs in
  reverse order, then the 22 destructors); four have no terminate of their own
  (ScriptCommand's), eleven an execute in the file. DQV changes: move_to/move2_to take
  a relative flag (word 4), set_chara_rot takes degrees, action_turn's rotation is
  +1, the party moves ask TownPlayerManager::getPartyCount (virtual), DQIV's z moves
  are line moves along an axis (character_line_move/2, PARAM_PLAYER_LINE_MOVE/2),
  eight directions in set_character_direction, and new commands: ten stage-flag
  places, a talk pair, an extra collision box, motion/scale/map-uid/box-test setters.
  Data order: the .bss came out in DQV's order only once
  __cmd_chara_move_line_to_player kept DQIV's `unk_04` (unused by DQV's code: the
  object is 8 bytes and takes part in the size sort). Parameters a caller passes as a
  raw word are int: TownCharacterBase/Draw/BillboardCharacter::setBoxTestOff,
  unkfunc_dqv_0213a0cc's talk. Loads of a script word before the singleton call need
  the manager's inline wrapper (setMapUid, setMotion, setScale, setBoxTestOff,
  unkfunc_dqv_0213a0cc/a12c, unkVirtual_50). The tremble command moved here from main's
  ScriptCommand.hpp (with its PARAM).
- BattleMonsterDraw2 (ov018 0x02175f74-0x02176484, .init 0x0217695c, .data
  0x02177d30-0x02177d38, .bss 0x021797c0-0x021854e0, 2026-10-29, all 16 functions C):
  `src/ov018/btl/BattleMonsterDraw2.cpp`. DQV places the monsters with ov000's
  BattleMonsterArray (member at 0xB948; enable_ 0xB944): setup() reads the encounter's
  four groups (BattleRoot::setupMonster calls it), x from the array's front or back
  place, the back row (MonsterLevelData flags28 bit 0, kept as bit 1 of
  unk_dqv_f6c) s_backRowHeight (0x40) up, each converted with FX32_CONST's rounding.
  BattleMonster's destructor is emitted here; BattleMonster::isEnable is inline. DQIV's
  `static dss::Fix32 defaultWidth(1.5f)` stays (unused: its float in .data, the Fix32
  made by the static initializer, the first word of the .bss: defined after
  getSingleton so it sorts before the guard). The file's .bss ends at the overlay's end
  (0x021854E0, 8 bytes of padding). Main's and other overlays' references into that
  range marked overlays(18,19) were ov019's menus: the 18 is dropped
  (scratch/ovl/fix_amb18.py) and MenuControl.cpp/MenuAPI.cpp use ov019's names.
- CharaDataLookup (main 0x020387d0-0x02038ea0, .init 0x0208bfbc, 2026-10-29, all 15
  functions C): DQV's lookups in the level data tables as members of g_charaData (none
  uses the object; the constructor and destructor are empty, C2/D2 in dropped.txt): shop
  index, colour correction, furniture, map camera, the vehicles table by chapter, the
  floor list. The vehicles lookups' chapter tests match only as "if (on) goto check;
  continue;": DQV's `beq next; b check` for each case but the last.
- DqvTextHook and DqvUnk020ef2f0 (main 0x0203eb00-0x0203f0ac and 0x0203f0ac-0x0203f1c4,
  2026-10-29, all C): two files, each with its own static initializer (the hook's sets
  its vtable, the other registers data_020ef2f0's empty destructor). The hook
  (data_020ef2e0, `#pragma ipa file` so TextExtractorHook's own vtable drops at the
  link) is macro 0x50000000's: the member store's names with their voice as the macro
  state, the bag's name (0x24E), the message numbers of macros 16-87 (two switches,
  one block per case); `no` is unsigned. data_020ef2f0 is one 0x60-byte object:
  what was data_020ef330 is its member unk_40 (clear() writes both halves through one
  pointer); every user now says data_020ef2f0.unk_40 and the relocations to
  0x020EF330 read `to:0x020ef2f0 add:0x40`. TextAPI::extractText returns the
  extractor's result.
- EndingTheEndPart (ov004 0x021299b4-0x02129ebc, .data 0x0212a320-0x0212a410,
  .bss 0x0212b770-0x0212bbc0, 2026-10-29, all 9 functions C): DQV's own, a
  DemoPart like OpeningStaffPart (`#pragma ipa file`). The pen (pen.dssa)
  writes the letters while end.pam's frames are copied to a colour table;
  pixels of the_/end_ textures whose colour is still 0 are cleared and the
  textures sent to VRAM again each frame. Its D0 is in dropped.txt. The
  function after it is EndHanabiraData::load (src/ov004/EndHanabiraData.cpp,
  dq5ds_endhanabira.dat, archive entry 0xF9): the page goes into a 0xF8-byte
  buffer of the overlay (setBufferSize); its .bss ends at the overlay's end
  (0x0212BCE0).
- TownShipAction2 (ov001 0x02137048-0x02137ae4; .init 0x0214f900, .ctor
  0x02150428, .data 0x02151388-0x021513b0, .bss 0x021532f4-0x02153304) is
  parked in scratch/TownShipAction2_wip.cpp: 8 of its 9 functions match.
  DQV's differences: the ship's map is a number (CommonPartyInfo 0x74
  shipPos_, 0x80 shipDir_, 0x82 shipMapNo_; rideOnType_ at 0x70), getting
  on moves the player 0x1800 ahead unless 0x9C is set, shipMove checks
  damage floors, a script command docks the ship elsewhere
  (setShipLocation, 0x02137a6c), the door action is TownPlayerManager's
  member at 0x2780, no getSingleton here. Left: update's docking angle
  (`idx +/- 0x4000 - shipDirection_`): DQV loads shipDirection_ first and
  computes both sums before the subtractions; DQIV's source (and about 60
  variants: locals, int temps, groupings, helpers) gives other registers.
  Making update asm instead shifts setDirection and startCheck (the file
  is `#pragma ipa file`), so it waits for a C shape that fits.
- Candidates: `python scratch/candidates.py` lists unported regions that
  match a DQIV file (build/compare/matches.tsv; ported files are left out).

Next candidates (2026-10-23 evening):
- Data tables left: BattleCameraFile (ov000 0x02128060; declared in
  BattleCamera.hpp, so gen_tables.py does not edit it), ov027's three (adding ov027's first file
  makes dsd fail to analyse func_ov027_021869bc), ov029/ov032/ov033 (link
  differences at the overlay's end: check the gap objects' .data/.bss
  there), the ARM loader at 0x02030d04 (sprintf'd file name).
- The record finders after StageStatus (0x020398e0 map record by number,
  0x02039948 battle map record, 0x020399a8-0x02039a1c a small struct).
- Script commands: DQIV's TownCommand.cpp (334 functions) is split over
  ov001 0x0212c6d8-, 0x021314a8- and 0x02148e8c-; many commands match
  exactly, but each region needs its file bounds, the command classes and
  the big static init.
- BattleExecVictory and TownShipAction2: see above (parked).
- Library: OS_GetLowEntropyData (0x020888a0) is the SDK routine built as
  Thumb in DQV (DQIV's source is ARM and scheduled differently).
- A global object with a destructor: mwcc puts the destructor's record
  (__register_global_object's 12 bytes) before the object when the object
  is defined after its class's constructor, after it when the object is
  defined first (DqvGameEndCheck). Unused C1/C2 and D1/D2 copies are
  stripped by the link (fpair lists them all).
- PlayerStatus (0x0200b680-0x0200bb34, all C, 2026-10-27): DQV keeps a
  character index beside the party index (0x50a: below 0x10 the index,
  else (index - 0x10) / 3 + 0x10, written as if/else with the >= branch
  first), has no save/load pair (store() calls HaveStatusInfo::store),
  runs all six walk effects on encounter ground only, every fourth step
  (`% 4 == 3`), resets the rings' and shoes' counts when not worn, has a
  fourth floor kind (StageDamage: Barrier, Poison, StageDamageUnk2, None)
  and a walk check the field's damage walk calls on the leader
  (unkfunc_dqv_0200b850: StatusChange::execEndOfBattle). Its destructor is
  not virtual (D0 in dropped.txt); its vtable has CharacterStatus's sixth
  virtual (0x0200bb30) after setMosyasChange. levelup and
  HaveStatus::isLevelup share the "types 1, 2 and 5 grow" bit test: one
  inline HaveStatus::isGrowType (our name). HaveStatusInfo's 0x0200e614
  and 0x0200e748 are addBaseHp and addMp (DQIV's order).
- HaveAction (0x0200d7ec-0x0200dcc8, 2026-10-28): DQV's has 18 actions
  (DQIV 24) and three halfwords after them (index_, charaIndex_, level_),
  learned by level from the level table (HaveStatus::getLevelupInfo's
  battleAction[4] and usuallyAction[4]); the whole object is kept in the
  member store (MemberStore::haveAction_ at 0x78, which was the Unk78 stub).
  Member 1's levels for actions 0x81 and 0x42 are statics the save keeps
  (learnedLevel81_ 0x020a1024, mode_ 0x020a1028, learnedLevel42_
  0x020a102c; ProfileCollect reads them, unkfunc_dqv_0200da4c sets them from
  the save). The statics are defined mode_, learnedLevel81_, learnedLevel42_
  to get DQV's order. setup and store are parked (see docs/TODO.md). The
  ov001 function at 0x02143a58 is not HaveAction::isTownMode (it reads
  another bss word): renamed func_02143a58.
- HaveEquipment (0x0200dcc8-0x0200ded0, all C, 2026-10-28): DQV keeps the
  equipped items in HaveItem; HaveEquipment (0x20 bytes, no vtable, no
  DQ4HaveEquipment) only sums their effects: recalculateStats reads the four
  kinds and seven accessories from haveItem_ (getEquipItem(type, nth)), and
  calcEffect(item, type) leaves out one item (0x04) or counts another in
  place of its type's (0x08), as a preview would. removeItem is empty.
- HaveStatusInfo (0x0200ded0-0x020105d0, all 215 functions C, 2026-10-28):
  written in DQV's order; 126 of them are flag accessors on four words
  (flag_ 0xAC, flag2_ 0xB0, flag3_ 0xB4, battleFlag_ 0xB8) and the static
  globalFlag_, named after DQIV's where the word and bit agree (a getter or
  setter DQIV lacks takes its partner's name), else unkfunc_dqv_<address>.
  The four words are dss::BitFlag<unsigned int> (their constructors zero
  them in member order, between the initializer-list members); globalFlag_
  is a dss::Flag (its 12-byte __sinit is DQV's). DQV's own: the icons
  (getIconIndex, getUnk12, four static helpers on story flags 0xEB, 0xEC,
  0x259), equipment effects by item (0x42, 0x45, 0x71, 0x94, 0x9B, 0x9C,
  0x17, 0x75), dss::clamp instead of getClampValue, the getChange* previews
  through a HaveEquipment copy's 0x08, setDefenceChange's own table,
  setupStatus passing the index as HaveStatus::setup's second argument (as
  DQV does). The StatusChange kinds use DQV's names (StatusChange's
  entry). HaveAction::setup and its 0x0200da78 take DQIV's extra arguments
  (unused), UseItem::isEquipEnable its third (sex, unused). The constructors
  HaveStatusInfo calls are C1 (C2 names would link a second copy).
  scratch/hsi/ has the generator (gen.py, hand.cpp, classify.py).
- StatusChange (0x02012a14-0x02013354, 2026-10-28): DQV has 51 kinds; six
  are kept once for all characters as statics (0x29 fizzle zone, 0x23, 0x2B,
  0x2C, 0x2F, 0x2A time stop) reached through getStatusChangeOne; each
  StatusChangeOne keeps its action (0x04) and a count (0x07) against its turns
  (0x08). print names 27 kinds (Shift-JIS, now the Status enum's names).
  A player's curses 4 and 5 and both poisons go to and from the member store.
  0x02012f48 (named execEndOfBattle before) is a step on the field; DQIV's
  execEndOfBattle (clear all but a few) is 0x02012efc. The statics and the save
  functions are parked (docs/TODO.md). StatusChangeOne's functions (0x020166a4-)
  are named from these calls; HaveBattleStatus's DqvUnk020a10bc was status23_.
- StatusChangeOne (0x020166a4-0x02016ad0, all C, 2026-10-28): DQV's keeps its
  kind (0x06) and action (0x04); the turns, the pattern and when the count
  runs come from the kind's record (dq5ds_action_type.dat) and the messages
  from the kind's and action's, both selected by 0x020164f8 / 0x0201652c into
  data_020a163c (two pointers; that unit is not decompiled). The record's flag
  bits are read as (char)((flags & bit) >> n) (TYPE_BIT, like UseItem's
  JOB_BIT), not bitfields. addTurn has a sixth pattern (0x80 turns: lasts).
  0x02016704 is cleanup (clear).
- DqvStatusChangeRecords (0x020164f8-0x020166a4, all C, 2026-10-28; our file
  name): StatusChangeOne's record selectors into data_020a163c (type_ from
  ActionTypeData, message_ from EffectMessageData: kind and action, else the
  kind's own (action 0), else any of the kind's, else record 0; returns the
  index). ActionTypeRecord and EffectMessageRecord are in LevelData.hpp.
- CharacterStatus (0x02013354-0x0201357c, all C, 2026-10-28): DQIV's less the
  menu flag reads and the multi-damage animations, plus isAttackEnable and
  clearAddDamageAnimation. print and printAction are empty ARM functions at
  the end (printAction first; the vtable at 0x020940ac lists them last). Its
  destructor is not virtual (D0 in dropped.txt).
- PlayerAction, PlayerManager (0x02014150-0x0201426c, all C, 2026-10-29):
  DQIV's files in Thumb. DQV's PlayerManager (0xA4) builds its MoveBase in
  the constructor (`flagMapLink_(0), charaColl_(1)` as initializers: they
  are stored before the member's constructor), keeps a list of 16 map
  objects that can be searched (0x0201420c add, 0x02014244 remove) and only
  `locked_` of the statics. Its vtable has 17 slots: 0-3, 5 and 7-16 pure,
  resetParty inline in the header (ARM, emitted by GameManager.cpp, whose
  range now ends at 0x02014150), unkVirtual_18 empty in the .cpp (the key
  function: the vtable is emitted there). ov005's DqvFieldPlayerManager
  called its two last slots unkvirt_3c/_40; now they override the base's
  unkVirtual_3c/_40. PlayerAction's D1 is in dropped.txt by hand:
  textmap's twin check compares DQV's bytes, and an empty D1 looks like the
  empty virtual after it. Two new files in src/ at once: port one while the
  other waits in scratch/ (an entry-less .cpp is linked and shifts all).
- Encount (0x02023ae0-0x02023f78, all 21 functions C, 2026-10-29): DQIV's
  file, reworked. Encount is 0x198 bytes: DQIV's EncountParam,
  FormationIdManager and SpecialParty are gone; the tile's record is a
  member (Encount::Tile at 0x78, 0xFC: level 0x02, the count down's rate
  0x04, a join flag 0x08, the battle music 0x14, the brewed group at
  0xE4/0xEC), a map/block lookup at 0x174 (DqvUnk02036bbc) and the
  thinning at 0x17C. Header members that other files used under offset
  names are now named (unk_7a: tile_.level_, formationIdMng_.unk_04:
  tile_.unk_08, +0x8C: tile_.music_). isEncounted/isEncountedNext return
  int (a bool return changes ov005's caller). Two tile-id tests are two
  `if`s (`== 0 || == -1` gives a range check), and exec tests enable_
  twice. `#pragma ipa file` puts the two 16-byte initializer templates in
  DQV's order (setMonsterCountName's first). The 0x02023aa4-0x02023ae0
  functions before it are another class (an empty singleton whose four
  empty functions the ARM code at 0x02008f90 calls).
- ScriptSystem (0x02026988-0x02026b3c) and AutoBattleTest
  (0x02026b3c-0x02026ffc), all C, 2026-10-29: DQIV's files in Thumb.
  ScriptSystem's getSingleton was named as a free function
  (unkfunc_dqv_020269c0); it is the member again and its callers use it.
  DQV's initialize(chapter, name) builds data/script/<name>.bin (the map's
  name when NULL) and does nothing while enable_ (0x1F5C0) is 0.
  AutoBattleTest is 0x6C (a field at 0x04, a fixed monster group at
  0x4C/0x5C); its tactics block tests command_ in both branches (DQV's
  own slip). PartyStatus's no-damage statics live at 0x02033138 in DQV
  (named here: setNoDamageEnable, setNoDamageEnableForMonster,
  noDamageEnableForMonster_ at 0x020d4738).
- ScriptCommand3 (0x02023f78-0x02024104) and ScriptCommand
  (0x02024104-0x02026988), all C, 2026-10-29: DQIV's ScriptCommand3.cpp
  (exec, StartFunction, the script object tables) and ScriptCommand.cpp
  (checkCommandType, CommandFunction) plus DQIV CommonCommand.cpp's fades,
  music commands and cmd_is_trigger_forward. Two files: one `ipa file`
  sort over both would put the 192-byte tables after the command objects.
  - ScriptCommand's inline execute/terminate are DQV's Thumb copies at
    0x02023fe4/fe8: ScriptCommand3.cpp includes CommonCommand.hpp under
    `#pragma thumb on`, and `#pragma ipa file` emits them execute first
    (without it terminate comes first). Making them out of line breaks
    ov001/ov005: their files create ScriptCommand's vtable as a data object
    that takes part in their statics' sort. dropped.txt no longer lists them.
  - CommandFunction (0x2424 bytes, 0x1BC commands) was generated from the
    bytes (scratch/ma/sw2.py decodes the jump table and each body's callee,
    gen_switch.py/gen_sc.py write the C): mwcc lays the case bodies out in
    source order, so the cases are listed in DQV's body order. Case 0x3C
    falls through to 0x3D only after its command ran (an early `break` when
    checkCommandType fails). Its callees in main below 0x02030000 that DQV
    alone has are named cmd_dqv_<address> (CommonCommand.hpp); callees not
    decompiled yet elsewhere are extern "C" func_ placeholders, and command
    objects whose classes are not decompiled yet are declared with a
    placeholder class (DqvUnknownCommand: the switch only calls
    ScriptCommand::exec on them). relocs.txt has no relocations for
    0x02025e00-0x02026500 (dsd stopped there); the decoder reads the bytes.
  - DQV's TOWN_CHARACTER has no explicit constructor (dss::Flag clears the
    flag once); DqvTownUnk0216bbfc is a ScriptCommand (now in
    TownScriptCommand.hpp); ov001's unkfunc_dqv_0214aad8 takes no
    parameter (the switch passes none); __cmd_play_music lost preMusicNo_.
- DqvPartyCommand (0x0202b8b0-0x0202c198, 2026-10-29; one park): DQV's party
  script commands (members join, leave for the bar or the keeper, reorder,
  text macros by member). The command files after ScriptCommand.cpp are two
  files, not one: the .rodata templates sort as two groups (this file's
  0x0208d9e4-0x0208da64, DqvMessageCommand's after). Shapes: `int x[4] =
  {-1};` then a fill loop is DQV's template-then-loop; `list[n] = i; n++;`
  walks a pointer, `list[n++] = i` indexes; a call's argument read after the
  call needs the call first (`unsigned int count = getCount(); index = player
  - 1;`); `count - equipped` in the loop condition (not a local). The icon
  passed to PartyStatus::unkfunc_dqv_0200bbf0 is not truncated by caller or
  callee: it and HaveStatus::setIconIndex take `int` (symbols renamed).
- DqvMessageCommand (0x0202c198-0x0202d1ac, all 76 functions C, 2026-10-29):
  DQV's message and menu commands; DQIV's cmd_message1/cmd_message2 are
  command classes here, with wait-for-the-window variants, and twelve command
  objects (.bss 0x020c3bcc-0x020c3cd0, .init __sinit_0208b9b0). The classes
  are declared in include/main/Commands/DqvScriptCommand.hpp in definition
  order (__cmd_menu_yes_no, __cmd_message_with_sound and
  __cmd_message1_self_closing moved there from ScriptCommand.hpp and
  CommonScriptCommand.hpp): with them declared earlier the 0x18-byte vtables
  sort in another order. The file is included under `#pragma thumb on`: the
  empty inline execute/terminate are Thumb. __cmd_dqv_0202c8bc's object is
  0x10 bytes (two unused ints), which the .bss sort needs. A charaIndex_
  compared `> 0xf` signed (ble) is `int chara = ...;` first; a string
  argument loaded before `this` is a `char* name` local.
- DqvMemberCommand (0x0202d1ac-0x0202e13c, 28 functions, 27 C, one park,
  2026-10-29): DQV's commands on the party's members (who walks, who rides
  in the wagon, kinds, states, stats, the bar). Only .rodata (four
  initializer templates, 0x0208da94-0x0208dae4). The file ends where DQIV's
  CommonCommand.cpp starts (cmd_get_flag, 0x0202e13c): the .rodata after it
  (0x0208dae4, CommonCommand's 16-byte template) follows a 32-byte one, which
  one `ipa file` sort cannot give, so two files. Shapes: a list filled
  through a pointer (`*out++ = i`) whose pointer is set in the `for` with
  the counter (`for (k = 0, out = order; ...)`) to get DQV's store order.
- CommonCommand (0x0202e13c-0x0202f910, all 90 functions C, 2026-10-29): DQIV's
  CommonCommand.cpp (it starts with cmd_get_flag in both) rewritten: flags, the
  player's lock, items, gold, coins, counters, the casino, the sugoroku board,
  the ending, kept monsters. Five command objects (.bss 0x020c3cd0-0x020c3d30,
  .init __sinit_0208bb3c); the file ends with their empty inline virtuals and
  destructors (0x0202f8f0-0x0202f90c), and 0x0202f910 starts the next file.
  Layout: its classes are declared in DqvScriptCommand.hpp in the order
  __cmd_dqv_0202f0f8, __cmd_key_wait_type_b (moved from
  CommonScriptCommand.hpp), __cmd_dqv_0202f2b4, __cmd_dqv_0202f5cc,
  __cmd_dqv_0202f774: vtables are created in reverse declaration order, which
  gives DQV's .data order and DQV's order of the inline execute/terminate
  (tools/object_order.py modelled the whole file: .bss, the six float
  temporaries of the sleep offsets, the vtables). The weak
  TownPlayerManager::unkVirtual_14 (0x0202f1f0) is main's copy, though
  dropped.txt lists it for ov001: tools/textmap.py now keeps a dropped
  function where DQV has it at that very place. Shapes: `int mp = getMp() -
  8;` before `clamp`; `int rest = param[2]; ... rest -= given;`; a `case 1:
  type = 0;` that only resets is DQV's own jump target; a member's equipment
  through `HaveEquipment* equip`; a MemberStore through a pointer.
- BaseActionStatus (0x0201eb88-0x020212e0, 60 functions, 59 C, one park,
  2026-10-29): DQIV's file rewritten. DQV splits DQIV's actionTypeNone into
  many small actionType functions (the seeds, curses, calling friends, the
  status ones, each with its own "already" message flag) that main's action
  code at 0x02043cxx calls; damage and Mosyas take the actor too. 20 statics
  (.bss 0x020a30a4-0x020a30f4, DQIV had 13), addressed from the section base:
  DQIV's 13 in DQIV's declaration order land where DQV uses them
  (actionIndex_ +8, execCallFriend_ +0x3c, flag_ +0x48), the 7 DQV ones in
  creation order after them (tools/object_order.py: the four 16-byte
  templates join the sort). Which name sits where follows the code (the
  message flags by their status; 0x020a30dc is the King Slime flag
  BattleRound reads, set by action 0x9E). eventBattle_ (+0x40, set by ov000's
  BattleRoot) is read by nothing left in the file: DQV's reader was removed by
  its linker, so `BaseActionStatus_dqvRemoved` reads it (in dropped.txt) or the
  compiler leaves it out of the order. While writing a file with base-addressed
  statics, a temporary function that touches every static (and stand-ins for
  the templates of functions not written yet) keeps the offsets right. Named
  in main for it: ActionExec's execRula/execRiremito/execImpas/execLanaruta,
  initCallMonster, callDifferentMonster and two DQV ones (0x020218ac/e0).
- PartyTalk (0x02016ad0-0x02018274, all 23 functions C, 2026-10-29): DQIV's
  PartyTalk.cpp rewritten (6 KB against DQIV's 0x294 bytes). DQV picks the
  party's line from the period's table (dq5ds_partytalk_younen/seinen/sounen/
  ending.dat, the map's records found through the matching *_index.dat):
  each record has conditions (30 kinds: flags, items, members walking, the
  last exit, the museum, joke names), a priority, flags it sets, and digits
  that give the message counts, yes/no lines and the speakers' voices; with
  no line a kept monster talks (dq5ds_partytalk_monster.dat). The singleton
  (.bss 0x020a1644, 0x127c bytes) and both record layouts are in
  include/main/cmn/PartyTalk.hpp; PARTY_TALK_MESSAGE's three counts are an
  array (ov019's TownMenu_PARTY_TALK uses counts[0..2]) since DQV clears them
  in a loop (an inline clear()). Shapes: a compare written `int r = rand(n +
  1); if (r == n)` gives DQV's `cmp r0, r1` where `rand(...) == n` and
  `n == rand(...)` both give `cmp r1, r0`; locals declared later get lower
  stack slots (the uninitialised UTF-8 buffers first, then the Shift-JIS
  names); case bodies in DQV's source order (2, 1, 0) for its compare chain.
- DqvActionExecute (0x0201dc54-0x0201eb88, 12 functions, 11 C, one park,
  2026-10-29): DQIV's BaseAction::exec, execMainRoot, execMain and
  execAfter as free functions over file statics (s_param, s_actionIndex,
  s_execute, s_result, s_resultFlag, s_done; .bss 0x020a308c-0x020a30a4,
  declared in the order the 6-object sort needs), plus the steps ov000's
  battle tasks call one at a time (ExecActionTask, SpecialMessageTask,
  ResultMessageTask, ExecMessageTask, AfterMessageTask, DqvActionRunner,
  now calling them by name; declarations in DqvActionExecute.hpp). The
  checks are DqvActionCheck.cpp's. 0x020de724 is a variable of its own
  (status::messageParam_, BaseActionMessage.cpp defines it after its first
  function so it still follows messageData_): this file loads its address
  directly, which a member of messageData_ cannot give.
- Status (0x0200a5e4-0x0200b4b0, all 10 functions C, 2026-10-29): DQIV's
  Status.cpp. Its initialize is unkfunc_dqv_0200a5e4 (DQV clears more:
  the stage flags, the menu background state, the counters, the museum).
  setEventParty builds an event's party from dq5ds_event_list.dat (records
  of one event in a row, mapNo_ 0 for the next member), the bag from the
  dq5ds_fukuro_*.dat tables (unkfunc_dqv_0200ab8c, abe8, acc0), the flags
  from dq5ds_event_flag.dat (setEventFlag); unkfunc_dqv_0200b11c gives the
  grown-up member for the later periods. Record layouts in
  main/data/LevelData.hpp (EventListRecord, EventFlagRecord, FukuroRecord).
  Spelling: the second member loop reads the member into the int first,
  then calls b11c on it (one register copy otherwise).
- GameApplication (0x0200861c-0x02008f30, all 18 functions C, ARM,
  2026-10-29): DQIV's file. DQV's vf00 sets the language from the ROM's
  region and the owner's setting, gives SoundManager its sound data,
  memory and volume table (s_volumeTable) and passes the monster file
  table (s_linkList) to func_02058098; vf08 is empty (no build date
  printed); vf0c registers DQV's parts (its ids differ from DQIV's) and a
  part change hook (unkfunc_dqv_02008e54); the bag's name is set by
  language. Build date strings: Oct 24 2008, 21:44:36. Layout: the two
  tables are declared before the globals so the two destructor records
  sort as DQV's (tools/object_order.py). The D0 destructor is in
  dropped.txt, the DssApplication vtable in force_active.txt (no
  DssApplication constructor is linked). port_tu now looks for a .ctor
  entry only inside .ctor (runtime code holds the .init's start address
  too).
- BattleWindowSystem (0x02023aa4-0x02023ade, all 6 functions C,
  2026-10-29): DQIV's ov003 file, unchanged, in DQV's main (all empty).
- BattlePart (0x02008f30-0x02009060, all 6 functions C, ARM, 2026-10-29):
  DQIV's file; the battle overlay is ov000 (its empty entry at 0x0212bae4
  is unkfunc_dqv_ov000_0212bae4; main's call to it pinned to overlay(0)), no second
  overlay, plus unkfunc_dqv_02018e6c(2) and the 0x0216f200 entry.
  g_BattlePart is 0x0209cf50 (GameApplication registers it as part 5).
- DqvGameStart (0x0201357c-0x02014104, 26 functions, 25 C, one park,
  2026-10-29): DQIV's cmn::ExtraMapLink (data_020a10f8, 0x31C bytes):
  map numbers for map names (link records 0x24 long, ten of them; rect
  links 0x34), setup fills only eight exits that loop back
  (unkfunc_dqv_02014090 takes them; DQV's link table is filled from main
  0x0202F910 on), setRuraLink by g_charaData and VehiclesData (symbol_ at
  0x08), setRanaLink by part. The world map player manager's getPosition
  (main 0x02014034) sits where DQIV's file defined FieldPlayerManager's.
  0x020A13F8 (ruraFlag_) keeps its name for ov001/ov005 through
  aliases.txt. Names stay unkfunc_dqv_* (DQIV's in the header comments);
  setLinkData now takes map numbers as ints (symbol renamed).
- ActionExec (0x020212e0-0x02021b4a, all 24 functions C, 2026-10-29):
  DQIV's file with DQV's weapon checks at the start (unkfunc_dqv_020212e0,
  02021348, 0202142c, 02021498; ov000's battle AI calls them), a damage
  without the random part (unkfunc_dqv_0202163c), damage in hundredths,
  the flags read through HaveStatusInfo, the parts by DQV's numbers, the
  called monster's HP at 76-100%, no parupunte or Mosyas. The
  dss::getRandomVariation at 0x0202176c is part of it (where DQIV's file
  had status::getRandomVariation): src/main/dss/getRandomVariation.cpp is
  gone. StageStatus::isEncount returns int: unkfunc_dqv_020218e0 turns its
  result into 0 or 1 with a call, which a bool return would let the
  compiler skip (the rest of the ROM is unchanged by it).
- DqvPartyLinkCommand (0x0202f910-0x0203092c, 45 functions, 43 C, two
  parks, 2026-10-29): DQV's script commands after CommonCommand: members
  in and out of the party and the carriage, their order (reorder with an
  `int order[4] = { -1 }` template), spells, equipment
  (unkfunc_dqv_0202feec), looks and shadows; the vehicles' places; the
  DqvGameStart links and map changes a script sets; the ending petals;
  DQIV's cmd_is_doorway and cmd_field_symbol_disp. ScriptCommand.cpp calls
  them by name now. .rodata 0x0208daf4: a `const int size = 0x200` local
  and the two templates share one section, so the link keeps the
  unreferenced 0x200. The inline virtuals it calls (TownPlayerManager's
  unkVirtual_18, _28, _24, DqvPartyActionBase::setMemberDirIdx) come out
  after their first caller. Spelling: DQV reads parameters before the
  singleton calls in cmd_dqv_02030158 (`#pragma opt_propagation off`,
  pose then member) and 020308e8 (locals); `out++` as its own statement
  in 0202fafc; the bag item read into a local in 0202feec.
- DqvBattleCommand and DqvBattleEndFlag (0x02034aac-0x02034f7c, 33
  functions, and 0x02034f7c-0x02035034, 3 functions; all C, Thumb,
  2026-10-30): DQV's battle script commands, two files (each has its own
  .init and .ctor entry). The commands: a battle by script whose end sets
  up to two flags (data_020d4950, DqvBattleEndFlag: the victory's flag set
  on a victory and cleared on a defeat, the defeat's the other way round;
  BattleActorManager2 runs execute at the battle's end), encounters on and
  off (DQIV's cmd_set_encount_disable and cmd_set_encount_stage_disable),
  the battle's turn and round checks, its end, the party's order (an
  `int order[4] = {-1, -1, -1, -1}` template, .rodata 0x0208dc68), members
  and monsters in battle, and three command objects (battle message, an
  eight-part message, an effect on a monster) at data_020d491c/4920/4924.
  `#pragma ipa file` gives DQV's .bss and vtable order; the in-class
  terminate and the implicit destructors come out at the end of the file in
  DQV's order by themselves. Spelling: isEnd tests the bool
  `isEndMessageSend() != 0` with an else (the plain `if (x) return 1;
  return 0;` became a tail call); cmd_dqv_02034d08 reads param[1] into a
  local before the call.
- BookPart (0x0203f324-0x0203f3f4, all 6 functions C, Thumb, 2026-10-30):
  DQIV's file with DQV's overlays (9 for the book, 19), DqvGlobal's fade,
  as CasinoPart. Overlay 9's entry 0x02128060 is BookSystem::onOverlayLoad
  (ov009 symbols); GameApplication registers g_BookPart by name now.
- DqvEquipEffect (0x0203f3f4-0x0203f840, 3 functions, 2 C, one park,
  2026-10-30): DQV's equipment and item effects in battle, out of DQIV's
  BaseAction (checkItemForceE, checkItemOther): the instant-kill weapons (0x33,
  0x40), equipment that takes a spell's MP (0x5C) or hits back (0x66), a
  weapon that hurts its user (0x18), and
  item 0xBB, which saves its holder once and is used up. DqvActionExecute and
  BaseActionStatus call them by name (DqvEquipEffect.hpp).
- DqvFloorTour (0x02036460-0x020368d0, all 12 functions C, Thumb,
  2026-10-30): the DqvPhaseTask at data_020d8800, a debug tour of every floor
  in the floor list at each time of day and kind, which measures each with
  DqvDrawStats and prints the worst at the end. Spelling: the floor list's
  count first in its compares; the bit switches set a local and break;
  isSkipped tests two neighbouring numbers with `==` (mwcc merges the pair into
  one range check), longer runs with `>=` and `<=`.
- EncountLookup (0x02036bbc-0x02036d94, all 12 functions C, Thumb,
  2026-10-30): Encount's tile lookup (DqvUnk02036bbc): a map's tile from its
  EncountLayoutData record (EncountLayoutRecord, falling back to the kind
  before), the world map's from data_020d3d40's grids. DQV's pool words point
  at ov005's grid widths themselves (fieldGridSize + 4, read at offset 0),
  so main reads them as ints: aliases.txt names them fieldGridWidth*.
- Static inits of finished files (2026-10-30): g_Application (Application.cpp),
  g_Game (GameStatus.cpp), the unused DqvTaskSwitcher (DqvTask.cpp),
  data_020d3d40 (DqvBattleTables.cpp, its DataObject a member: DQV's
  constructor stores no vtable), the menus (MenuInstances.cpp) and the
  ScreenEffectManager data_020c33b4 (ScreenEffectManager.cpp) are defined in the
  files their .init and .bss sit in. The screen effects' files now own their
  vtables; ScreenEffectTravelDoor.hpp declares TravelDoor first (a file's
  vtables come out in the reverse of class declaration order).
- DqvSugorokuState (0x0203828c-0x02038768, all 18 functions C, Thumb,
  2026-10-30): the sugoroku board's state data_020dc07c (DqvUnk020dc07c, one
  0x2348-byte object): 160 squares, the walk (route_ by step, history_ newest
  first, now_ a copy of the square stood on), four marked squares, where the
  board was left. DqvSugorokuSquare has DQV's layout (next_[3] at 0x10, prev_[3]
  at 0x1C, as DqvNode.cpp's loops show) and DqvNode.cpp's four functions are
  its own; ov028's back_[0]/back_[1]/unk_20/unk_24 are next_[2]/prev_[0]/
  prev_[1]/prev_[2]. dsd's names inside the object (data_020de0fc, 020de27c,
  020de2fc, ...) stay as aliases (aliases.txt). Spelling: addSquare's
  parameters are unsigned short (DQV loads the stack ones with ldrh); the pos
  goes through the square's getPos(); push and pop read the mark's id into a
  local before comparing.
- ov028 parks again (2026-10-30, after DqvSugorokuState): code that reads and
  writes the sugoroku state through data_020dc07c's members (one object) gets DQV's
  store order and address registers where dsd's separate pieces (data_020de2f8,
  data_020de364, ...) did not: four parks matched that way, one more with the record's
  getPoints(). A function whose returns all branch to one far exit: keep the first
  test an early return and make the second enclose the rest.
- ov003 SlimeRace parks, second look (2026-10-30): the two animation frame
  drawers (02129158, 02129318) match with the loop testing `f->count` through the
  frame pointer DQV keeps on the stack and the cell declared in the loop (the
  extra 8 bytes were the frames base reloaded). 0212b1a0 went 182 -> 22 halfwords
  (DQV reads the leading slime's stretch before z's start value and loads z once
  after picking the slime). 11 parks stay, each noted by its block.
- DqvDrawStats (0x02045eec-0x02046388, all 16 functions C, Thumb,
  2026-10-29): a DQV debug record of the worst draw ticks and the least
  free heap and VRAM, per map (six tables of 16 DqvMapValue); its prints
  are gone, only the map names are still looked up. Its owner is
  undecompiled main code at 0x02036460 on. FldStage::getDrawTick is
  static (it returns a file static; DQV calls it with no object), so it
  is no longer in force_active.txt. Loops need their own counters.
- DqvPartManager (0x020552c8-0x020555c4, all 20 functions C, ARM,
  2026-10-30): DqvTriggerList, DqvTrigger, DqvPartManager (a function-
  local singleton, .bss 0x021028d0) and DemoPart's constructor and
  destructor. Our compile also emits DqvTrigger and DemoPart D1/D0 and a
  separate DqvPartManager C2 that DQV does not have: all in dropped.txt.
  The two vtables (0x0209a538, 0x0209a54c) are all zeros (pure virtuals),
  so port_tu cannot find them by their bytes: named by hand, relocations
  moved to the vtables' starts, the delinks entry written by hand.
  DemoPart.hpp is included first (vtables come out in the reverse of the
  classes' declaration order).
- DqvEndingFinPart (0x0208ae38-0x0208b00a, all 9 functions C, Thumb,
  2026-10-30): the ending's last picture, a DemoPart that copies
  data/ending/fin/fin_000-180.tex.lz into one texture, one every other
  frame (singleton unkfunc_dqv_0208ae8c, .bss 0x02127fd8; a boundary
  symbol at 0x02128054 ends it). `#pragma ipa file` puts its vtable
  before the two code strings, as in DQV. The D0 destructor is in
  dropped.txt. CommonCommand's ending command calls isEnd by name now.
- ActionBase (0x0201426c-0x02014f0c, all 41 functions C, 2026-10-28): DQIV's
  MoveBase, now Thumb. Its move, rotate and lock flags are bits of flags_
  (with accessors written `(flags_ & bit) ? true : false`); a simple move
  interpolates between its ends unless flag 0x40 asks for DQIV's steps, a
  simple rotation interpolates too, setRot no longer divides, setSimpleRot
  keeps the whole turn in rotIdx_; a seventh move kind only counts.
  BaseActionStatus::abs(short) is compiled here. CommonPartyInfo's dirIdx_
  is at 0x6C (ActionBase::dirIdx_ refers to it).
- NonBattleActionManager (0x02016490-0x020164f8, all C, 2026-10-28): DQV kept
  getSingleton, an empty execute and setAction (which pauses the town or
  the field as ScreenEffect does); g_NonBattleActionManager is at 0x020A1630.
- CommonPartyInfo (0x020152c4-0x0201561c, all 17 functions C, 2026-10-28):
  g_cmnPartyInfo is DQV's 0x134-byte layout (from its constructor): the ship
  and the raft keep map numbers, the party trail and carriage places are
  gone. The balloon and the ship are allowed by the floor's record
  (FloorParamData, flags & 0xF). A free function before the constructor
  turns a vector on the ground into a direction. The DqvUnk020a14c4 /
  DqvUnk020a1544 views (literals g_cmnPartyInfo+0x80 / +0x100) are its
  fields 0x94, 0x9C and 0x100 now. DebugInfo's DqvFieldUnk02130e54 is
  shared in DqvGlobal.hpp (a PlayerManager: callCarriage resets its party).
- CommonWalkDamage (0x0201561c-0x02015b44, all 11 functions C, 2026-10-28):
  four damaging floors (the fourth, 10, also calls setMemberEffect); holy
  water (StatusChange::status2b_: only below the hero's level - 5) and the
  other walking effects (0x2C every fourth step skipped, 0x2F four steps)
  change the encounter count; the leader's walk check; a stride per floor
  kind (getStride); a second sound timer. checkSurface15, checkSurface9 and
  setMemberEffect have empty bodies here (an ov005 vtable uses them). The
  statics are defined topStride_ first, then the rest in reverse of DQV's
  layout (mwcc's order).
- DqvUnk020a1618 (0x02015b44-0x02015bd4, all 6 functions C, 2026-10-28):
  a singleton (a static in getSingleton) over the story flags at
  0x020D432C: flag 0xC8 together with another, and how many of flags 1-20
  are set. The class is empty (none of its functions read `this`); DQV's
  .bss is the instance, 4 bytes nothing reads, the guard (instance + 8),
  the destructor record. An empty class alone puts the guard at + 4; a
  second `static int` in getSingleton, after the instance, fills the gap
  (the heap sort needs it created between the instance and the guard: a
  global before the function sorts after the guard, one after it lands
  last). The base-object constructor copy is dropped.
- ResourceStorage (0x02015bd4-0x02015d4c, all 9 functions C, 2026-10-28):
  DQIV's, in Thumb; the number of areas is a member at +4 (DQIV: a
  static), set to 0 by the constructor. The destructor is not virtual; the
  vtable (0x02094134) holds 0 for the two pure virtuals. DQV keeps the
  base-object copies (C2, D2: CommonEffectResource calls them).
- CommonEffectData (0x02015d4c-0x02016490, all 66 functions C, 2026-10-28):
  DQIV's file in Thumb (the three getType stay ARM) with a third effect
  class, CommonEffectScreen (name invented: Flat's code on a
  DSSAScreenObject, no camera type, getType 2), declared between Flat and
  Cubic (the vtable order follows). DQV's CommonEffectFlat is 0xD0 (the
  palette animation is 0x20 bytes), CommonEffectData holds a DqvDataObject
  and its texture is loaded with TextureObject::unkfunc_dqv_02049e9c. DQV
  keeps an ARM copy of DSSAScreenObject's destructor here (0x0201615c,
  never called; it was in dropped.txt as inline everywhere) and the
  DSSAObjectWithCamera one. PaletteAnimation's constructor at 0x02051304
  is C1 now (the Flat constructor calls it; with C2 kept both linked).
- WorldLocation (0x020185b0-0x02018a08, all 13 functions C, 2026-10-28):
  no instance in DQV (DQIV's singleton, initialize and pCLUTCode_ are
  gone), every function static. The world wraps at ov005's map size
  (blocks times block size, << 16); the time zones are records of
  dq5ds_timezone.dat (TimezoneRecord: the zone's last time, the
  TIME_ZONE in bits 2-4, the two colours it fades between in a nibble
  each) and the colours dq5ds_clut_code.dat's (ClutCodeRecord); a fade
  lasts 60 time units. Six small DQV functions follow (zone ends, the
  world map check).
- DqvUnk020a2960 (0x02018a08-0x02018a84, all 5 functions C, 2026-10-28):
  a singleton holding one MenuSprite (FieldSystem::draw draws it,
  FieldSystem::terminate and TownSystem::terminate unload it, each only
  when loaded).
- CommonEffectLocation (0x02018a84-0x02018d64, all 9 functions C,
  2026-10-28): DQIV's in Thumb; the fades are dq5ds_effect_color.dat's
  records (EffectColorRecord: r, g, b, frame, id; start looks the id up),
  getPaletteRate is gone, and the colour goes to three places: the town
  (an unnamed ov001 singleton, DqvTownUnk02152b9c, flag 4), the battle
  stage (5) and the opening stage (0xB).
- MaterielMenuOverlay (0x02018d64-0x02018ebc, all 3 functions C and the
  static initializer, 2026-10-28): DQV's overlay numbers (23-37; case 13
  is written before 11, as DQV's blocks are), and a second OverlaySlot
  (s_partOverlaySlot) for the field and town parts' overlays (19, 18, 20).
  OverlaySlot's constructor at 0x0204b56c is C1 now (the initializer
  calls it).
- InputControl (0x02018ebc-0x02018f40, all 5 functions C, 2026-10-28):
  DQV keeps only the constructor, destructor, playerLock and isPlayerLock
  (town flag 4, field flag 6) and an empty setupIcon; DQIV's phase
  statics and their functions are gone. Named PlayerManager::isLock
  (0x020141f8) and TownPlayerManager::isLock (ov001 0x0213dafc).
  Its kept destructor copy is D2 (the controls' destructors call it).
- MenuControl (0x02018f40-0x02019174, all 7 functions C and the static
  initializer, 2026-10-28): a global object (g_MenuControl, defined after
  the constructor: its destructor record comes first); DQV pauses the
  town through TownStageManager::unkfunc_dqv_02141be0 and the field
  through two ov005 singletons, opens four menus (case 4 is new), plays
  the field's music from ov005 (unkfunc_dqv_ov005_02130d3c), and after
  closing only restarts itself (state 7, no goNext). getPhase stays ARM,
  so the file ends with `#pragma thumb on` (the initializer is Thumb).
- MessageControl (0x02019174-0x0201928c, all 12 functions C and the
  static initializer, 2026-10-28): a global object (g_MessageControl); the
  constructor sets state 2 (closed), setup no longer locks the player, and
  six one-line MenuAPI message wrappers are new. Its destructor is ARM,
  after the ARM getPhase. DQV's .bss has the object before its
  destructor record: no placement of the definition gave that, `#pragma
  ipa file` does (the code is the same).
- NormalControl (0x0201928c-0x020194c8, 5 of 6 functions C, checkCamera
  as DQV's instructions with its C under NONMATCHING, 2026-10-28): a
  global object (g_NormalControl, constructor inline in the initializer,
  ARM destructor after the ARM getPhase, `#pragma ipa file` for the
  object/record order). DQV keeps only the player input: no encounter,
  message, map, shop list or menu handling, no NPC pulling; a locked
  player has its input cleared. The town's L/R rotate the camera unless
  both TownCamera limits are -1 (areLimitsUnset, inline). checkCamera's
  wall (closed 2026-10-30, see "A shared zero register from &&"): DQV keeps that flag and the zero it starts from in one register
  and converts it into r0 before the compare; mwcc keeps the zero apart
  and folds the conversion (every return type, compare form and case
  order tried). Named: TownPlayerManager inputClear, inputPad,
  setCameraRotType, setCameraRotToNorth (ov001) and the ov005 player
  manager's inputClear/inputPad (0x02131ab0 is ambiguous with an ov000
  function: its relocation is pinned to overlay 5).
- GlobalMap (0x020194c8-0x02019860, all 12 functions C, 2026-10-28):
  DQIV's parchment map without the Render argument, the X mark and the
  blink counter: dq5ds_wmap1.tex and its veil (wmap1m), the map sprite's
  color0Opaque_ set, the veil squares from DqvStageFlags::isMapVeil
  (0x02031cc8), symbols drawn by WorldMapBase::drawSymbols (0x020198b8).
  playerMapPosition is an empty ARM function. Kept copies: C2 and D2
  (FieldGlobalMap calls them).
- ImageMap (0x02019860-0x02019884, all 6 functions C, 2026-10-28): DQIV's
  file; constructor and destructor Thumb, the rest ARM. openBlack is
  defined in the file between closeBlack and isEnable (DQV's order; DQIV
  had it inline in the header). Kept copies: C2, D2.
- WorldMapBase (0x02019884-0x020199cc, all 3 functions C, 2026-10-28):
  drawSymbols reads dq5ds_field_symbol.dat (FieldSymbolRecord: y +8, x
  +9, world and symbol in the flags at +0xB): every symbol kind but 0 is
  drawn when DqvStageFlags::getSymbolFlag (0x02031d08) says so (no X
  mark). The positions go through int getters (with plain field reads
  mwcc keeps the record pointer across the second lookup, DQV the byte).
  unk_a4 is blinkCounter_.
- DqvNameCheck (0x02019da0-0x02019fe0, all 4 functions C, 2026-10-28):
  DQV's checks of a name typed in (the overlays' name entry menus):
  another character's default name (text 0x50000000, id + 0x1F4, the
  checks unrolled for 2-12, 15, 0x3B, 0x52), the same character four
  times (Japanese only), a name already used (the party, then the member
  store records whose data_020df6d4 flags have bit 1 (0-15) or bit 2
  (16-87)). isNameOf and isNameUsed return int, isDefaultName bool (the
  last check's int is turned into the bool).
- TextHook (0x02019fe0-0x0201a874, all 10 functions C, 2026-10-28):
  DQV's macros: 0x1C/0x8F the surechigai envoy's name (data_020f0ed8,
  "----" without one), 0x7B a party name by story flags, 0x6C "%d-%d"
  from two numbers at 0x78/0x7C turned full width, 0x7A one of three
  random texts, fixed names 0x79/0x7C/0x7D/0x8C; getMacroStat's 0x97
  looks at a message variable's item type. checkPlayer sorts members by
  player index (1 the hero; 2-7 and 9-14; 8 and 15; the rest) into the
  new fields 0x38-0x4C, one case block each (mwcc does not merge equal
  blocks), the four results declared at the loop's top (their stack
  slots); the type test reads type_ from the CharacterStatus
  (isGrowType there, one offset). Empty cases 0xE and 0x96 keep the
  switch's compare tree; `if (check(0xeb)) value = 4;` keeps that call's
  compare. BasePartyStatus now has DQV's layout (gold_ at 0x1C, as the
  save's DqvPartyMoney view has it; only basha_ was used through it);
  the envoy/museum types moved to main/global/DqvMuseum.hpp so a file
  can use them beside PartyStatus.hpp. Named PartyStatus getAccessMode,
  setAccessMode, setNormalMode, isInsideCarriageForPlayerIndex,
  getCarriageOutAliveCount.
- ov006 is DQIV's wireless overlay (ov002: WirelessHelper, MPExchangeState,
  MPExchange; tools/compare_dqiv.py: 78% identical). WirelessHelper
  (0x02128064-0x02129990, all 64 functions C, 2026-10-28): DQIV's file
  as is, except that initWhWM calls DQV's three-argument initialise
  (func_0207a41c). Four ov019 relocations near 0x0212cfcc were
  ambiguous between ov006's .bss and ov012's .data: they are pinned to
  ov012 (port_tu had folded them into the new file's .bss).
- MPExchangeState (0x02129990-0x0212a1b4, all 12 functions C,
  2026-10-28): DQIV's file; DQV exchanges its own envoy record
  (DqvEnvoy, 0xCC bytes: a packet and the send/receive copies are 0xDC,
  DQIV 0xE4), and converts its name and its comment (+0x44, named
  comment_ now) to Shift-JIS on receipt.
- MPExchange (0x0212a1b4-0x0212b158, all 29 functions C, 2026-10-28):
  DQIV's file with DQV's debug switches (0x020F3258-0x020F3260), the
  TGID from func_0207a3d4 at start (never incremented), the GGID from
  GameRegion::getGGID (taken into a local before the game info call:
  DQV evaluates the entry flag after it), a different bit count
  (func_0208a8dc). ov006 is all C, its 2-byte entry stub (0x02128060) in
  src/ov006/ov006_entry.cpp (2026-11-04). ov009's BookSystem::onOverlayLoad and ov012's
  CasinoSystem::overlayEntry, the same empty Thumb stub at 0x02128060, are units of their
  own too (ov009_entry.cpp, ov012_entry.cpp): DQIV keeps them atop BookSystem.cpp and
  CasinoSystem.cpp, but DQV links them at the overlay's start, before the first unit and
  apart from the rest of their class. Each range takes the stub and 2 bytes of padding.
- ov005 (the world map's field, DQIV's ov001): FieldActionCalculate
  (0x0212d174-0x0212e0e0, all 16 functions C, 2026-10-28), Thumb in DQV:
  playerFixMove halves the speed first; the four straight moves keep a
  reference to info->nextPos (DQV's register use); getVector3ByDir8
  indexes by the int; getVecByScriptParam4 is not in this file in DQV.
- ov005 FieldPlayerDoku (0x0212d070-0x0212d174, all 7 functions C,
  2026-10-28): the party sprites are the ov005 player manager's
  (DqvFieldUnk02130e54::partyChara_ at 0x214, 0xDC each; getDamageColor
  0x02131c90), the hurt sound goes through SoundManager::playSe (fpair
  cannot tell calls apart: the ROM check caught Sound::sePlayDirect), and
  checkDokuDamage no longer advances the time.
- ov005 WorldMap (0x0212fc10-0x0212fe40, all 8 functions C, 2026-10-28):
  CWorldMap gains the WUVT chunk (m_uv: 16 sets of a tile's four texture
  corners; m_uv_map at +0x80: a nibble per tile picks the set, getUV),
  so m_symbol_chunk is at 0x1C; getAttr returns (n >> 10) + 13 for map
  numbers above 0x3FF. The constructor and destructor are empty: DQV
  keeps C1 and D1, C2 is in dropped.txt (textmap cannot tell two empty
  functions apart). scratch/vt.py tries C forms of one function of any
  file (DQ_MODULE=ov005).
- ov005 FieldData (0x0212e104-0x0212fc10, 34 of 36 functions C, drawBlock
  and drawKazan parked, 2026-10-28): the world map's ground and symbols.
  DQV loads its four maps from files (field, fairyA, fairyB, evil; DQIV
  had the textures in the code), keeps 128 symbols of 34 textures, draws
  five MenuSprites of its own (rulemoon, kazankm1 smoke, ygn01, fune, the
  sky castle tenkujo) and wraps the symbols around the 0x1000-pixel world
  (wrapPosition, DQIV's calcDrawPosition in place). Its .bss is the two
  file buffers (symbols 0x9370, map 0x29078). s_fieldSymbolTexture has 35
  entries though the loops read 34 (the strings after it start 4 bytes
  later). The cameras' up and target vectors are named statics: as
  initializers of locals (DQIV) mwcc lays them out [field target, player
  target, player up, field up], DQV has [player target, field up, player
  up, field target]; tools/heap_order.py's model gives no natural order of
  locals for it (DQV's .rodata also has 20 unreferenced ints before them,
  0x021352a4-0x021352f4, left in the gap: 1, -1, -1, 1, 1, -1, -1, 1, 0,
  1, 0x1F04, 0xC, 2, 0x14, 0x18, 0xC000, 0x1000, 0x73A, 0xDEA, 0x2000,
  likely removed functions' constants), and four statics defined after the
  buffers in the order player up, field up, field target, player target do.
  Stack slots follow declaration order (the first declared gets the highest
  slot): drawBlock's locals are declared at the top for DQV's slots.
  port_tu's fix_relocs also rewrites other modules' ambiguous relocations
  (main, ov018, ov028: overlays(0,5) and the like) that point into the
  file's buffers: scratch/pin_relocs.py restores them from HEAD and drops
  ov005 from their module lists (run port_tu with --keep, then it, then
  ninja). scratch/park.py parks one function (asm from dsd's disassembly,
  the C under NONMATCHING, calls renamed to the file's functions).
- ov005 FieldStage (0x02132f68-0x0213382c, all 25 functions C, 2026-10-28):
  the world map's stage (fld::FieldStage, the singleton at 0x0216ae40; its
  FieldData at +0). DQV draws the player manager's carriers 0, 1 and 3
  (getCarrier, by data_020d4718's flags, unkfunc_dqv_0203268c) and adds six
  collision helpers (the eight tiles around one); getFieldData returns the
  FieldData (WorldLocation reads the map size through it), execute is
  empty, getBlockAttr returns int (a caller tests it against 0).
  WorldLocation::unkfunc_dqv_020189f0 takes an int it ignores (draw passes
  0; renamed ...Ei). The main files that used the placeholders
  (DqvOv005Unk02132f80, unkfunc_dqv_ov005_02132f80) now use fld::FieldStage
  (unk_2764 was FieldData::pause_). port_tu renames only placeholder
  symbols: a DQV symbol already named (unkfunc_dqv_...) keeps its old name
  and the link gets a veneer to address 0 (llvm-nm build/eur/arm9.o lists
  it as W); rename such symbols by hand.
- ov005 FieldSubWorldMap (0x02134108-0x0213424c), FieldGlobalMap
  (0x0213424c-0x021343bc), FieldWindowSystem (0x021343bc-0x02134434): all
  C, 2026-10-28. The maps' vtables have no destructor slot (WorldMapBase's
  setup is slot 0, 0 in FieldSubWorldMap's), so the D0 copies mwcc emits
  are in dropped.txt; FieldGlobalMap::setup loads the point into VRAM at
  once (load(), virtual). FieldWindowSystem keeps one flag and passes
  the messages to window::g_MessageControl. Empty constructors: drop the
  C2 twin when DQV's getSingleton calls C1.
- ov005 FieldSymbolManager (0x0213382c-0x02133978), FieldRectCollManager
  (0x02133978-0x021339d0, setup and getSingleton only: DQV sets no
  rectangles), ov005_entry (0x021339d0): all C, 2026-10-28. The symbol
  manager reads FieldSymbolData (128 records; +0 the sign's text, +4 the
  uid, +0xA the kind: 9 a sign); its initialize clears walkX_ twice.
- ov005 FieldSubWorldMap_GW (0x02128060-0x02128174) and _YW
  (0x02134434-0x02134548): all C (dq5ds_fw.tex, world = the field type;
  dq5ds_yw.tex, world 3, its map colour 0 opaque).
- ov005, second session (2026-10-28, branch ov005-2), all C:
  FieldPartyDraw (0x02132c88-0x02132f68; DQV's class in
  include/ov005/fld/FieldPartyDraw.hpp, which ov001/fld/FieldPlayerManager.hpp
  includes instead of DQIV's: CommonPartyInfo.hpp pulls that header into main;
  the CharaData frame size goes through `unsigned char` locals), FieldSystem
  (0x0213080c-0x02130d9c: ten DemoPart members run by DqvPartManager; the exit
  index branch is `if (ruraFlag_ == 0) ... else -1`), the carriers
  (DqvFieldCarrier02128174, FieldCarrierDraw, SpriteShipCharacter,
  FieldShipDraw, DqvFieldCarrier02128d9c, DqvFieldCarrier021290a4:
  0x02128174-0x02128330 and 0x02128a48-0x021292f0), the parts and triggers
  (0x02128974-0x02128a48, 0x0212a63c-0x0212ae84, 0x02134548-0x02134c34), the
  Ranaruta and travel door actions (0x02128330-0x02128548) and FieldCommand
  (0x02128548-0x02128974). Findings:
  - File boundaries from .data: a file's data is [statics, vtables, strings in
    function order]; vtables of different sizes out of ascending order mean
    two files. Inside a file mwcc creates vtables in class declaration order
    and heap-sorts them forward (equal sizes): DQV's order needed the last
    class declared first (FieldParts.hpp's order; scratch/b/vtperm.py tried
    every declaration order of FieldCommand's five commands and only one
    gives DQV's).
  - Vtables that only another file stores (a part's constructor building the
    triggers inline) are not placed by port_tu: name them by hand
    (scratch/b/vtname.py: the data_ label at vtable+8 becomes _ZTV at the
    vtable, references become add:0x8) and give the .data range. A vtable
    symbol's range runs to the next symbol: add a boundary symbol
    (scratch/b/bound.py) when the next object has none.
  - mwcc emits unused weak copies that DQV's linker dropped: D0 deleting
    destructors of classes with vtables, the implicit destructors of the
    triggers part 1 builds, ScriptCommand's inline execute/terminate/D2:
    list them in dropped.txt. A function nothing calls
    (cmd_field_dqv_021288e4) goes in force_active.txt.
  - Header inline virtuals are ARM (`{ return 0; }` before any THUMB);
    `#pragma thumb on` before the includes makes them Thumb (FieldPartyDraw
    setup's isBasha/getHaveStatusInfo copies).
  - The carriers' draw takes `dss::Vector2<int>&`; slot 8 is
    setSpritePosition(int, int) (a setPosition overload would hide the base's
    setPosition(Fix32Vector3&)). A Vector2<int> member adds a constructor
    call: carrier 4's offset is two ints; the sky castle's cloud offset is a
    plain `static int[2]`.
  - port_tu renames ov018's ambiguous twin of an ov019 symbol
    (data_ov018_02182f0c): revert ov018's symbols.txt and pin the relocs to
    overlay(19).
  - Encount::unkfunc_dqv_02023d0c returns int (a bool folds `if (x) return 1;
    return 0;`); a Fix32 assigned an int picks operator=(fx32), DQV's code a
    long (PARAM_FIELD_DQV_02128700's long fields).
- ov012 CasinoPokerDraw (0x02128864-0x02129378, all 23 functions C and the
  static initializer, 2026-10-28): DQIV's ov009 file in Thumb. DQV's
  changes: setPoolPosition shows the cards through setCardVisible, a
  two-card layout (unkfunc_dqv_02128bfc: x = space/2 + space, then
  -space/2 - space), setCardJoker and getDepth gone, three new small
  functions (setCardVisible; unkfunc_dqv_02129188 passes a value to a new
  PokerCard call at 0x021286a8 and keeps card 0's in a byte at 0xC54,
  which initialize sets to 0x1F; unkfunc_dqv_021291b0 reads it),
  PokerCardPolygon::draw skips a card whose alpha_ is 0. The 8-byte
  getter at 0x02129378 belongs to the next file (PokerJudgement).
- ov012 PokerJudgement (0x02129378-0x0212976c, all 8 functions C,
  2026-10-28): DQIV's file in Thumb; DQV's cards are three signed bytes
  at PokerManager+0x74 (POKER_CARD; no groundSlum_ before them), and
  judgePairs clears its counts twice (the `= {0}` initialiser and a
  loop).
- ov012 PokerManager (0x021298a8-0x02129be0, all 17 functions C,
  2026-10-28): DQIV's file in Thumb; the double-up is a member at 0xA4
  (DqvPokerUnk, its functions at 0x021286c4-; DQIV's
  PokerDoubleupSelectCard/HighAndLow calls and the high-and-low functions
  are gone), the bet is capped by the party's casino coins
  (g_Party+0x24), dealCard's counters are signed chars, and the payout
  table is DQV's (1, 1, 2, 4, 5, 10, 20, 50, 100, 500; fpair cannot see
  data: the ROM check caught it).
- ov012 PokerHighAndLow (0x021286c4-0x02128864, all 6 functions C,
  2026-10-28; DQV's own, names ours): the double-up member of
  PokerManager (DqvPokerUnk: rounds, the card shown, ten cards to come,
  ten answers): deals eleven distinct cards (not the one shown), judges
  high or low by rank (ace 13, joker 14), redeals on a draw and after the
  tenth card. With its real size PokerManager's .bss is 0xD8 (the
  earlier port's 0xA8 came from a placeholder). PokerCard gains setAlpha
  (both faces, 0x021286a8) at its file's end.
- ov012 CasinoStage (0x0212a094-0x0212a19c, all 6 functions C,
  2026-10-28): DQIV's in Thumb; DQV picks the stage by the minigame
  (DqvGlobal::getMinigame: 0 poker, else the slot's
  CasinoSlot::unkfunc_dqv_0212ab68(minigame)) instead of asking the
  running minigame. CasinoCamera (0x02129be0-) is restructured in DQV.
- ov003 holds a second build of DQV's own field code, as ARM: main's
  FLDObject.cpp and Coll.cpp (with the functions ov003 does not use
  removed by DQV's linker, and a few differences of revision). The copies
  are src/ov003/fld/FLDObject_ov003.cpp and Coll_ov003.cpp (file names
  must differ from main's for the linker script), made from main's by
  scratch/fldarm/mkcopy.py: ARM, namespace fld_ov003, C functions
  ov003_coll_* (the names are ours; main's would clash). The removed
  functions are in dropped.txt. scratch/fldarm/anyname.py matches every
  function of a range by bytes against objects (it showed which of
  main's and DQIV's builds each one equals).
- ov003 Coll_ov003 (0x0212f7ac-0x02130760, all 10 functions C,
  2026-10-28): main's functions as they are, plus one ov003 only
  (ov003_coll_GetTouchId: the id of what a circle touches, written with
  header->poly[no] read again after each call, as DQV does).
- ov003 FLDObject_ov003 (0x0212b9e8-0x0212f7ac, 47 of 48 functions C,
  draw asm, 2026-10-28): an older revision than main's. Its NitroSystem
  lookups have no NULL checks (`NNS_G3D_NO_CHECKS` in nnsys/g3d.hpp picks
  the older bodies); updateLightAnims and applyRgbRateToPltt are DQIV's;
  applyLightKey sets the material colours one by one (DQIV's calls) after
  DQV's colour mix; transferPltt reloads the palette at once
  (NNS_G3dPlttLoad after clearing its loaded flag) instead of queueing a
  VRAM transfer; Setup and Final call two functions of the file before it
  (unkfunc_dqv_ov003_0212b5a0/0212b894, the model file's textures);
  draw has no camera direction, no m_target and no town view (box tests 0
  and 1 only). draw's C has main's wall (the four ++/-- after
  func_0206b294), so it is kept as DQV's instructions under
  `#ifdef NONMATCHING` (scratch/fldarm/draw_to_asm_ov003.py); the
  12-byte .rodata scale vector it reads stays unowned. The static
  initializer constructing two FLDObjects (0x0213089c, C1/D1) belongs to a
  later file.
- ov003 is the slime race (DQV's own; strings SlimeRace/...): one big file
  0x02128060-0x0212b9e8 (its statics are reached from one base across the
  whole range), then the FLDObject and Coll copies, then a small entry file.
- ov003 SlimeRaceEntry (0x02130760-0x02130890, .bss 0x021337f0-0x0213385c,
  9 functions, 2026-10-28): what main's race part (0x020420e4-) and ov034
  call: start (heap, size, parameters), the per-frame step (main keeps a
  pointer to it: its relocation said overlays(2,3), pinned to 3, else the
  link strips the function), draw, end, the result and state accessors.
  The start clears g_slimeRaceWork in place; ours clears a temporary and
  copies it (no form found), so it is asm under NONMATCHING
  (scratch/asm2mw.py: dsd function -> mwcc asm, any module). fpair masks
  call targets: the end calls the race's 0x0212b3a8 (Final on its two
  FLDObjects), which name_refs had named clearOamBuffers from a wrong
  guess; the link then failed (defined twice).
- ov003 SlimeRace (0x02128060-0x0212b9e8, 107 functions, .init/.ctor
  0x0213089c-0x02130910, .data 0x02130920-0x02131a38, .bss
  0x02131a40-0x021337c4, 2026-10-29): the slime race, DQV's own and built
  like a NitroSDK sample (its own heap and allocator, DEMO key reading, MATH
  random contexts, FS file loading, G2D/G3D helpers, a fade quad), then the
  textures and bssa animations, the course and gate (two FLDObjects), the
  slimes, their actions, terrain and events, the odds and the race's states.
  90 functions are C; 17 are DQV's instructions under #ifdef NONMATCHING
  (scratch/sr_asmify.py; the C is above each): register choice or
  scheduling only (0212855c, 021287a4, 02128f4c, 02129038, 02129158,
  02129318, 02129928, 0212a030, 0212a328, 0212a6f8, 0212a748, 0212ab44,
  0212ac60, 0212b1a0, 0212b5a0) and the in-place clears (02128d44). The
  texture loader's two sprintf paths are named arrays (s_ncbrPath,
  s_nclrPath): as asm it emits no literals, and named arrays keep them
  where DQV has them. The race's free is func_02068a30 (the dump named the
  word PlacementParameter::setup; its relocation says 0x0207ebd9).
  How mwcc (2.0 sp2p2) lays out a file's data, found for this file
  (probes in scratch/srt/):
  - objects defined before the first function body (and that function's
    local statics, and the strings of their initializers) wait in one
    queue; at the first function they are emitted in a max-heap sort by
    size over the reversed definition order (scratch/srt/fit.py; the
    first equal-size objects come out in no simple order). Objects defined
    later are emitted at once, in definition order.
  - each object goes to its section as emitted: variables share one .data
    (or .bss) section; every string literal and every char array
    initialized from a string gets a .data section of its own; the linker
    keeps the sections in that order. Statics are reached from the section
    symbol plus an offset.
  - objects initialized to all zeros go to .bss.
  - a global object with a destructor gets a 12-byte record (a .bss
    object, queued right before the object); an array with a constructor
    is built by __cxa_vec_ctor without one.
  The race's .bss (64 objects, eleven 4-byte, two 2-byte, two 12-byte and
  one 36-byte unused ones included) is all defined before the first
  function in an order found by scratch/srt/plan.py (simulated annealing
  over the definition order). Its .data comes after the first function in
  address order: "-" (s_none, its own section), the small objects and the
  tables, the tables' names as char arrays shortest first (what DQV shows:
  a generated parameter file, as the TIKEI/ACTION/RUN_TYPE names suggest),
  then the code's strings. scratch/srt/layout_check.py compares both with
  DQV. Names are ours (unkfunc_dqv_ov003_<addr> for the functions).
- ov024 DqvTagModeMenu (0x02186980-0x02186e3c, .data 0x02186e40-0x02186e80,
  14 functions, 2026-10-28): the tag mode menus, DQV's own (names ours):
  the four-command menu (start, the report, the explanation, quit) and the
  results menu (people met, then each item received, put in the bag by
  func_0201d650). All C. ov019's window manager builds one of each; ov023's
  inn menu loads in the same slot, so ov019's relocations to 0x02186e48 stay
  overlays(23,24) (0x0217ebc0 is ov024's result menu vtable, now
  _ZTV20DqvTagModeResultMenu + 8). Classes are declared in the reverse of
  their vtable order. data_020f3348's item list is now
  DqvUnk020f3348::Entry {int item; s8 count} at 0x50 (was a 4-byte pad and
  8-byte blobs), read through an inline getEntry(i): DQV indexes from the
  array's address and re-reads index_ at each access, which only the
  accessor gives. The unit's .data ends at the section end (0x02186e80, 8
  bytes of padding after the vtables): dsd wants the last symbol's range
  inside the file's range.
- ov029 (the whole overlay, 18 functions, all C, 2026-10-28): the casino's
  coin counter, from DQIV's MaterielMenu_COINSALEROOM but rewritten: DQV's
  order is BUY (0x02186980-0x02186bfc), ROOT (-0x02186fa0), then the
  coin_message table (src/ov029/data/CoinMessageData.cpp, -0x02186ff0,
  entry 0x80). A coin is 20 gold in every chapter, the limit is 9999999
  coins (99999 a purchase), and messages are table records (0: none)
  instead of message ids. The party helpers are main's func_0201ca40 (the
  menu step's party mode), func_0201cab8/func_0201cac4 (gold),
  func_0201cad4/func_0201cae0 (coins); 0x0201cab8 was misnamed
  status::getCallDifferentMonsterIndex. BUY's empty menuExecute is defined
  in the class (an inline virtual): mwcc emits it in ARM at the end of the
  file (0x02186bf8). Both menus live in ov019 (gMaterielMenu_COINSALEROOM_*;
  ov018 has symbols at the same addresses, which port_tu renamed by
  mistake: check ov018's symbols after porting into ov019's references).
  ov019's call at 0x0217cb7a is CoinMessageData::unload (ov028's
  0x02186fec is a virtual function, only reached through its vtable): the
  relocation is pinned to overlay(29), or the linker drops the unused
  unload and the gate fails. scratch/romdiff.py compares only arm9.bin,
  whose BuildInfo autoload words (0x02000bec) always differ there; compare
  build/eur/build/arm9_ovNNN.bin with extract/eur/arm9_overlays for an
  overlay.
- ov023 MaterielMenu_INN_ROOT (0x02186980-0x02186dec, 9 functions, all C,
  2026-10-28; ov023 is now whole with InnMessageData): DQIV's inn (its
  ov024), changed to DQV's: the price comes with the greeting (yes/no at
  once), the healing comes after the fade (revivalParty), messages are
  inn_message records with one message per inn kind (unk_1c picks it), and
  the booking flag, talker voice and extraImuruEnd_ moved to data_020ef2f0
  (DqvUnk020ef2f0, now in DqvGlobal.hpp). data_020d4458 is DQV's
  status::g_Shop (getHotelPrice 0x020317a0) and data_020d4274 DQV's
  g_CommonCounterInfo (declared as cmn::CommonCounterInfo in
  DqvSaveTargets.hpp; CommonCounterInfo.cpp's own definition is not at
  DQV's address). func_0201b1cc is drawMoneyWindow. The header moved to
  include/ov023. ov019's two references to 0x02186e48 (ov023's inn or
  ov024's tag mode vtable) are base + 8 with overlays(23,24).
  Statement order mattered where a value is kept across a call: assign
  the message number before the call (checkMoney, menuUpdate).
- ov030 (now whole, 24 functions, all C, 2026-10-28): the bank, DQIV's
  three MaterielMenu_BANK files changed to DQV's, in DQV's order DRAW
  (0x02186980), PUTIN (0x02186cbc), ROOT (0x02187064). DQV holds up to
  99999000 gold (in thousands, 999000 a time), keeps the bank's money in
  the amount menus (bankMoney_), asks before filling the bank up, and
  reads its messages from bank_message (BankMessageData::getMessage; ROOT
  has its own getMessage member). Main's func_0201caf0/func_0201cafc are
  the bank's money; the "bank explained" flag is data_020d4718's
  isUseBank/setUseBank (DQIV: g_Story). The menus live in ov019
  (gMaterielMenu_BANK_PUTIN 0x0218569c, _DRAW 0x02185734); ov019's
  vtable references are base + 8.
- ov031 (now whole, 21 functions, all C, 2026-10-28): DQV's lottery
  (fukubiki; DQIV's ov031 was the medal king): DqvHukubikiMenu
  (0x02186980, the draw: a lottery ticket, item 0xB3, from the party or
  the bag, then dssrand odds 1/256 ... 1/2 for prizes 0-5, 6 for none) and
  DqvHukubikiPrizeMenu (0x02186ef4, hands prizes 1-4 from the
  hukubiki_prize table to a member or the bag). Names are ours. Both live
  in ov019 (data_ov019_02183fd8, data_ov019_02185030). The tables'
  getters return the record (HukubikiMessageRecord, HukubikiPrizeRecord):
  DQV reads the field at the call, after loading the call's other
  arguments, which an inline that dereferences does not give (the coin and
  bank tables read at once). The lottery's draw and execute are empty ARM
  functions at the end of its file; a switch with only three live cases
  needed its empty cases listed to get DQV's jump table. Menu item
  0x0217d6ac in ov019 (the party's icons, 5x2) is unnamed.
- ov035 (the whole overlay, 16 functions, all C, 2026-10-28): DQV's
  specialty goods (meisanhin; DQIV's ov035 was Nene's menu), one file with
  three classes (src/ov035/DqvMeisanhinMenu.cpp, names ours): the keeper's
  menu that gives a town's specialty (data_020f2490's entry for
  data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::searchMapUid_)),
  the catalogue's pages, and its goods (collected flags in data_020d432c,
  texts in MeisanhinData). The classes are declared in the reverse of
  DQV's vtable order. ov019's 0x0217C5AC returns DqvMaterielMenuState
  (MaterielMenuWindowManager.hpp: the chosen member, a list's index and
  page; ov031 uses it too). Values passed on to that state are kept in a
  local before the call (DQV stores after calling the getter).
- ov036 MaterielMenu_LOAD (the whole overlay, 13 functions, all C,
  2026-10-28): DQIV's load menu (its ov016) changed to DQV's: a yes/no
  before resuming the quick save (resumeItem_, LOAD_RESUMECHECK; DQIV's sex
  choice is gone), a delete step that waits 60 frames (LOAD_DELETE), the
  quick save's slot (resumeDiary_, drawn by main's unkfunc_dqv_0202a274),
  a short wait before loading, and data_020d46f8[2] telling how the game
  started. Main's 0x02029FEC/0x0202A138/0x0202A164 are DQIV's
  drawMessageColumnSmall/drawCenteredMessage/drawJournalSlot. Notes: the
  two count constants are defined in the reverse of DQV's order (equal
  sizes come out reversed); a switch needed its default cases listed to
  get DQV's jump table, which also fixed the function's registers; and
  idiff prints Thumb MULS operands in an order that hides equal encodings
  (compare the bytes before chasing one).
- ov037 (the whole overlay, 21 functions, all C, 2026-10-28): the monster
  arena, DQIV's FightStadiumManager and MaterielMenu_FIGHT_STADIUM (DQIV's
  ov016 and main) changed to DQV's. The manager draws its card from the
  stadium_card table by the party's best level (StadiumCardData) and is a
  global (g_FightStadiumManager, an empty __sinit). The menu adds a step
  between choosing and betting, bets up to 50 coins, and shows the list
  and the bet with two flags (choosing_, betting_). g_Global (0x020EFB2C)
  is DQV's arena state, DqvUnk020efb2c (now in a header that Global.hpp
  includes instead of declaring DQIV's Global; MenuAPI and HaveBattleStatus
  read its fightStadiumFlag_). DQV re-runs its constructor for a new round:
  it is initialize(), called by an inline constructor (same static init).
  Notes: the arena's three camera floats are file statics defined Z, X, Y
  to get DQV's order (objects before the first function are reordered);
  the odds byte is read through an inline (StadiumCardData::getOdds), which
  fixes an add's operand order a local could not; ov019's vtable reference
  at 0x0217EB6C is pinned to overlay(37) (the one at 0x0217EED0 is ov033's),
  or the linker drops the whole overlay; port_tu cannot place a .data whose
  only reference is from another overlay (write those entries by hand and
  run tools/name_refs.py).
- ov033 (the whole overlay, 42 functions, all C, 2026-10-28): DQV's
  Luida's place (DQIV's ov033 was the martial colosseum), six files, names
  ours: DqvLuidaViewMenu, DqvLuidaAddMenu, DqvLuidaRemoveMenu, DqvLuidaMenu
  (the root: add, remove, view, quit; command_ at 0x21 is the command to
  start on when a list returns), DqvLuidaRemoveCheckMenu, and the
  luida_message table (src/ov033/data/LuidaMessageData.cpp). All five
  menus live in ov019 (0x021845FC view, 0x02184A7C add, 0x02184B9C remove,
  0x02184F9C root, 0x02183EF4 remove check). DqvUnk020ef2f0 gained
  unk_10/unk_14/unk_34, DqvMaterielMenuState a byte at 2 and its reset
  (ov019 0x0217C5B4). Notes: argument evaluation of two getter calls
  needed locals to match DQV's order (both directions occur); the remove
  check's switches needed their empty cases for DQV's jump tables;
  ov019's call at 0x0217C8B0 is LuidaMessageData::load (pinned to
  overlay(33); ov028 has a function at the same address); port by hand
  with scratch/name_own.py (pairs an object's functions with an overlay's
  in order) and tools/name_refs.py.
- ov034 (the whole overlay, 47 functions, all C, 2026-10-28): the slime
  race's menus, DQV's own (names ours), five files whose menus live in
  ov019:
  src/ov034/DqvSlimeRaceMenu.cpp (0x02186980-0x02186a98: opens the bet
  grid at ov019 0x02185A40, follows the race through overlay 3's
  SlimeRaceEntry functions and works out which pair came in). The bet is
  DqvTally (0x020F2F24, now in include/main/cmn/DqvTally.hpp; ov034 reaches
  its bytes through 0x020F2F64, its address + 0x40). The pair's two loads
  match only through an Entry pointer and an if/else for won_.
  src/ov034/DqvSlimeRaceBetMenu.cpp (0x02186a98-0x02186e4c): the bet grid
  (two columns of pairs; A adds and B takes back a coin, repeating when
  held; the last square starts the race and copies the bets to overlay 3).
  Its pair index matched as cursor / 2 + rows_ * (cursor % 2), not
  (cursor % 2) * rows_.
  src/ov034/DqvSlimeRaceCounterMenu.cpp (0x02186e4c-0x0218715c): the
  counter (bet, race your own slime when one is in the party, the rules,
  quit); a slime is CharacterInitRecord.unk_38 == 0xDE.
  src/ov034/DqvSlimeRaceEntryMenu.cpp (0x0218715c-0x02187670, ov019
  0x02184334): racing your own slime (level 20 or more, unhurt; a 50 gold
  fee); the level test is a signed compare (an int cast).
  src/ov034/DqvSlimeRaceResultMenu.cpp (0x02187670-0x02187d74, ov019
  0x02184088): the winnings counted out a coin a frame, your slime's prize
  (400 or 150 gold), another round.
- ov025 (tag mode envoy, the whole overlay, 33 functions, 2026-10-28): DQV's own menus (names ours) for the
  envoy you send out in tag mode (surechigai), living in ov019.
  src/ov025/DqvEnvoyEditMenu.cpp (0x02186980-0x02186da0): entering the
  envoy's name and greeting with MaterielMenu_NameEdit (ov019 0x02185B98;
  main's 0x0202A514/A528/AABC/AAF4/AC30 named unkfunc_dqv_ on it). The
  envoy record at DqvMuseum020f0ed8 + 0x5D0 is DqvNameRecord (the struct
  moved from src/main/cmn/DqvNameRecord.cpp into DqvMuseum.hpp; DqvEnvoy is
  a typedef of it). menuUpdate's switch on the name entry's state needs
  its empty cases 0 and 1 for the jump table. The six vtables' symbols
  now sit at their starts (ov019's relocs add:0x8).
  src/ov025/DqvEnvoyLookMenu.cpp (0x02186da0-0x02187134, ov019
  0x02185900): choosing the envoy's look (pages of eight; the look's
  place on its page matched only as `look -= page * 8`, not `look % 8`
  or a new variable) and a six-digit number. ov019's six menus, from its
  static init: A 0x0218616C, B 0x02185900, C 0x02184D4C, D 0x021854D4,
  E 0x02185864, F 0x02185604 (0x0218620C is A + 0xA0, the pool word for
  A's kind_).
  src/ov025/DqvSurechigaiRootMenu.cpp (0x02187134-0x021874a0, ov019
  0x02184D4C): the counter's five choices (MenuTemplate_materiel::
  surechigaiRoot), opening the other envoy menus;
  DqvUnk020ef2f0.unk_1c (0x020EF30C) says which it left for. ov025's
  relocs to ov019 are all pinned to overlay(19).
  src/ov025/DqvEnvoyObjectMenu.cpp (0x021874a0-0x021876f8, ov019
  0x021854D4): choosing the object the envoy carries from the 64 owned
  ones (data_020f0ed8.unk_14b8). Its draw call matched only with an
  inline SurechigaiData::getModel (the record's unk_00 read at once);
  plain get(i)->unk_00 reads it after the other arguments.
  src/ov025/DqvEnvoyListMenu.cpp (0x021876f8-0x02187a28, ov019
  0x02185864): the envoys who came, pages of eight, and sending one away
  (data_020f0ed8.unkfunc_dqv_020423b8). The envoy records match through an
  inline DqvMuseum020f0ed8::getEnvoy (a pointer, then the field), and the
  page's count only with a local for count_ - page * 8.
  src/ov025/DqvEnvoyGreetingMenu.cpp (0x02187a28-0x02187c4c, ov019
  0x02185604): an envoy's greeting where it stands in town (the town's
  data_020f2490 entry: unk_00 0x27C for your own envoy, else envoy
  town - 27; its three lines through splitCommentLines and MACRO1-3).
  The entry matched through a pointer local. ov025 is complete.
- ov026 (the church, the whole overlay, 59 functions, 2026-10-28): DQIV's MaterielMenu_CHURCH_MIRACLE and
  _ROOT (ref/dqiv/src/ov027) changed to DQV's; header
  include/ov026/MaterielMenu_CHURCH.hpp (the ov027 one is DQIV's copy, used
  only by the DQIV window manager header).
  src/ov026/MaterielMenu_CHURCH_MIRACLE.cpp (0x02186980-0x02187268, 22
  functions): revival, antidote and curse removal. DQV's messages come
  from ChurchMessageData (a priest's and a sister's id; 0x0218895C says
  which, set by ROOT's setupChurch), the effects moved into applyMiracle,
  isMiracle answers 0/1/2 (1: a cursed item only carried), and a revival
  goes through data_020EF2F0.unk_18 (3, then 1 when the scene is back).
  The gold setter: g_Party's 0x0203305C is named after DqvSaveTargets.hpp's
  DqvPartyMoney, which cannot be included next to PartyStatus.hpp, so the
  file declares that view's setGold locally and calls it through a cast.
  src/ov026/MaterielMenu_CHURCH_ROOT.cpp (0x02187268-0x02187808, ov019
  0x02185F50): the church's counter. DQV's commands: save (ov019's
  MaterielMenu_SAVE at 0x02185C48), a second one at ov019 0x02183F3C (not
  named), revival, antidote, curse, leave. setupChurch (static, called by
  the miracle menu too) finds the map's church in MapChurchData (map,
  month?, time bits; s_priest = 1 unless the record says a sister) and
  s_sisterVoice is 1 at map 0x27C. Its map compare matched only through a
  local for the record's map number. s_priest sits in .data before the
  vtable, s_sisterVoice in .bss (to the section's end).
  src/ov026/MaterielMenu_SAVE.cpp (0x02187808-0x021886e4, ov019
  0x02185C48): the save menu, in ov026 in DQV (DQIV's
  src/main/menu/MaterielMenu_SAVE.cpp, changed). include/main/menu/
  MaterielMenu_SAVE.hpp now has DQV's layout (two words at 0x7C before
  sexType_; menuItem_ at 0x88). DQV's church messages come from
  CHURCH_ROOT::getMessage, the voice from CHURCH_ROOT::setVoice; type 2
  (DQIV's last dungeon) is gone from most switches; the save keeps the
  diary's save type; a German tag mode save waits 60 more frames; a failed
  church save goes back to the slot choice. Three switches need their
  empty cases for DQV's jump tables (draw 0 and 3, commandUpdate's
  MENU_BLANK, MENU_END's other types). The CLEAR save's position floats:
  12.0 and 0.2 are file statics defined Z then Y and 0.0 a literal, which
  gives DQV's .data order (Z, Y, 0.0, vtable, "cdf1a").
  src/ov026/MaterielMenu_CHURCH_EXP.cpp (0x021886e4-0x02188928, ov019
  0x02183F3C): the experience to the next level, member by member (DQIV's
  ROOT::selectNextExp as its own menu); a member at its level cap
  (CharacterInitRecord.levelMax_, 0x50) gets the cap message. The cap
  compare matched only with a local for the record's value. ov026 is
  complete.
- ov032 (the monster keeper, the whole overlay, 70 functions, 2026-10-28): DQV's own menus (names ours),
  his messages from JisanMessageData (data/leveldata/dq5ds_jisan_message.dat;
  src/ov032/data/JisanMessageData.cpp), nine
  menus in ov019 (vtable symbols now at their starts, ov019's relocs
  add:0x8; ov032's relocs to ov019 pinned to overlay(19), the town calls
  to overlay(1)).
  src/ov032/DqvJisanRenameMenu.cpp (0x02186980-0x0218701c, ov019
  0x0218471C): renaming a party member (the hero through 0x0201D6AC/6BC),
  with DqvNameCheck's checks. Its 0x021280B0 call is ov001's (the town
  singleton's reset, like ov012's CasinoCamera::initialize), not ov000's
  CameraControl constructor at the same address.
  src/ov032/data/JisanMessageData.cpp (0x02188ebc-0x02188f10): the
  table's load/unload (archive entry 0x7D); ov019's two unload calls are
  pinned to overlay(32) (the load/unload order matches ov033's Luida table).
  src/ov032/DqvJisanMemberMenu.cpp (0x0218701c-0x021875a8, ov019
  0x0218628C): choosing whom to rename (5000 gold; a name can be changed
  once until paid again: 0x0209D80C + 0x448 for the hero, MemberStore
  unk_110 for the others). DqvMaterielMenuState got inline setters
  (setMember, setIndex, setPage): with them DQV's value is read before
  unkfunc_dqv_ov019_0217c5ac is called, as in the ROM; a plain
  `->member_ = value` calls it first.
  src/ov032/DqvJisanLeaveMenu.cpp (0x021875a8-0x02187a28, ov019
  0x02183E54): leaving a party member with the keeper; the same shape as
  ov033's DqvLuidaRemoveCheckMenu (his own messages, 0x0203EA48 instead
  of 0x0203EA10, the keeper holds up to 80).
  src/ov032/DqvJisanTakeMenu.cpp (0x02187a28-0x02187d7c, ov019
  0x02184CBC): taking a member back (data_020EF2F0.unk_10 0 makes
  func_0201cb28 count the members kept; one call's result is unused in
  DQV too).
  src/ov032/DqvJisanFarewellMenu.cpp (0x02187d7c-0x02188158, ov019
  0x0218543C): parting with a kept member for good (characters 0x3A,
  0x3B, 0x52 change story flags). Its update matched with the list part in
  an else (the cancel case then branches to the function's end) and
  selectNo's `mode_ 1 or 2` as a switch (DQV's range check).
  src/ov032/DqvJisanLeaveListMenu.cpp (0x02188158-0x021882fc, ov019
  0x02184B0C): choosing the party member to leave (as ov033's
  DqvLuidaRemoveMenu).
  src/ov032/DqvJisanMenu.cpp (0x021882fc-0x021887dc, ov019 0x021850C4):
  the keeper's main menu (leave, take back, view, part with, rename,
  quit; MATERIEL_CHURCH_ROOT's layout with six commands). The other
  menus come back to it with command_ (0x21) set.
  src/ov032/DqvJisanViewMenu.cpp (0x021887dc-0x021889e0, ov019
  0x021844DC): viewing the members kept (as ov033's DqvLuidaViewMenu).
  src/ov032/DqvJisanSwapMenu.cpp (0x021889e0-0x02188ebc and the
  .rodata, ov019 0x02185AE8): a newcomer joins a full party
  (data_020EF330.unk_1d, 16 and up; 18 and up it can go to the keeper
  itself); the one chosen goes to the keeper and the newcomer takes its
  place in the order. The order array's `= {-1}` initializer is the
  .rodata word. The three story newcomers' messages (0x3A, 0x3B, 0x52)
  matched as switches with the cases in that reverse order. ov032 is
  complete.
- ov019 DqvSpecialtyRequestMenu (2026-10-28, names ours):
  src/ov019/DqvSpecialtyRequestMenu.cpp (0x0217d864-0x0217dc88, vtable
  0x02182EE0; ov019's own reference at 0x0217E624 is now `to:0x02182ee0
  add:0x8`, the +8 symbol is gone): someone in a town asks for a specialty
  (items 0xC8, 0xD6, 0xFB) and the town's own specialty
  (data_020F2490, found through the talked-to polygon,
  TownPlayerManager.walkSearchPoly_ 0x2768) picks the answer, story
  trades included (0xDB, 0xF0/0xF1 with day counter 7, 0xDF);
  MeisanhinRecord gained its answers (0x10-0x18) and item (0x1C). In the
  item gift loop the talker's character (data_020EF330.unk_10) is read
  before the call and the call's result goes in a local: only that gave
  DQV's `cmp r0, r5`.
- ov009 (the monster book, DQIV's ov006 and ov016's picture book menus,
  2026-10-28): src/ov009/book/BookSystem.cpp (0x02128bec-0x02128d90, all
  7 functions C): DQIV's file in Thumb; DQV also loads and unloads
  EffectParamData and MonsterAnimData, draws with setupOrtho2DBackground,
  and has no onOverlayLoad in this file. The picture book menus' objects
  are in ov019 (gMaterielMenu_PICTUREBOOK_ROOT 0x0218468C,
  gMaterielMenu_PICTUREBOOK_DETAIL 0x02185280, their vtables in ov009 at
  0x02129350 and 0x0212936C); DETAIL's isOpen_ is at 0x90 and the code
  reaches it from DETAIL+0x80 (relocs `to:0x02185280 add:0x80`). Main's
  call to draw at 0x0203F3E6 is pinned to overlay(9) (it was (5,9), and
  the linker dropped the unreferenced draw).
  src/ov009/book/MaterielMenu_PICTUREBOOK_DETAIL.cpp (0x02128d90-
  0x02128f68, all 5 functions C): DQIV's menu; DQV keeps the entry and
  its monster (BattleResult::getMonsterNo) as shorts, the list position
  in DqvMaterielMenuState (index_, page_), and 202 entries
  (BOOK_COUNT), but checkPage still wraps at DQIV's 209.
  src/ov009/book/MaterielMenu_PICTUREBOOK_ROOT.cpp (0x02128f68-
  0x02129298, all 5 functions C): the list; DQV keeps count, entry and
  page as signed bytes, finds the first monster met with an unsigned
  loop, opens a page only for a monster met (no name table), and leaves
  through DqvGameStart::unkfunc_dqv_02013ae4 (DQIV:
  setMonstarBookLink) and DqvTownState.returnBookFlag_ (0x50). No
  completion prize (DQIV's checkCompletePictureBook is gone). The
  entries on a page matched only as `count = 202 - page * 16;` and then
  `count = clamp(1, count, 16)`.
  src/ov009/book/BookEffectGroup.cpp (0x02128144-0x021283b8, all 11
  functions C): DQIV's file unchanged (without its `#pragma profile on`).
  DQV keeps CommonEffectFlat's and CommonEffectCubic's C1 constructors
  (renamed from C2, the C2 twins in dropped.txt).
  src/ov009/book/BookMonsterDraw.cpp (0x021283b8-0x02128bec, all 16
  functions C): DQV's rework of DQIV's file. No tables in the file: the
  monster is its MonsterLevelData record (MonsterDataRecord.no at 0x00,
  animStart at 0x1C), its animations MonsterAnimRecord (MonsterAnimData,
  24 bytes) and the effects EffectParamRecord (EffectParamData). setup
  keeps each action animation once (anims_/actions_, actionCount_), with
  `found` reset at the end of the loop body; setPaletteAnim is empty, the
  monster is drawn every other frame (getDisplayFrame), and
  getAnimData (a member now) only matched with `unsigned short`
  parameters. setCamera is a static ARM member storing
  DSSAObjectWithCamera::camera_. DQV keeps the C1 constructors of
  GameMonster, CommonEffectResource and BookEffectGroup (C2 twins in
  dropped.txt).
  BookCamera (0x02128064-0x02128144 and its .rodata, .init, .ctor,
  .data, .bss; done 2026-10-28): one UnkCamera, the target 3.0 away
  (DQIV 3.25), initialize sets literal values. Its .bss order (s_offset,
  the guard, s_distance, s_angle) comes from the distance being a class
  constant, created at its declaration, and getSingleton between s_angle
  and s_distance ("Object order, the full model"). The
  function at 0x02128060 (empty, called by main's BookPart before
  BookSystem) is in no file yet.
- ov027 (the shops, the medal king and the gift exchange: DQIV's ov028
  shop menus and DQV's own, 2026-10-28): its four level data tables,
  src/ov027/data/MedalPrizeData.cpp (0x0218a400, archive entry 0x87,
  load also reads the first page), MedalMessageData.cpp (0x0218a464,
  0x7A), ShopMessageData.cpp (0x0218a4b4, 0x0) and GiftMessageData.cpp
  (0x0218a508, 0x81), JisanMessageData's pattern; their statics are
  named in ov027's symbols by hand (tools/name_refs.py names functions
  only, and the menus reach them by name).
  src/ov027/shop/MaterielMenu_SHOP_MANAGER.cpp (0x02187958-0x02187e4c,
  all 26 functions C): DQIV's manager; DQV packs it into 0x34 bytes
  (prices int, items short, quantities and counts signed char; no
  extraShop_), shop type 14 is the medal king (MedalPrizeData), the
  others read status::g_Shop through getShopKind (a switch that swaps 11
  and 12 and maps 33 to 5), prices are 80% with DqvMenuBg's
  unkfunc_dqv_020325f4 and two are fixed at 6 and 8 when
  data_020D4718.unk_04 is 1 on map type 10 (shop 4). getMinPrice is
  new; sellOK counts what cannot be sold. sellOut matched only as
  `gold = gold(); gold += price * sellQuantity_;`. All of ov027's
  overlays(18,19) relocs are pinned to overlay(19) (the town menus).
  src/ov027/shop/MaterielMenu_SHOP_MESSAGE_MANAGER.cpp (0x02187e4c-
  0x021881fc, all 29 functions C): DQIV's functions in its order, but
  every message is ShopMessageData's record (getMessage: one column for
  each of the shop types 2, 3, 4 and 33, which idle sets from the
  manager's type: 9-11 are 2-4, unknown ones 33). overMoney is gone;
  equipCurseItem and sellEnd only fill the messages. getMessage matched
  with its result declared before the record lookup.
  src/ov027/shop/MaterielMenu_SHOP_ROOT.cpp (0x021881fc-0x02188444,
  vtable 0x0218A5B4, all 6 functions C): DQIV's menu with DQV's menu
  step call, a signed char mode_, DqvMaterielMenuState's reset in place
  of MaterielMenuPlayerControl, the cancel handled before the choice, and
  two ifs in execConduct. setShopAction takes a signed char (the cancel
  path sign-extends the cursor). Its objects in ov019:
  gMaterielMenu_SHOP_ROOT 0x0218456C, gMaterielMenu_SHOP_BUYMENU
  0x02185158, gMaterielMenu_SHOP_WHO_SELL 0x02185314; drawShopScreen is
  ov019's 0x0217BF68. All of ov027's vtable symbols now start at their
  vtables (ov019's references `add:0x8`).
  src/ov027/shop/MaterielMenu_SHOP_SELL_QUANTITY.cpp (0x02188444-
  0x02188654, vtable 0x0218A5D0, all 5 functions C): DQIV's menu; the
  bag item is DqvMaterielMenuState's index_ and page_ (no itemIndex_),
  quantity_ is a signed char after listShown_, and the sale goes to
  gMaterielMenu_SHOP_VALUE (ov019 0x02184058) without a sell type (the
  item is still read). The index is read into a local before the page's
  call; changeQuantity compares the flag with true.
  src/ov027/shop/MaterielMenu_SHOP_SELL_SACK.cpp (0x02188654-0x02188824,
  vtable 0x0218A5EC, all 5 functions C): selling from the bag, much
  simpler than DQIV's (one MenuItem, no arrows or cancel item, no
  changeItem): the cursor is DqvMaterielMenuState's (getItemIndex, new
  inline: index_ + page_ * 6), and after a sale setup steps back while
  the item is past the bag's end. The object
  gMaterielMenu_SHOP_SELL_QUANTITY is ov019's 0x021853A8.
  src/ov027/shop/MaterielMenu_SHOP_VALUE.cpp (0x02188824-0x02188e08,
  vtable 0x0218A608, all 8 functions C): DQIV's menu reworked: the item
  comes from DqvMaterielMenuState (fromBag_, activeItem_, activeChara_,
  page_ kept in the menu), a sale that ends the selling keeps its last
  message in message_ (done_ 1) and selectYes shows it and goes back to
  the root; prices are UseItem::getBuyPrice (DQV's symbol name for the
  sale price), showMessage skips 0 (DQIV: -1), checkItemMoney is gone
  (the manager's sellOK), and after a sale the cursor steps back if the
  item was the last.
  src/ov027/shop/MaterielMenu_SHOP_SELL_ITEM.cpp (0x02188e08-0x02188fd0,
  vtable 0x0218A624, all 4 functions C): selling a member's item; DQV
  keeps one MenuItem and a navigator, the member and cursor in
  DqvMaterielMenuState, and starts the cursor after the equipped items
  (`active = equipped - page * 6; active = clamp(0, active, 5)`, the
  only spelling that matched). drawShopSellItemScreen takes a flag in
  DQV (ov019 0x0217BED8).
  src/ov027/shop/MaterielMenu_SHOP_WHO_SELL.cpp (0x02188fd0-0x021891ac,
  vtable 0x0218A640, all 5 functions C): who sells; no extra shop and no
  cancel item in DQV, the member goes to DqvMaterielMenuState, and a
  "nothing to sell" answer keeps its last message in message_ (shown
  when the window closes, then the root). cancel (DQIV's name for the
  choice) matched only with the cursor read into a local before the
  party's size (the later reads load it again). Its object
  gMaterielMenu_SHOP_SELL_ITEM is ov019's 0x0218421C.
  src/ov027/changegift/MaterielMenu_CHANGEGIFT_ROOT.cpp (0x0218966c-
  0x02189824, vtable 0x0218A678, all 7 functions C): the gift exchange
  (casino coins, func_0201cad4); its messages are GiftMessageData's
  (getMessage, a member placed after menuUpdate), DQIV's selectNo is
  written in menuUpdate, checkCoin no longer opens the window, and the
  leader search is gone. Objects in ov019: gMaterielMenu_CHANGEGIFT_ROOT
  0x02183E34, gMaterielMenu_CHANGEGIFT_SELECTGIFT 0x0218495C.
  src/ov027/changegift/MaterielMenu_CHANGEGIFT_SELECTCHARA.cpp
  (0x02189824-0x02189938, vtable 0x0218A694, all 5 functions C): who gets
  the gift; no cancel item, the member (as a signed char) goes to
  DqvMaterielMenuState, the choice opens gMaterielMenu_CHANGEGIFT_EQUIPCHECK
  (ov019 0x02183FB0), cancelChange asks through the root's getMessage.
  src/ov027/changegift/MaterielMenu_CHANGEGIFT_SELECTGIFT.cpp
  (0x02189938-0x02189b10, vtable 0x0218A6B0, all 6 functions C): the gifts
  are the shop manager's list (count, item, price); mode_ (0 too few
  coins, 1 chosen) decides what closing the message does. DQV's
  drawShopBuyScreen takes only a flag (ov019 0x0217BE4C);
  MATERIEL_CELECT_BUY is ov019's 0x0217D690.
  src/ov027/shop/MaterielMenu_SHOP_BUYMENU.cpp (0x02186980-0x02186c78,
  vtable 0x0218A560, all 6 functions C): the goods; no cancel item or bag
  counts, moving to another item resets the last one's quantity to 1,
  and the flags for the buy messages are ints (the message manager's
  buyItem takes ints in DQV: symbol renamed). checkBuy matched with the
  cursor read before the gold and `plural` declared before `battleUse`.
  The next menu is gMaterielMenu_SHOP_WHOSE (ov019 0x021851EC).
  src/ov027/shop/MaterielMenu_SHOP_WHOSE.cpp (0x021872dc-0x02187958,
  vtable 0x0218A598, all 12 functions C): whose bag gets the goods; no
  cancel item, a full member may make room (func_0201d320, func_0201d9cc),
  the gold check is against the cheapest item (getMinPrice), a sale that
  ends keeps its message in message_ (mode 8), and on map 155 a third of
  the purchases add item 0xB3 to the bag with a message (getBonus, new).
  The message manager's getItem and checkMoney take ints in DQV (symbols
  renamed); BUYMENU's 0x80 is DQIV's message_ (WHOSE sets it through
  `to:0x02185158 add:0x80`).
  src/ov027/shop/MaterielMenu_SHOP_EQUIPCHECK.cpp (0x02186c78-0x021872dc,
  vtable 0x0218A57C, all 9 functions C): equip what was bought at once?
  DQV leaves menuExecute and menuDraw to MenuBase (the vtable points at
  main's), keeps the voice in ctrlID_ (-1 for shop 33), and its
  checkMoneyMessage holds WHOSE's map 155 bonus (bought_). checkEquip
  takes an int (symbol renamed); func_0201cfc4 returns the member's
  equipment of a type. messageSetup matched with an if/else for mode_.
  ov027 is complete.
  src/ov027/changegift/MaterielMenu_CHANGEGIFT_EQUIPCHECK.cpp
  (0x021891ac-0x0218966c, vtable 0x0218A65C, all 11 functions C): handing
  over the gift: the bag takes it at once, a full member may make room,
  equipment can be put on at once (func_0201cfc4 takes off the old one),
  and the coins pay (func_0201cae0); showMessage takes two of the root's
  messages (both read before the window opens). The equip path matched
  with the new item's slot in a local.
  The medal king (DQV's own, names ours, include/ov027/DqvMedalKing.hpp):
  src/ov027/medal/DqvMedalKingGiveMenu.cpp (0x02189b10-0x02189ed8,
  vtable 0x0218A6CC, all 12 functions C): handing over the prize (equipped
  at once when the member takes it as it is, func_0201cfb4), then asking
  for another while the medals reach the first prize's price; and the
  helpers the other medal menus call (DqvMedalKing: getPrizeItem,
  getPrizePrice, canAfford, givePrize, showMessage from MedalMessageData,
  whose record's bit 0 picks a talk window). getPrizeItem matched with
  the state pointer read first.
  src/ov027/medal/DqvMedalKingMenu.cpp (0x02189ed8-0x02189fc0, vtable
  0x0218A6E8, all 4 functions C): the greeting (the medals counted, or
  none), then the prize list (ov019's 0x021848CC).
  src/ov027/medal/DqvMedalKingMemberMenu.cpp (0x02189fc0-0x0218a27c,
  vtable 0x0218A704, all 7 functions C): who gets the prize: the bag at
  once (giveToBag), a member with 12 items may make room (func_0201d320,
  func_0201d9cc), else the give menu (ov019's 0x02183EB4).
  src/ov027/medal/DqvMedalKingListMenu.cpp (0x0218a27c-0x0218a400,
  vtable 0x0218A720, all 4 functions C): the six prizes; enough medals
  lead to the member menu (ov019's 0x0218444C). The medal king's four
  menus and helpers are done; their ov019 objects are declared in
  DqvMedalKing.hpp.
- ov018 (the battle menus, DQIV's ov015): all 21 vtable symbols now start
  at their vtables (ov018's own references `add:0x8`, 2026-10-28).
  src/ov018/btl/BattleMenu_NGMESSAGE.cpp (0x02173ee8-0x02173f9c, vtable
  0x02177840, all 4 functions C): DQIV's menu with DQV's menu step call
  and setMessageLastCursor(false); the player control is ov018's
  0x02173F9C (still Ov018Singleton_02173f9c, as in MenuAPI.cpp), the
  member's name through func_0201d4f0. gBattleMenu_ACTIONMENU is
  0x021786F0 (its pageItem_ reached as `to:0x021786f0 add:0x80`).
  src/ov018/btl/BattleMenu_StadiumAbort.cpp (0x021714ec-0x0217150c,
  vtable 0x021776B4, all 4 functions C): DQIV's, with DQV's menu step
  call in draw only. Main's 0x02008E54 had this menuDraw's name from the
  DQIV import (a collision once the real one linked): it is func_02008e54
  again.
- ov019: the 26 vtable symbols of the menus not decompiled yet now start
  at their vtables too (ov019's references `add:0x8`, 2026-10-28).
  src/ov019/DqvMoneyMenu.cpp (0x0216f204-0x0216f228, vtable 0x0217EF40,
  all 4 functions C; DQV's own, name ours): only draws the gold window
  (drawMoneyWindow(-1, -1, 0)) unless hidden_; the three others are empty
  ARM functions, defined after menuDraw.
  src/ov019/DqvMemberNameMenu.cpp (0x0216f228-0x0216f370, vtable
  0x0217EF5C, all 5 functions C; DQV's own, name ours): names party member
  13 or 14 (g_MemberStore) with the name entry, refusing default,
  repeated or used names (DqvNameCheck). The switch on the entry's state
  matched with the cases in DQV's order 3, 4, 2 and the empty 0 and 1
  last. tools/name_refs.py rewrites some of ov019/symbols.txt's line
  endings: restore them from the file before (CRLF and LF lines mixed).
  src/ov019/DqvHeroNameMenu.cpp (0x0216f370-0x0216f494, vtable
  0x0217EF78, all 4 functions C; DQV's own, name ours): naming the hero
  for a new adventure (g_MemberStore[1]); then gMaterielMenu_LOAD goes to
  LOAD_WRITECHECK (LOAD_MODESELECT when cancelled). Same switch order.
  src/ov019/TownMenuMapCaption/TownMenuMapCaption.cpp (0x021742b8-0x02174334,
  vtable 0x02180048, all 5 functions C; from DQIV's ov016 file): the
  third part sits 3 px left, the caption texts are 0xe00001c2/c3, and
  the parameter array is declared (and zeroed) inside the if.
  src/ov018/btl/BattleMenu_TACTICSMENU.cpp (0x02174d88-0x02175164, vtable
  0x02177878, all 9 functions C): the members are the party's (func_0201d4f0)
  that grow (HaveStatus::isGrowType) and are not the hero; HaveStatus's byte
  0x20 is the tactics (battleCommand_). The member list is set to -1 by a
  loop, choosing a member reads its tactics first (memberPos_ > 0, DQIV
  had < 0), and choosing tactics always goes back to the root menu.
  playerIndex_ compares as int; the command is read before the call.
  src/ov018/btl/BattleMenu_TEST.cpp (0x02175164-0x021751e4, vtable
  0x02177894, data and s_param too): DQIV's file unchanged.
  src/ov018/btl/BattleMonsterNamePlate.cpp (0x021751e4-0x02175a5c, all 15
  functions C, with gBattleMonsterNamePlate): DQV's entries are 0x18 bytes
  (the monster's index first, a flag last). A monster whose record sets
  flags28 bit 0 gets its plate at rect[4], rounded up (adjustPosition takes
  the height and that flag); when plates with and without it are shown
  (mixed_), alignHeight lines them up; makeSortList puts those plates
  last; changeHeight moves a plate up with raisePlate. getMonsterData is
  never called. Needs #pragma ipa file: without it the three local
  arrays' initializers land in .rodata in source order, DQV has the last
  one first. The local arrays are set by an initializer and a loop.
  src/ov018/btl/BattleMenuJudge.cpp (0x0217331c-0x02173768, all 20
  functions C, with gBattleMenuJudge): members through func_0201d4f0 and
  func_0201d51c (the battle status); the setItem functions read the
  member's status without using it; setItemPartyAll sets the target to
  -1; judgeBattleArrayChange asks func_0201cb28(1) (main's
  0x020218e0 had this name from the DQIV import: renamed back);
  isCommandingPlayer first refuses a member whose side has time stopped
  (StatusTimeStop and characterType_ == data_02093f94, read by a small ARM
  function at the end of the file; the type goes in a local first), then
  DQIV's checks with StatusRest for DQIV's Path1 and no playerIndex_ test
  with minadeinFlag_. The player control singleton (Ov018Singleton_02173f9c,
  DQIV's btl::BattleMenuPlayerControl) is now declared once in
  BattleMenu.hpp, so getPlayerIndex links.
  src/ov018/btl/BattleMenu_MAGIC.cpp (0x02173768-0x02173c7c, vtable
  0x021777EC, all 8 functions C): the member's status through
  func_0201d4f0, its name set for the messages (0xc3b73 cannot cast,
  0xc3948 for action 0x12 when func_02033150, DQIV's isExecMinadein, says
  no); enemy targets moved to selectEnemyTarget (our name), which opens
  two of DQV's menus, gBattleMenu_ov018_02178b1c and
  gBattleMenu_ov018_02177f08 (its magic position and index at 0x84 and
  0x88; DQIV's MAGIC2ENEMY had them at 0xEC and 0xF0). menuSetup reads the
  magic before splitting the position into page and row. The player
  control's targetChara_, activeItem_, activeMagic_ and get/setMagicPosition
  are declared now (DQIV's offsets).
  src/ov018/btl/BattleMenu_ov018_02177f08.cpp (0x02173c7c-0x02173d78,
  vtable 0x02177808, all 4 functions C; DQV's own, names ours): the
  confirmation shown with the spell's enemy list (gBattleMenu_ov018_02178b1c,
  DQIV's MAGIC2ENEMY less one word: touchRect_ at 0xF8). Cancel goes back
  to the magic menu and sets the list's 0xF4; OK casts on the listed
  group. drawMagicOnEnemyMenu takes no group in DQV.
  src/ov018/btl/BattleMenu_MAGIC2PARTY.cpp (0x02173d78-0x02173ee8, vtable
  0x02177824, all 5 functions C): DQIV's with DQV's party accessors; for
  Zaoral or Zaoriku (isReviveMagic, our name, early returns) the cursor
  starts on the first fallen member.
  src/ov018/btl/BattleMenu_ITEMUSE2PARTY.cpp (0x02173178-0x0217331c,
  vtable 0x021777D0, all 5 functions C): the same changes for items: the
  member and item come from the player control, and for the Yggdrasil
  leaf or item 0xA5 (isReviveItem) the cursor starts on a fallen member.
  gUnkBattleMenu_0216cf44 (DQIV's ITEMUSEEQUIP) is 0x0217843C and
  gBattleMenu_ITEM 0x02178594.
  src/ov018/btl/BattleMenu_ITEMUSE2ENEMY.cpp (0x02173038-0x02173178,
  vtable 0x021777B4, all 8 functions C): rewritten in DQV like the spell
  confirmation: the enemy list is gBattleMenu_ov018_02178b1c, this menu
  only confirms (decide, select, checkCancel, setItem: our names); the
  header now has DQV's layout (activeChara_ 0x148, activeItem_ 0x14C,
  closed_ 0x160). drawItemUseOnEnemyMenu takes no group.
  src/ov018/btl/BattleMenu_ITEMUSEEQUIP.cpp (0x02172bc4-0x02173038, vtable
  0x02177778 and its menu data, all 9 functions C): DQIV's with DQV's
  accessors; the two buttons side by side (LEFT and RIGHT, DQIV UP and
  DOWN); the curse sound wait is data_020c3d30 (unk_20, then
  unkfunc_dqv_02030a84); DQIV's empty unkfunc_0216d0ec is gone; equipping
  only asks func_0201cf2c (no curse messages here); an enemy target opens
  gBattleMenu_ITEMUSE2ENEMY and the list gBattleMenu_ov018_02178b1c.
  gBattleMenu_ITEMUSE2PARTY is 0x02178240, gBattleMenu_ITEMUSE2ENEMY
  0x0217884C.
  src/ov018/btl/BattleMenu_ITEM.cpp (0x0217273c-0x02172bc4, vtable
  0x0217775C, all 6 functions C): DQIV's with DQV's accessors; enemy
  targets as in ITEMUSEEQUIP; isSelectEquipEnable returns
  func_0201cfb4's int.
  src/ov018/btl/BattleMenu_ATTACK.cpp (0x02172670-0x0217273c, vtable
  0x02177740, all 5 functions C): rewritten in DQV as the attack's
  confirmation shown with gBattleMenu_ov018_02178b1c (decide: our name);
  drawAttackTargetMenu takes no group.
  src/ov018/btl/BattleMenu_ARRAY_CHANGE.cpp (0x0217212c-0x02172670, vtable
  0x02177724, all 7 functions C): DQIV's with func_0201ca40(6) and DQV's
  party accessors; nothing is drawn while a message is open; a new order
  where every member in front is down or paralysed is refused (message
  0xc3d50); the player control clears its monster groups itself
  (clearTargetMonsterGroup). #pragma ipa file puts the two arrays'
  initializers in DQV's .rodata order. gBattleMenu_ARRAYMENU is
  0x02178060.
  src/ov018/btl/BattleMenu_ARRAYMENU.cpp (0x02171920-0x02171bc0, vtable
  0x021776EC, all 7 functions C): func_0201ca40(6); choosing a page goes
  through selectArray, which asks judgeArray (formation change needs
  judgeBattleArrayChange; with the carriage, func_0201cb74,
  judgeArrayInCarriage looks at the leader's status 0x23; the "all"
  page needs two members that grow) and shows 0xc3b71 when refused. The
  grow check is read through a HaveStatusInfo inline (its address is
  info+0xD1, not haveStatus_+0x15). gBattleMenu_ARRAY_CHANGE is
  0x02178C8C, gBattleMenu_ARRAY_ALL 0x021789B0.
  src/ov018/btl/BattleMenu_ARRAY_ALL.cpp (0x02171bc0-0x0217212c, vtable
  0x02177708, all 13 functions C): reworked in DQV: members whose
  haveStatus_.type_ is 3 keep their place in front (fixedNum_ at 0x30
  moves the items to 0x98 and 0xFC); the carriage counts while
  func_0201cb74 and the leader is not under status 0x23
  (isCarriageUsable); cancel takes back the last pick (removeLast);
  decide refuses an order where nobody in front can act (canAct,
  message 0xc3d50) and goes back to the root menu. ChangeParty only
  passes the order to func_0201cc10. Names after menuUpdate are ours;
  drawSpells declares actionCount before chara (DQIV's order) for the
  stack slots.
  src/ov018/btl/BattleMenu_ACTIONMENU.cpp (0x0217150c-0x02171920, vtable
  0x021776D0, all 10 functions C): no attack by touching the enemies (no
  menuItem_ input); the menu is drawn at 0x1D0 instead of 0xF0 when the
  player control's record for the member says so (records_ at 0x18, 20
  bytes each); a weapon that strikes a group or all (items 0x17, 0x35-0x37,
  0x3D: isAllTargetWeapon, our name) attacks without the enemy list,
  otherwise the list (gBattleMenu_ov018_02178b1c) and gBattleMenu_ATTACK
  open; magic starts on the first battle spell (getUseActionNum's
  out-parameter); messages 0xc3d61 (member type 5), 0xc3b75, 0xc3b7b.
  gBattleMenu_NGMESSAGE is 0x02177D64, gBattleMenu_ATTACK 0x02177E80.
  src/ov018/btl/BattleMenuSub_HISTORY.cpp (0x02171418-0x021714ec, vtable
  0x02177698, all 4 functions C): DQIV's with the party's size read once
  (func_0201cb28(2)); the history starts shown and updating.
  src/ov018/btl/BattleMenu_ov018_02177f94.cpp (0x02171294-0x02171418,
  vtable 0x0217767C, all 5 functions C; DQV's own, names ours): the icon
  row the monster-join menu opens (object 0x02177F94: the static
  constructor stores vtable 0x0217767C there; it was first named after
  0x02177DBC by mistake): a paged row of five icons, the first plus one
  per member of type 5 (counted over the carriage-out members and
  func_0200c8cc); it keeps the monster from func_ov000_0212a734 and its
  record's byte 0x1E and hands the pick to the player control.
  src/ov018/btl/BattleMenu_ROOT.cpp (0x02174b08-0x02174d88, vtable
  0x0217785C, all 4 functions C): always the four commands (no
  isSimpleMenu_; drawBattleRootMenu takes nothing); the cancel wait sets
  its flags before clearing the result; formation and tactics checks
  through DQV's accessors with messages 0xc3d3d and 0xc3d3f; running away
  closes the menus and calls func_ov000_02135b08(func_ov000_02133f70(), 1)
  (DQIV's BattleActorManager2 setEscape, it seems). gBattleMenu_TACTICSMENU
  is 0x02178E5C.
  src/ov018/btl/BattleMenu_ov018_02178b1c.cpp (0x02175c4c-0x02175f74,
  vtable 0x02177D14, all 8 functions C; DQV's): the enemy list that
  stays under the attack, spell and item confirmations (they set its
  closeRequest_, and it closes itself on its next update). From DQIV's
  MAGIC2ENEMY: its cursor loops are now nextTarget and prevTarget (while
  loops), cancel only closes it, OK does nothing here; enableSE_ is off
  on both items. drawEnemyListMenu (0x0217008C) is DQV's. symbols.txt
  listed data_ov018_02177d14 twice (the old "multiply defined" warning):
  one line is now the vtable, the other is gone.
  src/ov018/btl/BattleMenuPlayerControl.cpp (0x02173f9c-0x02174b08, its
  .rodata and gOv018Singleton_02173f9c, all 24 functions C): DQIV's
  BattleMenuPlayerControl as DQV has it (still named Ov018Singleton_02173f9c):
  0x3A4 bytes, per-member Records (character, type-5 flag, the two history
  lines, the chosen item, the target group) at 0x14 and Status blocks
  (condition message, change, HP, MP, level, HP colour) at 0x64, then three
  0x100 buffers for disguised monsters' names, which the history points to.
  The history follows its members when their order changes (sortHistory,
  our name: a Record copy-initialized, then assigned, which is why one copy
  is a block copy and two are member-wise); condition messages come from
  two local tables chosen by HaveStatus::unkfunc_dqv_0200d5f8 and
  unkfunc_dqv_0203f064; the magic position lives in haveStatus_.unk_21.
  Matching notes: setUseItemHistory keeps DQIV's stores in both branches
  (tail-merged, the next statement starts a block); isFlashCondition's case
  1 returns isEnable's own result when it is 0; getTargetGroup's group is
  an int.
  src/ov018/btl/BattleMenu_MonsterJoin.cpp (0x02170d0c-0x02171294, vtable
  0x02177660, all 9 functions C; DQV's own, names ours): the scene after a
  battle where a monster asks to join (gBattleMenu_ov018_02177dbc, opened
  by MenuAPI::openBattleMenuOv018). A state machine in two halves:
  updateMessage shows each state's messages (0xc3d21/0xc3d22 the
  question, 0xc3cb6.. the outcomes) and returns 0 when the state should
  move on; updateState decides: room in the party or the wagon
  (func_0200c8cc counts the wagon), else the icon row
  (gBattleMenu_ov018_02177f94) picks a member of type 5 to leave or the
  monster itself goes to the keeper (func_0203ea48). The 3D monster is
  BattleMonsterDraw2's (ov000 calls through extern "C" for now).
- ov019 menu look-ups (2026-10-28): src/ov019/menu/MenuDataCommon.cpp
  (0x02178bd8-0x02178d6c, .rodata 0x0217de50-0x0217de98, all 6 functions
  C): DQIV's main MenuDataCommon moved to overlay 19 with DQV's message ids
  (root menu kinds and names, item use commands, the high/low and church
  commands, and DQV's unkfunc_dqv_ov019_02178c50, a command's message in
  one of four menus). getEquipKind and its table (0x02178d6c, 0x0217de98)
  are the next file's: mwcc puts a TU's .rodata objects in size order
  (smallest first), so its 20-byte table cannot follow the 24-byte ones in
  one file. The three tables in DQIV's order (kind, name, use) give DQV's
  (name, kind, use).
- mwcc's object order under `#pragma ipa file` (worked out on
  MenuTemplate_materiel, reproduces a 39-function TU exactly): a list of
  every `static` object in declaration order (static locals, file statics,
  static consts, the guard word of a dynamically initialised static right
  after it), then the non-static `const int` locals (also .rodata objects)
  by function, last function first; the list is reversed and heapsorted by
  size (max-heap, ascending), and each section takes its objects in that
  order. mwld -dead drops an unreferenced .rodata section, so the ROM hides
  the const locals while they still steer the order. (BookCamera's .bss
  needed the rule for `static const` scalars: "Object order, the full
  model".)
  Two more rules, found on MaterielMenuDrawExtra: string literals in an
  initializer are created while parsing and sort with the statics; string
  literals in code are created at code generation and follow the sorted
  objects in their order of use. And heapsort compares sizes only, so the
  sort's path depends only on the sequence of sizes: with file statics the
  labels can be placed freely inside each size class, and only the fixed
  objects (literals, local initializers) constrain the size sequence.
- main materiel drawing helpers (2026-10-28):
  src/main/menu/MaterielMenuDrawExtra.cpp (0x02029fa4-0x0202a4bc, .rodata
  0x0208d9b8-0x0208d9e4, .data 0x02096250-0x02096720, all 12 functions C):
  DQIV's ov016 file in main without the poker pages; the fight stadium's
  bet digits, the diary slot (drawJournalSlot) and the quick save's slot
  (unkfunc_dqv_0202a274) are DQV's, the order letters are \xff\xfe\x21\xff
  and up. 20 parts lists, 8 of them DQV's. drawMessageColumn is dead but
  its list stays; a dead unkfunc_unused_1 keeps the four const locals of
  .rodata. The lists' definition order was found with the size-sequence
  search above (scratch dt/mmsizes.py in the side session).
- ov019 materiel menu layouts (2026-10-28):
  src/ov019/MenuTemplate/MenuTemplate_materiel.cpp (0x0217ce70-0x0217d800,
  .data 0x02181ffc-0x02182eb4, .bss 0x02186728-0x02186730, all 34 live
  functions C): DQIV's ov016 MenuTemplate_materiel with DQV's values
  (HI_AND_LOW x 104, the picture book's columns 24/136, BET_COIN steps of
  8); YESNO_BUTTON, PAGE_2x1, CELECT_SELL, CHENGEGIFT_5x2, the shop arrows,
  SelectSex and SelectAetas are gone; ten templates are DQV's
  (unkfunc_dqv_ov019_*, and suretigaiSelectChiaus at 0x0217d790, which
  ov025 calls). The keyboards' keyX stays a static const array (its
  .rodata is unreferenced and dropped). Five functions are dead with
  their tables kept: MATERIEL_SEXUALITY (between 0217d53c and 0217d574),
  MATERIEL_CANCEL, surechigaiViewCommand, DQIV's suretigaiSelectChiaus
  (unkfunc_unused_suretigaiSelectChiaus) and surechigaiSelectSkill (last);
  with X/W/H const locals in 0217d7c8 and 0217d7e4 these give the .data
  order (720 such layouts fit, this one keeps DQIV's order and
  constants like DQIV's templates; scratch dt/search6.py in the side
  session). MATERIEL_ICON32_5x2 (0x0217d6ac) was called as
  unkfunc_dqv_ov019_0217d6ac in ov027 and ov031. ov012's and ov028's
  references to 0x0217cf49/65/c5 and 0x0217d7c9 were ambiguous
  (overlays(18,19)): pinned to overlay 19, else the linker dropped them.
- main name entry (2026-10-28): src/main/menu/MaterielMenu_NameEdit.cpp
  (0x0202a4bc-0x0202acd4, vtable and the "@" + full-width space string
  0x02096720-0x02096740, .bss 0x020c3580-0x020c3bcc, all 24 functions C):
  DQIV's MaterielMenu_NameEdit rewritten by DQV. The entry no longer opens
  the next menu: finishNameEdit(state) ends the keyboard, closes and leaves
  g_nameEditState (2 cancel, 3 a bad name, 4 done) for the menu that
  opened it (ov019's hero and member names, ov025's envoy, ov032's
  rename, which read it as data_020c3580 before). DQV's layout: the
  keyboard at 0x94 (0x14 bytes, DQV's own, not decompiled yet: its
  functions from 0x0202acd4 are named by address), closed_ at 0xA8 and
  keepOnEmptyCancel_ at 0xAC (DqvMemberNameMenu set it as keyboard_.type_).
  New: a name can start from a text (unkfunc_dqv_0202ac30, UTF-8 into
  codes), the name comes out through Utf8Iterator with DQV's special
  characters (0x24d5.. to 0x80..), the (han)dakuten keys replace the last
  character (unkfunc_dqv_0202a8e4), the name length is 4 in Japan and 8
  elsewhere. Callers now use DQIV's names (setTownNameMode, setMessageMode,
  clearName, getNameUTF8). The globals sort as statics under ipa file:
  DQIV's order with DQV's g_nameEditState last gives DQV's .bss (the
  vtable joins the sort at the end of the file); the char buffers each
  get a section of their own, in declaration order. Matching notes:
  buildKeyLabels declares its loop counter before the label pointer;
  validateName reads the code into a local before comparing it with the
  keyboard's space code; unkfunc_dqv_0202ac30 walks the text as unsigned
  bytes and ORs in the shifted byte in an if/else (merged tails).
- main name entry keyboard (2026-10-28): src/main/menu/NameEditKeyboard.cpp
  (0x0202acd4-0x0202b8b0, all 34 functions C): DQIV's ov016
  NameEditKeyboard rewritten by DQV in Thumb. The keys and characters come
  from the dq5ds_keytable/keydata files (KeytableRecord: code, the right,
  up, down and left neighbours' ids, id, type; KeydataRecord: UTF-8 code
  and a 16-bit id; inline get() added to the eight LevelData classes): two
  pages each (Japanese ROM: hiragana and katakana, else the alphabet and a
  second page; page_ at 0x04, japanese_ at 0x08). Every accessor picks one
  of four files by japanese_ and page_. New in DQV: the dakuten and
  handakuten keys (a marked character's id is +100 or +200;
  getUnmarkedId, getMarkedId, unkfunc_dqv_0202b0f4 gives the code after
  the mark, unkfunc_dqv_0202b1c4 the key), unkfunc_dqv_0202b040 finds a
  code's key on either page (it leaves the page switched), isTextKey (keys
  labelled with their text). Names other than DQIV's are ours. Matching
  note: isTextKey compares getKeyChar(code) with an inline getSpaceCode():
  with the field itself mwcc loads it after the call.
- main move-to-target action (2026-10-28):
  src/main/town/TownActionMoveToTarget.cpp (0x02029bcc-0x02029eac, .init
  0x0208b96c, .ctor 0x02092ea4, .data 0x02096200-0x02096234, .bss
  0x020c3520-0x020c357c, all 7 functions C): DQIV's ov000 file in main and
  Thumb. DQV reaches the party through cmn::GameManager's PlayerManager
  (kept in player_ at 0x04; virtuals 0x1C-0x38, three of them added to
  PlayerManager.hpp) instead of TownPlayerManager, and keeps the start
  position (startPos_ at 0x14). It also defines the empty
  cmn::ActionBase::unkVirtual_0c, so ActionBase's vtable (0x02096204) is
  this file's. 0x02029eac (a tail call to cmn::MoveBase::setup, not
  referenced) is left out. References into the vtables and gMoveToTarget
  from main, ov001 and ov005 now name them with add: (four lines in
  ov005's relocs.txt).
- main casino machine entry (2026-10-28): src/main/menu/MaterielMenu_SlotEnter.cpp
  (0x02029eb4-0x02029fa4, vtable 0x02096234, machineSelect_ 0x020c357c,
  all 7 functions C): DQIV's file with DQV's minigame start (DQV's global
  data_0209d6cc, g_cmnPartyInfo.unk_dqv_9c) and the coin of the machine in
  the question (unkfunc_dqv_02029f78: 1, 10 or 100; machine 0 is 100).
  The header's inline menuDraw and menuExecute are emitted here in ARM
  (0x02029f9c, 0x02029fa0).
- ov019 materiel screens (2026-10-28): src/ov019/menu/MaterielMenuScreens.cpp
  (0x0217be3c-0x0217c5ac, .rodata 0x0217e340-0x0217e3a8, .data
  0x02181ce4-0x02181ffc, all 39 functions C): DQIV's ov016 screens (shop,
  church, bank, casino, picture book) with DQV's drawing, and DQV's own
  (slime race, tag mode, envoys, member lists; unkfunc_dqv_ov019_*). The
  drawing helpers in ov019 (0x02178ff8..0x0217bd14) and main
  (0x0201b158..0x0201c084) are not decompiled yet and are called through
  extern "C" by address. 13 DQV part lists; their order was found with the
  size-sequence search (the string, local initializers and the dead
  function's const local are fixed). unkfunc_dqv_ov019_0217a464 takes
  (member, y): ov032's call passes 0 (mwcc reuses the 0 of the ldrsh
  index), same code. The picture book's screens are DQIV's
  drawMonsterBookScreen() and drawMonsterBookDetailScreen(monster) (ov009
  calls them by name now). ov012's and ov034's references to 0x0217c0a1
  and 0x0217c0e9 were pinned to overlay 19.
- ov018 battle menu drawing (2026-10-28 evening, ov019 side session):
  src/ov018/btl/BattleMenuDrawCommon.cpp (0x0216f204-0x0216fff0, .rodata
  0x02176484-0x0217659c, .data 0x02176980-0x021772ac): DQIV's helpers with
  DQV's message ids (0xe000....), the members through func_0201d4f0 and
  func_0201cdc8, Ov018Singleton_02173f9c's status blocks through three
  inlines (getCondition, getHPColor, isConditionChange: DQIV's names), the
  0x100 command (the monster command), a cursed item marks a member like a
  spell, and DQV's status screen blocks (drawBattleStatusPage, -Main,
  -Ability, -Items, -Spells: names ours). getBattleHpColorIndexByHp takes
  (hpMax, hp). The NPC level lists stay in the data (no live code uses
  them): a dead unkfunc_unused_12 references them and holds two message
  tables. drawBattleStatusAbility is parked (12 halfwords: DQV keeps hp and
  hpMax's stack homes in order with the param stores; asm under #else, its
  two local initializers as named static consts at the same parse place so
  .rodata keeps its order). 28 of 29 C.
  src/ov018/btl/BattleMenuScreenDraw.cpp (0x0216fff0-0x02170d0c, .rodata
  0x0217659c-0x021765fc, .data 0x021772ac-0x02177660, .bss s_param): all 30
  C. drawBattleStatusScreen (0x021705C0, name ours): the monster-join scene's
  status screen, paged (the stored member first, then the members of type
  5); the stored member's values come from g_MemberStore. Matching notes:
  unsigned short locals for strength/protection before the call (the
  values are read before the getter calls); the declaration order of
  locals decides which ones get stack slots (first declared, higher slot).
- mwcc's static order, checked again (scratch/o19/heapmodel.py, relabel.py,
  mcheck2.py in the ov019 worktree): creation list = file statics in
  declaration order (an unreferenced static is dropped by mwcc and takes no
  part), then each function-level object (local initializer arrays,
  initializer strings, static locals name$N, const int locals name$N) in
  creation-number order; strings made at code generation take no part.
  Reverse it, heapsort ascending by size, split by section. A static or
  dead function placed between functions moves its objects to that place
  in the list. scratch/o19/c/anneal2.c searches the declaration order (C,
  much faster than Python) when the fixed objects must come out in a given
  order; identical-content objects may be swapped (give them one rank).
- Repeated DQV idioms (ov018/ov019 draw files): `int a[N] = { V };` then a
  loop setting every element to V (emits the initializer's stores or copy,
  then the loop; V is 0 or -1); a chain `a = b = c = 0;` stores the last
  one first; in a switch whose cases set a parts pointer and params, the
  pointer is assigned first in DQV's source (it loads earlier).
- Under `#pragma ipa file` a file static is created where it is declared,
  between the objects of the functions around it (tested with two small
  files: a static moved from the top to between two functions changes the
  .rodata order exactly as the model says). An initializer's string is
  created just before its array; a static local `name$N` at its
  declaration. Init strings each get their own .data section, emitted
  before the file's main .data (sorted like the rest); code strings come
  after it, in code order.
- `dss::clamp` with a computed middle argument: DQV writes the value into a
  variable first and reuses it for the result,
  `int count = 0x40 - top; count = dss::clamp<int>(0, count, 8);`
  (DQV materialises the constant in r0 and subtracts into r1; the
  one-expression form gives `movs r1; subs r1, r1`). Not every site: ov019's
  drawTagModeTenantList keeps the one-expression form.
- ov019 MaterielMenuDraw (0x02178ff8-0x0217be3c) is PARKED, not linked
  (2026-10-29): all 61 functions compile to DQV's code (56 in C, 5 as asm
  parks: drawCharaItemNames, drawItemPage, drawMonsterBookPage, 0217ba68,
  0217bc54), only the data order is left. Work in the ov019 worktree:
  scratch/o19/MaterielMenuDraw.parked-wip.cpp (the source; now
  src/ov019/menu/MaterielMenuDraw.cpp), scratch/o19/MaterielMenuScreens.new.cpp
  (calls the functions by name; now MaterielMenuScreens.cpp), scratch/o19/delinks.wip.txt
  (the temporary entry; the three stayed in the ov019 worktree), uncommitted header
  edits there (LevelData.hpp MeisanhinRecord bits, DqvSaveTargets.hpp,
  DqvTally.hpp pairIndex_ unsigned, DqvGlobal.hpp data_020de3bc). The data
  search: scratch/o19/c/gen3.py writes mmd4_in.txt (fixed objects with
  DQV ranks and owners, the 116 lists with their only user and allowed
  positions), anneal9.c searches the creation list, why6.py lists what a
  state gets wrong, finalize.py rewrites the source from a found state
  (apply8.py: lists as globals declared extern at the top and defined
  between functions, or static locals of their user) and re-parks;
  check8.py compares an object with DQV. Model facts checked on small
  files and on whole-file builds: a file static or global is created where
  it is defined (ipa file), a static local at its declaration, a `const
  int` local at the very end (wherever its function is); twins (same
  content) are NOT interchangeable when their functions reach them base +
  offset or through their own literal pool (rank by the referencing
  function). Best state so far: 2 wrong pairs (14 runs, about an hour).
  Ideas left: more freedom inside functions (initializers in other blocks
  that do not change the stack), longer or smarter search (exact solver).
- ov019 town menus (2026-10-29, branch ov019-2): TownMenuPlayerControl,
  the item menus (SelectCommand, SelectTargetChara/Item, ITEM_CHECKTARGET,
  ITEM_EQUIPCHECK, ITEM_USE, SelectChara, DqvItemUseMenu), TownMenu_ROOT,
  MAGIC_ROOT/CHARSELECT/MOVE and DqvMagicSpellMenu, STATUS, OPERATION
  SHIFT_PARTY and TACTICS, DqvItemSortMenu, DqvEquipMemberMenu,
  TownMenuItemUseManager, MaterielMenuPlayerControl, DqvMenuSelection.
  Each menu is its own file with its vtable as .data (claimed by hand:
  scratch/o19/addvt.py); the objects are the static initializer's.
  - DQV's player controls share a base, DqvMenuSelection (ov019 0x0217D800
    clears it): member_, page2_, index_, targetMember_, targetPage_,
    unk_0a (the town spell). DqvMaterielMenuState is DQIV's
    MaterielMenuPlayerControl.
  - DQV's town screens read the player control themselves: most
    drawXxxScreen take no arguments or (messageOpen, page).
  - A loop with calls in it keeps its counter in our build when the
    function is busy elsewhere; DQV's lost it. In MAGIC_CHARSELECT the
    message's stat_ read into a local (`int stat = g_TownMenuMessage.stat_;`)
    was enough to free it.
  - An argument evaluated before getSingleton() (`x; bl getSingleton;
    strh x`) is an inline setter (setTargetChara, setMember,
    setTargetMember); a byte cast in it is the setter's parameter type.
  - `return` and `break` to the same end are different labels for mwcc's
    branch chaining: a far conditional `return` gets its own `beq; b end`
    while a `break` chains to another case's `b end` (DqvItemUseMenu's
    resultItem).
  - UseActionParam has a member at 0x428 with an out-of-line empty
    constructor and destructor (main 0x0203CEC0/C4, DqvUnk0203cec0); with
    no destructor of its own declared, mwcc calls the member's directly at
    scope exit, as DQV does (an empty `~UseActionParam() {}` is never
    inlined and calls an out-of-line D1).
  - The item menus' message copy is DQIV's PlayerItemInfo::usePlayerItem
    loop, kept twice in DQV (ITEM_USE and DqvItemUseMenu, slightly
    different); `#pragma ipa file` gives their local initializers DQV's
    .rodata order.
- tools/idiff.py prints Thumb `muls` with its operands in either order for
  the same encoding; a diff of only `muls` lines is no difference (trust
  fpair's halfword count).
- Next candidates (2026-10-28 night, from a fresh tools/compare_dqiv.py and
  scratch/rank_exact.py): TextHook's neighbour MenuInstances (0x0201a874)
  is still blocked (see above).

### Slime Touch (ov002) notes

- ov002 is Slime Touch (DQV's own minigame; files SlimeTouch/..., debug
  parameter names nextStage, slimeScale, bonusStage, ...), not DQIV's
  wireless overlay: main's DqvWirelessPart (0x02042cbc, named before this
  was known; the class name stays) loads overlays 2 and 19 and runs it
  with a 0x80000-byte heap. Built like the slime race (ov003): about 60
  of its functions are byte for byte the race's helpers (heap, touch
  input, file loading, sprites, bssa animations, textures, the fade;
  `python scratch/ov002/sim.py OURS.s THEIRS.s 0.7` compares two
  llvm-objdump listings by instruction shape; scratch/ov002/ovasm.sh
  disassembles an overlay's gap), in another order. Files, from the
  data: one big file 0x02128060-0x0212dd3c (its last function the empty
  constructor its static initializer passes to __cxa_vec_ctor; .data 0x0212e2c0-0x0212f1f4,
  .bss 0x02133a20-0x02135288, the .init), a parameter-table file
  0x0212dd3c-0x0212e170 (.data 0x0212f1f4-0x02133a10: names and Shift-JIS
  labels first, then the tables), and the entry file.
- ov002 SlimeTouchEntry (0x0212e170-0x0212e280, .data
  0x02133a10-0x02133a20, .bss 0x02135288-0x021352f0, 5 functions,
  2026-10-29): start (heap, size, parameters; the task, {1} in .data, is
  stepped twice), the frame step (the part's draw), the part's execute,
  end, the parameters back. The parameters are SlimeTouchParam (0x5C,
  include/ov002/SlimeTouch.hpp; main's part reads 0x0C, 0x10 and the 17
  words at 0x18). The bss ends at a symbol of its own (0x021352f0, added
  by hand: port_tu adds none at a section's end). The start is parked
  (in-place clear, docs/TODO.md).
- ov002 SlimeTouchParam (0x0212dd3c-0x0212e170, .data
  0x0212f1f4-0x02133a10, 9 functions, all C, 2026-10-29): the generated
  parameter tables and their accessors (names ours): 30 board objects
  (an English id, two numbers and a record: a Japanese label such as
  yakusou, the medicinal herb, an item id, two numbers, a time range in
  seconds), the stages (1-99, then 5000-99000; 35 words each: weights of
  the 20 and of the 3 objects that can appear, times, ...), a 4x6 table
  and the two object lists. The data is made by scratch/ov002/gen_tub.py
  from the ROM. Findings:
  - this file needs `#pragma explicit_zero_data on`: DQV keeps its
    zero-filled objects (the empty name, an 8-byte zero object) in .data;
    without it mwcc moves them to .bss. The big file has zero words in
    .data too (0x0212e2c0, 0x0212e3e0-0x0212e3ec, 0x0212e6f4), so the
    overlay was probably built with it.
  - the names come before the tables, shortest first: defined after the
    functions (the tables declared extern above them), each char array
    gets its own section in definition order, ahead of the one section the
    variables share (scratch/ov002/secorder.py prints a test file's
    sections in link order; scratch/so/mwtest.py sorts by offset only and
    cannot show this).
  - the stage lookup counts 1-119 over a 1-based pointer
    (`g_slimeTouchStages - 1`); `&table[i - 1]` is not strength-reduced
    and `i` from 0 gives other constants.
  - an index check against `sizeof(table) / sizeof(table[0])` is an
    unsigned compare (bhs).
- ov002 SlimeTouch (0x02128060-0x0212dd3c, 158 functions, 2026-10-29):
  generated by scratch/ov002/gen_st.py from st_head.cpp (types),
  st_bss.txt (the .bss), st_data.cpp (the .data, from gen_data.py) and
  st_special.cpp (`//@ADDR MANGLED` bodies; a first line `// NONMATCHING`
  parks one). 110 C, 8 parked, 40 asm. Findings:
  - mwcc pools a file's statics: they are reached from the .bss start plus
    an offset, but an address taken (`&s_heap`) loads its own symbol. Until
    the statics are defined in the unit, the functions that take one wait.
  - the game state per player (data_ov002_0213408c, SlimeTouchGame) is 17
    pieces of 0x7C bytes (SlimeTouchPiece) and the stage at 0x83C; the
    getter (0x02128fe0) returns it for every player number: a `switch` with
    one case (an `if` merges the two returns).
  - `kind == 0 || kind == 1` with an early return becomes one unsigned
    compare; DQV's two compares come from `if (kind != 0 && kind != 1)`
    around the body (or a switch).
  - an abs stored back unconditionally (`rsbmi` then `str`) is
    `x = x < 0 ? -x : x`; an `if (x < 0) x = -x` stores under the
    condition.
  - fields read before an `if` and used inside it (piece->unk_60/64 for
    the effect) were locals read before the test.
  - `0x0212d754`/`0x0212d790` are NNS_G3dPlttLoad/NNS_G3dTexLoad with
    transfer tasks (func_02072884); the 4x4 texture's two data pointers
    are locals before the address, as in NitroSystem's source.
  - the unit defines NNS_G3D_NO_CHECKS: its model lookup (0x02128d2c) has
    no NULL checks.
  - the statics are in the unit since 2026-10-29 (110 C functions then).
    .bss: scratch/ov002/st_bss.txt lists DQV's objects (sizes ascend, as
    mwcc's sort leaves them); gen_st.py inverts the sort (it runs the
    heapsort on the sizes, places each object where the sort takes it
    from, reverses) and declares them before the first function, so the
    layout came out right on the first build. An object whose address is
    taken is still reached by its own literal, the rest from the first
    object plus an offset, as DQV does. The text buffer at 0x02135268
    comes after the sorted ones: it is declared after the first function.
  - .init: `__cxa_vec_ctor` over 8 objects of 8 bytes with 0x0212dd38 (an
    empty function) is SlimeTouchTouch's inline constructor; its
    out-of-line copy lands at the end of .text, where DQV has it.
  - .data: scratch/ov002/gen_data.py writes st_data.cpp from the ROM and
    its relocations; it goes after the first function (creation order,
    no sort). Every array of 1-byte elements gets a section of its own,
    the other objects share one, and the sections come in the order they
    are made: the first shared object (s_settings, 0xA0 bytes without
    pointers) must come before the strings, so its 14 name pointers are a
    separate table after them (s_debugNames); tables that point at later
    tables need those declared first (the four animation lists are
    globals for that). `#pragma explicit_zero_data on` keeps the zero
    objects in .data. Constant entries of a table in the shared section
    are reached from s_settings plus an offset (s_texFiles[5] at +0x46C).
  - three functions call a getter and drop the result (0x02129030 and
    0x021298b0: the player's state; 0x0212b820: a piece's index): written
    as plain calls with a comment, perhaps a debug print compiled out.
  - a state range test as `sub; cmp #2; bhi` is `(unsigned int)(state - 1)
    <= 2` (0x0212a61c); `>= 1 && <= 3` gives two compares, a switch with
    three cases a compare chain. `k == 1 || k == 2` around an else becomes
    one unsigned compare; DQV's two compares came from a switch (0x0212b42c).
  - the four animation lists are one 9x4 table (g_slimeTouchAnimFiles):
    0x0212b42c walks them as one.
  - a parked function keeps DQV's name (func_ov002_ADDR): C callers must
    call that name, declared in st_head.cpp's extern "C" block with its
    signature in st_sigs.txt, and symbols.txt keeps the name (name_refs.py
    renames it when the C first matched in a try).

### Sugoroku (ov028) notes

- ov028 is the sugoroku (the T 'n' T board, DQV's own): 128 script
  commands for the board's squares and three materiel menus, Thumb. ov001's
  board code (0x0214b0xx-) builds the command objects (it loads 128 of
  ov028's vptrs); DqvTownUnk0214baa8 is that board (its die at +0xA8C, the
  square's first SugorokuData record at +0x1454). The main .bss state the
  commands use is in include/main/global/DqvSugoroku.hpp (members by
  offset), the level data records there too. Three files, from the blocks
  of the commands' inline `execute() {}` copies at each file's end:
  0x02186980-0x02188d8c, 0x02188d8c-0x02189bb0, 0x02189bb0-0x0218b4e0.
- ov028 SugorokuCommand_02188d8c (0x02188d8c-0x02189bb0, 123 functions,
  2026-10-29): 38 commands (stat up or down by one or two, a die-rolled
  stat change, gold found and lost, board battles, the prize square) and
  eight helpers, names ours (`__cmd_dqv_<initialize address>`, as ov001's
  TownCommand files). 119 C, 4 parked (docs/TODO.md). Made by
  scratch/ov028/gen_tu2.py (the simple commands from tables, the rest from
  tu2_special.cpp). Findings:
  - the vtables come out in the reverse of the classes' declaration order
    (this file has no `#pragma ipa file`); the inline execute copies at
    the end follow. port_tu leaves the vtables in the gap (no constructor
    in the file refers to them; ov001's does), like TownShipAction2's.
  - `amount *= -1` keeps the multiply (`subs r0, rZero, #1; muls`); `amount
    = amount * -1` and `-amount` become a negate.
  - a member loaded before a getSingleton call (strh of riseupType_ into
    the window manager) came from a static inline setter on the callee's
    class (MaterielMenu_WINDOW_MANAGER::setChangeTaishi).
  - two locals swapped registers until declared in DQV's order: the
    declaration first, the assignment after the other one (`char amount;
    status = ...; amount = 1;`).
  - data_020de3bc's halfword at +2 is reached by its own address
    (data_020de3be), its bytes at +5/+6 through data_020de3bc: modelled as
    a separate extern.
- ov028 SugorokuCommand_02186fb8 (0x02186fb8-0x02188d8c, 213 functions,
  2026-10-29): the panel commands, 66 classes (gold found and lost, the
  board's points (data_020de3be), moves forward and back, battles, HP and
  MP lost, a die-rolled stat change, treasure chests (FurnitureData's
  records and their DqvStageFlags flags), prize draws, YES/NOs) and 13
  helpers. 209 C, 4 parked (docs/TODO.md). Made by
  scratch/ov028/gen_tu1.py (tables, three templates for the repeated
  command families, the rest from tu1_special.cpp). Two commands have an
  inline empty initialize; their isEnd comes first in the file, their
  vtables last, their inline copies at the end of the block. Findings:
  - several helpers keep a global's address in a register across calls
    (data_020de3be, data_020de3bc): written with a local pointer to the
    state (`unsigned short* points = &data_020de3be;`, declared where DQV
    first loads it); without it mwcc reloads the address.
  - as in the other file, a local declared before another one and
    assigned after it gives DQV's registers (`int lost; info = ...; lost =
    left;`); a negated argument came out right as its own statement
    (`damage = -damage; addBaseHp(damage);`); a value used twice was
    loaded once into a local (`itemType`).
  - a char parameter needs no sign-extension in the callee: the move
    helper's abs (0x021885c8) takes and returns a signed char.
  - port_tu renamed ov000's ambiguous copies of FurnitureData's statics
    too (multiply defined): revert ov000/symbols.txt and pin the four
    relocations in ov028/relocs.txt to overlay(1).
  - a port renames callees (TownRiseupManager::unkfunc_dqv_02144f78):
    asm parks in other files that call them by their old name must follow.
- ov028 DqvSugorokuMenu (0x02186980-0x02186ac0) and DqvSugorokuMenu2
  (0x02186ac0-0x02186c1c), 4 functions each, all C, 2026-10-29: the
  board menu (four choices into data_020de37c) and its second menu (two
  choices, a page byte at 0x8C). Their objects are ov019's (0x021842A8,
  0x0218483C; the third menu's 0x02184F08), whose constructors store the
  vptrs; the vtables stay in the gap. A value stored into
  unkfunc_dqv_ov019_0217c5ac()'s state is loaded before the call: a local
  holds it first. port_tu renamed ov018's ambiguous copy of
  data_ov019_0218483c (multiply defined): revert ov018/symbols.txt and pin
  the relocations to overlay(19).
- ov028 DqvSugorokuMenu3 (0x02186c1c-0x02186fb8, 6 functions, all C,
  2026-10-29): the bag-full menu (an item found on the board goes to the
  hero; with twelve, a YES/NO swaps one; a mini medal is counted and
  explained once through DqvMenuBg). The bag helpers are the
  func_0201c*/0201d* other lanes already describe.
- ov012 CasinoCamera (0x02128064-0x02128170, .init 0x0212cab8, .rodata
  0x0212ca90, .data 0x0212cce0, .bss 0x0212d020-0x0212d14c, all 6
  functions C, 2026-10-29): DQIV's file in Thumb (DualCamera's DQV inline
  helpers already give DQV's initialize). The overlay's first two bytes
  (0x02128060, an empty function main calls in several overlays) are not
  this file's. The statics needed another declaration order for DQV's
  .data/.bss and static initializer: found by enumerating the orders
  object_order's layout model accepts (constraints: default_angle after
  its three shorts, the initializer's order position, angle, distance,
  offset) and taking the one nearest DQIV's.
- ov012 MaterielMenu_SLOT (0x0212c548-0x0212ca90, 11 functions, 9 C and 2
  parked, 2026-10-29): DQIV's ov016 file. DQV's changes: a coin's worth
  (coinUnit_ at 0xF0, by DqvGlobal::getGameStatus: 1-4 one coin, 5-8 ten,
  9 and on or 0 a hundred; the members after it move up 4) passed to
  Casino_Slot (+0x08; its bet count is +0x0C in DQV), up to 9 bets (DQIV
  5), B and super-cancel both leave, the "too few coins" message, DQV's
  fanfares through DqvUnk020c3d30 by CasinoSlot + 0x14, the sound wait
  through data_020c3d30.unk_20 (DQIV: MenuSoundManager), setSlotType gone
  (`#if 0`). A value stored through Casino_Slot::getSingleton() after the
  call is loaded before it (a local).
- ov012 is the casino: its 3D stage and camera, the slot machines and
  poker (DQIV's ov009 and ov016 casino files, reworked).
- ov012 poker menus (2026-10-29, all C): MaterielMenuPokerBetcoin
  (0x0212b12c-0x0212b3b0, 7 functions), MaterielMenuPokerChangecard
  (0x0212b3b0-0x0212bcd4, 17) and MaterielMenuPokerHiandlow
  (0x0212bcd4-0x0212c548, 16), DQIV's ov016 files rebuilt by DQV (their
  headers have DQV's layouts now). DQV has no Selectcard: the double-up is
  high and low on two cards (PokerManager's select card). The bet stays in
  PokerManager, coins come from func_0201cad4/func_0201cae0 (unsigned) and
  stop at 9999999, the winnings count into the coins on the screen
  (payoutUpdate, A or Y for all), fanfares go through DqvUnk020c3d30. The
  cards move through DqvPokerCardMotion (include/ov012, the class at
  0x02129be0: four motions, state_ at 0x10, 4 none; names ours). The menu
  objects are ov019 bss: 0x02184de0 bet (ov018's symbols call it
  gMaterielMenu_POKER_BETCOIN; relocs pinned to overlay(19)), 0x021863c0
  change card, 0x0218599c double-up. The ov019 poker cards screen helper
  (unkfunc_dqv_ov019_0217c058) takes the HOLD flags as int* (renamed in
  ov019's symbols, same bytes). mwcc notes: arguments are evaluated before
  the object expression of a member call (`getSingleton()->set(x)` loads x
  first), and of `f() - getSingleton()->m` the right side's call comes
  first only through a local; a switch's table reaches its highest listed
  case, so DQV's empty cases (modes up to 13) are written out.
- ov012 DqvPokerCardMotion (0x02129be0-0x0212a094, .data 0x0212ce74, .bss
  0x0212e594, all 16 functions C, 2026-10-29): DQV's card motions (names
  ours): a pure base (end_, distance_, mode_, angles, gyres, index_;
  isEnd, DQIV's hopCard) and four motions, deal (from the back), turn,
  slide (to target_) and fade (the cards' alpha 0-31), switched by the
  manager's state (4: none). `#pragma ipa file`: the base's vtable comes
  first, then the motions' in the reverse of their declaration with the
  heapsort's order for equal sizes (declared deal, turn, fade, slide).
  The menus' target setter is the manager's inline (the slide's own
  would not fold its offset).
- ov012 slot machines (2026-10-29, all C): Casino_SlotReel
  (0x0212ae40-0x0212b12c, 15), Casino_SlotMachine (0x0212a524-0x0212a740,
  7, .rodata 0x0212ca94, .data 0x0212cee0), Casino_Slot
  (0x0212a19c-0x0212a524, 14, .data 0x0212ced4, .bss 0x0212ef44) and
  CasinoSlot (0x0212a740-0x0212ae40, 23, .data 0x0212cf58, .bss
  0x0212f07c). DQV's slots have five reels on main's slot_drum table
  (SlotDrumData, records in include/main/data/LevelData.hpp: one
  position, the image on each reel), random stops, nine lines of bets of
  m_coin_unit coins, a line paying for three or more of one image from
  the left (bingoBonusTable_, by matches after the first x6 + image),
  three stages by the coin's worth (ev07, ev08, ev09) and lamp and payout
  objects of CasinoStage. The headers have DQV's layouts now (CasinoSlot
  + 0x14 is m_bingo_level, the slot menu's fanfare). Findings: a
  two-case row switch put case 2 first; getResultAllCoin declares its row
  after resetting the effect flag; CasinoSlot's statics' declaration
  order under ipa file was found by compiling each pattern of sizes
  (scratchpad order.py: the heapsort's permutation for one name
  assignment gives the names for the wanted order); its char arrays take
  sections of their own in the reverse of their declaration; the inline
  destructor takes the mode at its header, so `#pragma thumb on` goes
  before CasinoSlot.hpp and after CasinoStage.hpp (FLDObject's ARM asm).
  CasinoStage::setRotObjectUid goes to the FLDObject directly in DQV.
  ov012 is complete but for its first two bytes (0x02128060, the empty
  function main calls in several overlays).
- ov028 SugorokuCommand_02189bb0 (0x02189bb0-0x0218b4e0, 77 functions:
  24 script commands and five helpers, 2026-10-29): generated by
  scratch/ov028/gen_tu3.py (classes from tu3_classes.txt, members from
  tu3_members.txt, C bodies from tu3_special.cpp; a function without one
  is DQV's Thumb instructions as asm, NONMATCHING parks keep their C).
  68 C, 8 parked, 1 still asm (the walk's isEnd 0x0218a778: g_Party). The board's squares are DqvSugorokuSquare (0x34 bytes,
  data_020dc07c.squares_ from 0x020DC090; id_, panel_, pos_, the squares
  ahead and behind, kind_ 3 a fork); data_020de27c.unk_7c is the square
  reached (the panel commands read its id_ and panel_). Findings: an
  address the code keeps in a callee-saved register across calls
  (data_020de3c3, data_020de3bc.unk_05 at 0x020DE3C1) is a variable DQV
  reached by its own address; a value DQV loads before the call that
  gets the object (`baa8()->die_ = number_`) is an inline setter
  (setDie); an unsigned short compared signed (`> 0` as ble) went through
  an inline int getter (getPoints); a member store through the square's
  pointer read back (`data_020de2f8->id_`) does not reorder the load;
  the arrows (0x0218a5a0) need an inline setter too (setArrowDir), since
  mwcc evaluates the arguments before the object of a member call; a
  square's place through an inline reference getter (getPos) keeps the
  pointer DQV computes once.
- ov002 SlimeTouch.cpp (0x02128060-0x0212dd3c, 158 ARM functions,
  2026-10-29, in progress): generated by scratch/ov002/gen_st.py (C bodies
  from st_special.cpp after `//@ADDR MANGLED`; the rest DQV's ARM
  instructions as asm from scratch/arm_to_asm.py, calls to C functions
  renamed; signatures of asm functions the C calls in st_sigs.txt). 110 C,
  8 parked (see the Slime Touch notes, which also cover the statics: real
  objects in the unit since 2026-10-29).
  SlimeRace's helpers carried over (byte for byte): the projections, VRAM
  uploads and allocations, sprites, the texture binder, the animation
  table and the bssa parser; DQV's build of the part quad, the two
  animation drawers and the screen projection differs (parked with
  SlimeRace's C). The second VRAM allocate/free pair is the palette's
  (func_02072ffc, func_020730c8).
- The model reproduces our own compile of a 74-object file (ov001's town
  command file 0x0212c630: 24 objects with destructor records and
  inline constructors, a guard, 25 vtables) and random files of up to
  80 statics, so a wall there is the source's creation sequence, not
  the sort. For that file no single insertion, deletion or move of an
  item, nor up to six 4-byte ghosts in the tail, nor a forward sort,
  reaches DQV's order (scratch/so/tcfit.py, tcperturb.py, tcghost*.py):
  still open.
- A data-order wall can be a missing object, not a wrong rule (StatusChange,
  2026-10-29): with the six 12-byte statics and their records alone no
  creation order gives DQV's .bss, but one object smaller than 12 bytes
  created after them does (a brute force over one to three ghost objects,
  scratch/so/scghost.py, found it in seconds). DQV keeps it: `int
  data_02093f94 = 1`, read by two undecompiled functions, in the unclaimed
  4 bytes before the file's .data strings. So before searching orders,
  list the unclaimed bytes next to the file's .data, .rodata and .bss
  ranges and the symbols other code reads there: a global the file
  defines for others takes part in its sort. The file has no
  `#pragma ipa file`: objects before the first function sort, a const
  local of a later function does not join that sort (it is emitted with
  its function).
- Compare order of an `a == X || a == Y` test (2026-10-29, AutoAction's
  setDefendAction): mwcc turns the `||` on a local or a member into a
  range check (`subs; cmp #1; bhi`) and sorts a switch's cases, but the
  same `||` inside an inline predicate taking the value as an `int`
  parameter keeps the two compares in source order (`cmp 4; beq; cmp 3;
  bne`). A `!(a != X && a != Y)` spelling does too, but reads worse.
  It does not add the extra `beq` of AutoActionParamKinds's 19/21 test.
- g_Party is one object (2026-10-29): DqvPartyMoney's money functions are
  BasePartyStatus's (setGold 0x0203305C, setCasinoCoin 0x020330C8 sets
  unk_24, unkfunc_dqv_020330b0/e0 set unk_20/unk_28) and the two save
  helpers PartyStatus's; DqvSaveTargets.hpp includes PartyStatus.hpp. The
  five functions parked on the double declaration are C (ov028's gold
  setters and the walk's isEnd, ov012's slot machine updates).
- Two register levers for parked functions (2026-10-29, scratch/so/fnvar.py
  compiles variants of one parked function and diffs them with side.py;
  trust only the ROM gate for the final word, side.py's alignment missed
  a swapped return block once):
  - a compare whose operands come out the other way round (`cmp r1, r0`
    for our `cmp r0, r1`): put the test in an inline predicate taking the
    value as a parameter (ov028's isLastRecord(int), isSquare(square, id);
    ov000's isDefendCommand(int) also keeps `a == 4 || a == 3` as two
    compares in source order). The same test written in place compares
    the other way or becomes a range check.
  - an offset or address DQV keeps in a callee-saved register across
    calls (BattleSecondCheck: `0x1cc`, the status table in
    CharacterStatus): declare the pointer local before the first call
    (`status::StatusChange* change = &chara->haveStatusInfo_.statusChange_;`
    at the top). Written in place after a call, mwcc rebuilds it.
- PartyStatus (main 0x0200bb34-0x0200c9d4, all 51 functions C,
  2026-10-29; src/main/status/PartyStatus.cpp): DQIV's PartyStatus half
  of BasePartyStatus.cpp rewritten by DQV on its places. Layout:
  BasePartyStatus 0x478 bytes with NO vtable (neither 0x02032FEC, its
  constructor, nor PartyStatus's stores one, so the two save functions
  are not virtual and offset 0 is a plain word), the sack at 0x2C,
  accessFlag_ (a dss::Flag: its inline constructor is the store DQV makes
  before building the slots) at 0x478, party_[10] (slots, -1 for none)
  at 0x47C, count_ at 0x4A4, unk_4a8 (a mode: only the first member
  alive) at 0x4A8, slots_ (DqvPartySlots) at 0x4AC; 0x3820 bytes in all.
  The file owns .bss 0x0209d7d4-0x020a1000 (the 12-byte destructor record,
  then g_Party; the word at 0x0209d7d0 is DqvMapSweep's), its .init and
  .ctor. dsd's data_0209d80c, data_0209dc38 (the sack's name_) and
  data_0209dc8c are gone: 40 relocations (36 main, 4 ov001) are now
  g_Party + 0x2c / 0x458 / 0x4ac. Names from DQIV's order and behaviour
  (add, del, reorder, getSortIndex, the mode setters and tests, setParty
  and its setPartyXxx); the DQV-only mode 0x608, the all player mode's
  test and setParty, unk_4a8's getter and setParty stay unkfunc_dqv_.
  The out-of-line BasePartyStatus D2 mwcc emits goes in dropped.txt.
  Three codegen findings:
  - a loop whose test DQV keeps at the top with a branch back at the end
    (no inversion): `for (;;) { if (slots_.getCount() == 0) { break; }
    del(0); }`. `while (count != 0)` inverts it.
  - a lone `cmp r0, #0` before the return, reached from every arm: an
    `if (!added) { return; }` at the end of the void function (mwcc
    drops the branch to the next instruction and keeps the compare). An
    empty `if`, a cast to void or an unused bool all vanish.
  - a member of a member of a global (g_Party.slots_.member_[i]): mwcc
    folds the two offsets into one constant from g_Party (0x37C4) unless
    the inner member's address is a pointer local set at the top of the
    function and used by every access (ProfileDeliver's deliverDATA:
    `DqvPartySlots* slots = status::g_Party.getSlots();`); then the base
    is g_Party+0x4AC and the field 0x3318, as DQV has it. A local in the
    loop, a reference or an inline helper still fold.
- BasePartyStatus (main 0x02032FEC-0x02034958, 2026-10-29; src/main/status/
  BasePartyStatus.cpp): DQIV's BasePartyStatus.cpp minus PartyStatus.cpp's half,
  plus DQV's party set-ups (the wagon line-up 0x02034284, the world map order,
  the walk of 0x0203475c and its undo). Most PartyStatus functions here are
  static in DQV (they call g_Party). Findings:
  - the file has `#pragma ipa file`: its function templates (`int a[10] =
    {-1};`, copied from .rodata) are size-sorted in DQV's .rodata, which
    only happens under the pragma (without it they follow function order).
    The code compiled the same with and without it.
  - an unread 40-byte {-1, 0...} template at 0x0208DB98 between 0x02034284's
    templates is a function DQV's linker removed: a stand-in
    (BasePartyStatus_dqvRemoved, in dropped.txt) with that local after
    0x02034284 gives DQV's order (tools/object_order.py model, searched
    with one 40-byte ghost: it only fits created after 0x02034284's
    templates). An unreferenced `extern const` table goes into a .rodata
    section of its own and does not join the sort.
  - fill loops `for (int k = 0; k < 12; k++) a[k] = 0;` one after another
    need a loop variable of their own each (DQV alternates two registers);
    one shared `k` gives the same register every time.
  - `list[n++] = x` in a loop with a conditional count stays indexed;
    DQV's walking pointers (`stm r1!`) come from `list[n] = x; n++;`.
  - a byte flag read as `ldrsb; ands #6; lsls #23; asrs #24` is
    `(signed char)((x & 6) >> 1)`, not a bitfield (every bitfield type
    gives lsls #29/asrs #30): CharacterInitRecord::getRevival(),
    PlayerCarriageRecord::isEnabled()/isAlways().
  - relocations from overlays into a file's statics: port_tu rewrites them
    as the section base + offset, which links to 0 when the base is a
    static (ov001 read data_02096a40 and data_02096a2c+4): make the
    objects other modules read globals and point those relocations at
    them by hand.

## Tools (2026-11-04): what helps from outside the project

Checked for the parks stretch, each one tried, not assumed.

- **decomp-permuter (simonlindholm) works, on Windows, on our mwccarm.** It
  is C only (pycparser), so the parked function is rewritten as a C seed:
  structs with the used fields at their offsets (padding arrays between),
  the inline helpers as `static inline` functions, the method calls as
  `extern` functions taking `this` first, `#pragma thumb on` at the top
  (our THUMB macro; leave it out for ARM code). Relocations are wildcarded
  by the scorer, so call and data names do not matter. A seed is right when
  `tools/bdiff.py` gives it the C++ unit's distance. Pieces, all in
  `scratch/perm/`: `compile.sh` (C99 with the game flags), `cap_objdump.py`
  (capstone scorer in Thumb mode, `--arm` for ARM; after
  tangosdev/sm64ds-decomp's), `import_park.py OBJ SYM ADDR OUTDIR SEED.c
  [MODULE] [arm]` (target bytes from the ROM, the seed's relocation
  offsets, settings), `run.sh NAME SECS JOBS`. Setup: clone decomp-permuter,
  `pip install pcpp capstone toml pycparser`, apply the preprocess.py and
  objdump.py hunks of sm64ds-decomp's `tools/permuter/windows-compat.patch`
  (pcpp instead of `cpp`, a raw target); the compiler.py and main.py hunks
  are in upstream already. A zero is a disposable state: read its diff and
  put the mechanism into the source (placeBlock: its zero was a local for
  `x - i`, kept as `dx`/`dz`; checkNoSpazzGrowType: its zeros wrap a
  return in `if (chara) ... else ...`, a block-shape mechanism with no
  authentic spelling found yet). About 150 candidates a minute per thread
  on this machine; small functions give a zero in minutes or never. Score
  so far (2026-11-04): it pointed the way for placeBlock, setMaskAround,
  HaveAction::setup (an inline accessor) and store (the loop's shape),
  func_02061b08 (ARM: an unsigned cast on the compare's offset, the honest
  form a typed record); it floored on initSjisTables (2), flipTileHorizontal
  (8 -> 7), decodeChar (11), the ov001 draw (3), checkTargetJouk (10) and
  checkNoSpazzGrowType (dead-branch zeros only). isMessageStatusChangeRelease
  fell by hand to a reference local while its run was going. A seed must
  keep the C++'s block-level declarations: hoisting them to the top of the
  function changed setArrayPos's registers and stack slots (106 against 24).
- **Compiler and flag sweep** (`scratch/so/sweep_compilers.py`): every park
  under every mwccarm build in tools/mwccarm and 28 flag variants
  (`scratch/so/sweep_results.txt`). decomp.me's nds_arm9 compiler list is
  exactly our tree (mwcc_20_56..87 = 1.2/*, 30_114..139 = 2.0/*, 40_1018..
  1051 = dsi/*); its presets are behind Cloudflare (API 403 for curl and
  the browser pane). No park matches under another build or flag set. The
  drops below the baseline are artifacts (`-enum min` moves struct offsets,
  `-inline off` turns inline copies into calls, old builds differ
  everywhere) except two hints: `-O3,p` brings cmd_dqv_0202db80 from 205
  to 64 and AttackAutoActionParam::calcEffectValueException from 106 to 55
  (O3 lacks the repeated CSE and loop-invariant motion of O4: those two
  residues are CSE-shaped), and `-constpool` moves drawKazan 80 to 73.
  `scratch/so/flagdiff.py FILE MODULE SYM ADDR [-O4,p=-O3,p ...] -s` shows
  one unit under changed flags.
- **The data-order walls under every build** (`scratch/so/sweep_layout.py
  FILE MODULE [ORDER.txt]`, 2026-11-04): BattleExecVictory, the town command
  file 0x0212c630 and BillboardItem (their sources in `scratch/*_wip.cpp`,
  brought to the current names with `scratch/so/fix_stale.py`) compiled under
  every mwccarm build and the 28 flag sets, with and without `#pragma ipa
  file`, scored by the adjacent pairs of objects out of DQV's order
  (`scratch/so/order_*.txt` give the order where symbols.txt has no names).
  Nothing comes close: BattleExecVictory 1 of 12 named .bss pairs out at best
  (6 under the 1.2 builds), the command file 10 of 23 .bss and 9 of 25 .data,
  BillboardItem 1 of 9 .bss. The order is a property of the source's creation
  sequence (Part 2), not of the compiler version or its flags.
- **Twin search in this ROM** (`scratch/so/shape_twins.py NAME REGEX ...`,
  2026-11-04): every built object's Thumb disassembly, normalised (no
  addresses, raw bytes or branch targets), searched for the exact
  instruction shape DQV has at a park's residue; the matched functions that
  carry the same shape are read for their spelling. What it gave: the
  `cmp; bne; movs r0, #0; pop; movs r0, #1; pop` tail of checkNoSpazzGrowType
  is in four matched functions, all with a compound `&&` last condition or a
  call result (ours tests an inlined flag); the in-place stack increment of
  the counter family is in 34 matched functions, all reading the counter
  later; the draw's clamp argument shape (`ldrsb r1, [r1, r0]` into the
  second argument) is in 58, all through locals or table lookups. A shape
  with no twin (initSjisTables's store order) is a residue of that function
  alone.
- **objdiff (encounter) + unarm (AetiasHax)**: a GUI differ with ARM
  support; nothing our bdiff/side/idiff do not do for a park, and no
  search. Not set up.
- **coddog (ethteck)**: finds similar functions across binaries (match,
  cluster, submatch); useful to find a matched twin of a park's shape in
  our own ROM. Not set up yet.
- **Other DS decomps**: pokeplatinum, zeldaret/ph and st use mwcc 2.0 with
  the same flag family (`-O4,p -enum int -proc arm946e -inline on,noauto
  -interworking`, some with `-ipa file`, pokeplatinum with per-unit `-O1,p`
  for debugging only). tangosdev/sm64ds-decomp (100% matched, mwcc 1.2) has
  the permuter integration above and a near-miss database; its notes are
  under `notes/` there.
- **Per-function pragmas** (`scratch/so/pragma_sweep.py [names]`, 2026-11-04,
  results in `scratch/so/pragma_results.txt`): every park's NONMATCHING
  block under `#pragma push` / one of 21 optimisation toggles / `#pragma
  pop`. It works where flags and spellings did not: two zeros (the ov005
  player move with `opt_common_subs off`, FieldData::drawBlock with
  `opt_propagation off`, Part 3 "The pass that moved it"), both unparked
  with a "not original" comment as the matched tree's own seven pragma
  sites and DQIV's two do. The pragma names the pass that makes the residue;
  `scratch/so/pragma_diff.py FILE MODULE SYMQ MARK TOGGLE...` prints the
  instructions it moved, to be spelled in source first;
  `scratch/so/unit_pragma_check.py FILE MODULE PRAGMA` tells whether a
  toggle is consistent with the unit's matched functions (a unit-wide
  `opt_dead_assignments off` keeps the counter family's counters but breaks
  3-10 matched functions per unit: not DQV's setting). Pairs on
  cmd_dqv_0202db80 (`scratch/so/mc_pragma_vars.py`): every second toggle on
  top of `opt_dead_assignments off` stays 64. `register` is ignored by
  mwccarm 2.0 sp2p2 (`reb_reg_vars.py`, `draw_reg_vars.py`: identical
  bytes).
- **External twins: pret/pokeplatinum and pret/pokeheartgold compiled with
  our mwccarm** (2026-11-04, outside this repository): both repos cloned shallow with ntrtwl's NitroSDK (at
  pokeplatinum's pin eaae40f1) and NitroSystem (d636fb5d), the SDK's
  `fx_const.h` generated with its own script, pokeplatinum's 105 enum
  headers with `gen_pp_enums.py` (metang's format, from `generated/
  meson.build`'s tag map), then `compile_corpus.sh REPO OUTDIR` compiles
  every `src/**/*.c` with sp2p2 and the pret flags (`-O4,p -proc arm946e
  -enum int -gccext,on -interworking -inline on,noauto -char signed -lang
  c99`, their SDK defines, the prefix header `include/pch/global_pch.h`
  which sets `#pragma thumb on`; `-ipa file` left out so each unit is an
  object) into `objs/<repo>/`; `scratch/so/shape_twins.py --objs DIR NAME
  REGEX ...` searches them like our own objects. 243 of pokeplatinum's 1013
  units compile (the rest want the resource headers meson generates: .naix
  tables, text banks); pokeheartgold (413 units) follows. What the first
  search gave: the counter family's in-place increment is in 26 pokeplatinum
  functions, every one reading the counter later; checkNoSpazzGrowType's
  tail (`cmp; bne; movs r0, #0; pop; movs r0, #1; pop`) in two,
  BillboardList_IsRedrawing (`if (list->redraw == NONE) return FALSE;
  return TRUE;` on a plain field) and PoketchAnimation_LoadSpriteFromNARC
  (call results): the order comes from a compare on a value, ours tests an
  inline's phi (`can`), and an int-returning copy of the inline, a bool or
  int local, the positive form all keep 3; the ov001 draw's clamp argument
  and the pos_offset shapes have no twin there.
  pokeheartgold (245 of 413 units): the counter shape in 18, read later in
  each; the other shapes none. `scratch/so/pragma_sweep.py --pairs` (66
  pairs of the opt_*, scheduling, peephole and global_optimizer toggles)
  over the main near parks (initSjisTables, 0201e388, flipTileHorizontal,
  actionTypeRebirth, checkTargetJouk, decodeChar, levelup, museum
  initialize): no pair below any baseline (`scratch/so/pragma_pairs.txt`),
  so their residues are not a pass's setting. A data-order aside from the
  corpus (a local script, not in this repository): in pokeplatinum's C
  units compiled without `-ipa file`, the .bss statics come out in REVERSE
  declaration order even across functions (math_util.c: sLCRNGState,
  sMTRNGState, sCRC16Table declared at lines 68, 109, 236 sit at 0x9c8,
  8, 4; 12 of 18 adjacent pairs reversed over 266 units), where our C++
  model (Part 2) has creation order after the first function: C99 mode
  keeps the reversed list unsorted. Not what the three walls need (they
  are C++ with the game flags), noted for the model.
  Twin reads for the main floors (2026-11-04, later): drawBattleStatusAbility
  (6: DQV spills hp and hpMax before it forms the kind table's address) has
  one twin in each corpus with DQV's order (pokeplatinum
  MapPropManager_Render2: a struct local with an initialiser, both
  parameters used late) and one matched function of ours with our order
  (ov019 drawSlimeRacePair: an int array initialiser, two parameters used
  late): both orders are ordinary mwcc; a struct in place of the array,
  value before kind, hp and hpMax in locals, a static table copied by a
  loop: 6 or worse. checkTargetJouk (10): DQV forms the target's address
  in r1 while it reads and spills action in r0 (the two live together),
  ours serialises them through r0; the declarations in either order, the
  accessor expanded, declared then assigned: 10. actionTypeRebirth (10):
  the death-log loop's index and its short `log` local swapped (r4/r5),
  120 declaration orders tried earlier. 0201e388 above. None of the four
  has a pass to blame (the single and paired sweeps), so they stay as
  register residue with the shapes named.
  decodeChar (11 -> 10): DQV's 3-byte case masks c0 as an int and converts
  it to a short only at its shift (after c1's shift and the third byte's
  load), so the park's C has `int c0` and a two-step `hi`; the order of
  the two shift paths is the rest, unmoved by statement order or the
  return's operand order. flipTileHorizontal (8): the loaded word in r6
  and the first nibble's two shifts swapped; the two locals in either
  order, outside the loop, the arrays indexed: 8. levelup (14): two loads
  scheduled across a stat's store, as its comment says.

### Per-function pragmas and the register keyword (overlays-4, 2026-11-04)

`scratch/sr/pragsweep.py SRC MODULE SYM ASMFUNC HEADER [--register]` wraps
one NONMATCHING function in `#pragma push` / one pragma / `#pragma pop` and
prints the side-by-side line count per pragma (30 pragmas: the opt_* family,
scheduling, peephole, optimization_level 0-3, optimize_for_size, inlining
controls, ATA, pooling). The pragmas are live: on the Slime Touch new game
`optimization_level 0` is 54 lines off, `opt_lifetimes off` 18,
`opt_propagation off` 30. Swept over this lane's eight remaining parks (new
game, drawItemPage, angle step, piece touch, number drawer, race action by
weights, line check, reset effects): no pragma goes below the baseline on
seven of them; on the line check `opt_propagation off`, `opt_dead_assignments
off` and `optimization_level 2` or `3` go from 9 to 4, which named the pass
and led to the three-statement source above (Part 3). `dont_inline on` on
the reset effects: 24 lines, a different shape, not DQV's. `--register` puts
`register` on every local declaration: no change on any of the eight (mwcc
2.0 ignores it for colouring).


## Tools (2026-11-12): the register allocator read out of the compiler

The parks called "register residue" are no longer guesswork. mwccarm keeps
its debug-listing hooks (`#pragma debuglisting on` is accepted, the titles
"AFTER REGISTER COLORING" and the rest are in the binary) but the listing
function itself is an empty stub in every build we have. `tools/mwreg/` is
a small Windows debugger (Python, ctypes, no install) that stops mwccarm
2.0 sp2p2 inside its register colouring and reads the data out. The idea
and the model are from cadmic/mwcc-debugger (GameCube mwcc under
retrowin32 and gdb); the addresses and structures for mwccarm are ours
(found from the `Coloring.c` / `InterferenceGraph.c` assert strings).

    python tools/regdump.py SRC FUNC > scratch/reg/rd_FUNC.txt
    python tools/mwreg/regsim.py scratch/reg/rd_FUNC.txt [--merge A=B] [--renum A=N] [--cost A=N] [--drop A] [--fl A=HEX]

`regdump.py` compiles SRC with `-DNONMATCHING` and prints, for the function
whose plain name contains FUNC: the compiler's internal code going into
colouring (virtual registers are r16 and up, r0-r15 are the real ones;
`=r50` is a definition), then for every colouring pass the nodes in the
order they are coloured, each with the register it got, its flags, degree,
spill cost, its source name (`@1234` is a compiler temporary of the
optimiser) and its neighbours. `regsim.py` replays the last pass (or pass
N) from such a dump and answers "what if": it reproduces the compiler's
order exactly (221 of 221 nodes on FLDObject::draw in ARM, all of
drawPrize and actionTypeRebirth in Thumb).

### The model (read from the compiler's code)

- **Numbers.** The parameters are r16, r17, ... in order. Then the
  function's variables in REVERSE order of creation: the last one made has
  the lowest number. Source locals are made in declaration order (so a
  local declared later has a lower number), then the optimiser's own
  temporaries (`@N`: a split range of a reused variable, a strength-reduced
  pointer, a common subexpression) which are made later still and so are
  lower still. The code generator's temporaries (an expression's value, a
  hoisted address, a constant) come last and count UP from above the
  highest of those.
- **Simplify** (0x5136b0). K is the number of usable registers: 8 in
  Thumb (r0-r7), 14 in ARM. Sweep the virtual registers in increasing
  number; every node with fewer than K neighbours left is taken (pushed)
  and stops counting as a neighbour; sweep again until a sweep takes
  nothing. If nodes are left ("stuck"), take the one with the lowest
  cost / degree (a node flagged 0x80 is never chosen while another is
  left), and go back to sweeping.
- **Colour** (0x513a50). In the reverse order (last pushed first), each
  node takes the lowest-numbered free register among r0-r3 (r12 too in
  ARM) and the callee-saved ones already opened; if none, it opens the
  next callee-saved one (r4, r5, ...). No register left: spill, and the
  whole thing runs again (the dump shows each pass).
- So "x in r4 and y in r5, DQV the other way round" means: DQV coloured y
  first. Among nodes freed in the same sweep the HIGHER number is coloured
  first. A stuck node is coloured after everything pushed after it.

### What moves a node (the levers that are source)

- **A named local for a value lowers its number.** An expression's value
  is a code-generator temporary (high number, coloured early). The same
  value in a local declared at that point has a low number and is coloured
  late. actionTypeRebirth: `log ^= 1 << id; mgr->deathLog_ = log;` made
  the xor's result r162, coloured before the loop's `i` (r51) and taking
  r4; `int cleared = log ^ (1 << id); mgr->deathLog_ = cleared;` makes it
  r49, coloured after `i`: DQV's registers, 10 halfwords to 0. (`short
  cleared` does not: the narrowing makes another temporary.) regsim said so
  before any compile: `--renum 162=49`.
- **One variable reused across loops is split by the optimiser** into `@N`
  temporaries with their own (low) numbers, and its loops' pointers and
  counters then order differently from separately declared variables.
  drawPrize: the item case's two loops ran on the function's `int i`
  (declared at the top for the first loop); `for (int i = 0; ...)` in each
  gives DQV's registers for the count, the table and the zeroing loop: 34
  halfwords to 1.
- **A named local also fixes a compare's operand order.** drawPrize's last
  halfword: `first + count == table.count_` compiled to `cmp count_, sum`
  whichever way round it was written (the sum is a common subexpression
  with the next call's argument); `next = first + count; if (next ==
  table.count_) ... get(next ...)` compiles to `cmp sum, count_`.
- The declaration ORDER of locals moves their numbers too (this is the
  old "declared first" lever), but only matters between nodes freed in the
  same sweep; the dump shows which those are.

### How to use it on a park

1. `python scratch/reg/tryit.py SRC MODULE SYM ADDR -s` for the residue,
   `tools/regdump.py` for the dump. Find the differing registers' nodes in
   the internal code (the names help; a hoisted `lda =rN, &global` is an
   address temporary).
2. Work out the colouring order DQV must have had (who took r4 first).
3. Ask regsim for the cheapest change that gives it (`--renum` a node below
   or above another, `--merge` two ranges, `--cost`), then find the source
   that does it: a local for an expression, an expression for a local, a
   variable per loop, a declaration moved.
4. A residue that is not registers (an instruction moved, a different
   instruction) is not this tool's; `scratch/so/pragma_sweep2.py` names the
   optimiser pass instead (below).

### The compiler's undocumented pragmas

mwccarm's pragma table has about 80 `opt_*` toggles beyond the documented
ones (`opt_rebuildconditionals`, `opt_transformcounterloops`,
`opt_defineargorder`, `opt_movepostops`, ...; the list is in
`scratch/so/pragma_sweep2.py`, which sweeps every park under each one, on
and off, and finds the parks from the dashboard's tree). A pragma is not
the original's text, but a zero names the pass to spell in source:
checkNoSpazzGrowType is 0 under `opt_rebuildconditionals off`, the museum's
initialize goes 35 to 12 under `opt_transformcounterloops on`.

### Rules found with the dump (2026-11-12, thirty-one parks closed in one day)

Each rule closed at least one function that had been parked; the lanes' variant
scripts are in scratch/reg/A to H.

1. A scheduler runs AFTER register colouring, per basic block. It interleaves independent chains and
   moves a load away from its use when the registers allow. "DQV interleaves two address chains in
   r0/r1, ours runs both through r0" is a colouring question: a value loaded into a real register
   earlier in source order (a local declared between two others; checkTargetJouk).
2. The scheduler never moves one volatile load over another, but does move a plain load over a
   volatile one. A volatile load never goes into a named local (always a numbered temporary).
3. Long basic blocks are split by expression-node count; the scheduler works per block. "The next
   statement's load sits early in ours, late in DQV" in a long straight-line function is a split in
   another place; node count earlier in the block moves it: `(unsigned char)x` against `x & 0xFF`
   (same instructions, fewer nodes) closed HaveStatus::levelup. The dump shows splits as bare block
   labels with no branch before them.
4. A dead counter DQV keeps in memory (`ldr; adds #1; str`, never read) is a REUSED source variable:
   mwcc deletes a counter that is only incremented unless the same variable has a real use elsewhere
   (`i` of an earlier loop set back to 0 and used as the count: `order[i] = j; i++;`).
   `opt_dead_assignments off` lowering a residue points at it.
5. `adds rX, rP, #k; adds rY, rP, #0; ldr [rX]; ldr [rY]` is two `*p++` reads into locals.
6. `movs r0, #0` before a final switch with `movs r0, #1` in cases is a result variable
   (`int ret = 0; ... ret = 1; return ret;`).
7. Declaration order and assignment order are separate levers: `int a; int j; int v = load; a = 0;`.
8. mwcc emits `ptr + index * size` base first whatever the source; the multiply comes first only when
   it is a value of its own (a second use).
9. Call arguments: constants go straight into r0-r3 in argument order, so a constant first argument
   is live in r0 while a later argument is built. A local assigned twice (`n = load; n = f(1, n, 6);`)
   is evaluated before the argument registers; a single-assignment local is forwarded (no effect).
10. ALIAS KNOWLEDGE: dsd's separate `data_XXXX` names for members of one big object
    (config/eur/aliases.txt) tell the scheduler the accesses are independent, and it reorders loads
    over stores. Writing the access as the real object's member (`data_020dc07c.unk_22dc`) restores
    the dependency and DQV's order (loadBoard).
11. The common-subexpression pass compares typed expression trees: a value built with `+=` steps is
    not merged with the same sum written as one expression; a no-op conversion keeps two sums apart.
12. Spill slots on the stack are handed out in increasing virtual-register number: the frame order of
    spilled locals reads out their creation order (later declared = lower slot, `@N` lowest).
13. A source pointer walked by hand (`int* p = array; ... p++`) instead of `array[i]` changes which
    side of the pointer set-up a hoisted store lands on.
14. A named local for a call result used in a compare (`T* p = get(j); if (p->f == x)`) or for a sum
    reused as an argument swaps the compare's operand registers.


15. Parameter types are free where the symbol name is ours: a spilled register parameter's store or
    reload in another place than DQV's can be a narrower type (short, unsigned short); the caller's
    locals must agree. A u16 parameter on the stack is read with ldrh, an int cast to u16 with ldr.
16. The "rebuild conditionals" pass turns round a final `if (c) return A; return B;` once per inline
    if/return layer; a park whose only residue is the order of the last two return blocks has one
    layer too few or too many (checkNoSpazzGrowType: an inline wrapper with its own if/return).
17. Reusing one variable for a second section gives the second section a low-numbered split
    temporary (the reverse of the per-loop variable lever). `for (int i = 0, x = expr; ...)` makes i
    live across expr; declarator order matters.
18. A function-level index declared before another local is coloured before it when both are freed
    in the same sweep.
19. A function-LOCAL static is the only static an unknown pointer cannot alias: its load is hoisted
    out of a loop that stores through a pointer, its read can be scheduled above such a store, and a
    store to it sinks below later stores. A local static inside a `static inline` function defined
    among the file's statics is created there (so .bss is unchanged). A load of a standalone static
    crosses stores to a local struct; a load of a static struct's member does not.
20. A variable assigned twice keeps a low number and is coloured late; a single-use local is
    substituted away. `a = expr; a += b;` against `a = expr + b;`: the single expression evaluates b
    first (`add b, sum`), the two statements give `add sum, b` and load b late.
21. `mov r0, #0` once and then conditional returns is ONE result variable with ONE return at the end.
22. If r0 (and r1) hold a value to the end of a "void" function and later temporaries avoid them, the
    function returns that value (slimeRaceSeedRandom returns its 64-bit seed).
23. The in-place stmia clear is `__builtin__clear(address, size)` (accepted as compiler dialect, with
    `memset` under `#ifdef DQ5_PC`).
24. Among stuck nodes with equal cost/degree the highest number is taken first. In a non-leaf ARM
    function r14 counts as already opened; the choice order is r0-r3, opened r4-r11, r12, r14
    (tools/mwreg/regsim.py has this now).
25. Hoisted constants: the if/else arm written first has the lower-numbered constant.
26. There is a scheduler and `-proc v5t` switches it off (`#pragma scheduling off` does nothing). In
    Thumb it runs after colouring (regdump's code is unscheduled), in ARM before (regdump's code is
    already scheduled). Compiling a park with `-proc v5t` shows the order the code generator emitted
    (scratch/reg/C/flagtry.py SRC MODULE SYM ADDR --proc v5t --side).
27. Statement form decides what the optimiser forwards: `x = x op k;` on its own line for a variable
    declared from a plain load keeps the load at the declaration; `T x = load op k;` is forwarded.
    flipTileHorizontal and decodeChar closed by one operation per statement in DQV's instruction order.
28. Const-typed loads are kept apart from plain ones: a member read inside a `const` member function
    is not merged with a read of the same member in a non-const one. `if (f.check(b)) f.reset(b);`
    loads twice. A "volatile" member whose only evidence is test-then-modify reloads is a plain member
    behind a `check() const` accessor (BaseActionFlag). Candidates to revisit: the other `flag_.flag_`
    users, BaseActionWorkParam::value_, BaseAction::kaishinFlag_, TextureObject::flags_.
29. The same address expression repeated through an inline accessor at every use (no pointer local)
    makes the multiply and the base separate common subexpressions, multiply first (0x0203f558).
30. Constant propagation does not follow an enum-typed or pointer-typed local: `E v = E_NONE; if (v ==
    E_NONE)` keeps the test where an int local folds it (the Slime Touch piece touch).

### How mwcc orders data, read from the compiler (2026-11-12, scratch/reg/V/mwdata.py)

Read out of mwccarm 2.0 sp2p2 with the debugger (tools/mwreg/dbg.py). It confirms "Object order, the
full model" (Part 2) and adds the vtable rules.

- ObjGen keeps a deferred list (head 0x60e95c, count 0x60e958, flag 0x60e960). Declaring a data object
  (0x4eb930) prepends it (0x4eb7a0) while the flag is set, else emits it at once (0x4eb5d0). The flush
  (0x4eb880) copies the list to an array, sorts it with MSL qsort (0x53bf30, a heap sort) and the
  comparator 0x4eb860, which compares the declared sizes and nothing else, emits in that order and
  clears the flag. One list serves every section.
- The flush runs at the start of each function's code generation (0x4718f2) and at the end of the unit
  (0x4eb070). Without `#pragma ipa file` the objects declared before the first compiled function are
  sorted and later ones follow in creation order. With it, each object gets a call-graph node when
  created (0x4e4810, list 0x63bab4), unreferenced nodes are removed (0x4e4e80), and all data nodes are
  declared in node order before the first function (0x4724c0), so everything is sorted.
- Node creation order: each object at its definition, its destructor record just before it; then at
  the end of the file (0x4500f0) the vtables of pass 1, the static initializer, the vtables of pass 2,
  then the consts whose address the initializer took (list 0x63a1e0, last used first).
- Vtables (0x49a2f0): classes are walked in reverse definition order. A class with a key function (its
  first non-inline virtual) gets its vtable in pass 1 if that function is defined in the file, even if
  no object of the class exists: a dead class's vtable is in the sort and the link drops it later. A
  class with no key function gets its vtable only once referenced; if only its implicit constructor
  refers to it, that is pass 2, after every other vtable.
- A weak base-class vtable copy gets a node but does not reach the sort when the base constructor is
  inlined.
- `python scratch/reg/V/mwdata.py FILE.cpp` prints the node sequence with the path that created each
  object, the queue with sizes, and the sorted emission, from the real compiler.
- Battle victory file: the wip's queue is exactly the model's 64 items, so nothing is hidden in our
  compile. The earlier exact searches fixed the vtables as nine 12-byte then twenty-five 24-byte,
  which no header gives; the tie order of the records depends on that pattern. Redone over all 52
  million patterns (every class order): still no hit with no hidden items, with POS2/preReal, with
  objects after the vtables, or (without hidden statics) with one dead vtable. Open: the two
  unreferenced statics at separate places, or two and more dead vtables. Any future hit should be
  checked by naming the header from DQV's .data and asking whether it is a natural order
  (scratch/reg/V/nat.py).

### MSL is built with the game's compiler, not the SDK's (2026-11-12)

`libs/MSL/` is compiled with mwccarm 2.0 sp2p2 (`MSL_MWCC_VERSION` in tools/configure.py), the
rest of `libs/` with sp1p2. Evidence: `longlong2str` (printf.c, 0x0200193c), written as the
published MSL text, is 315 halfwords off under sp1p2 and exact under sp1p5, sp1p6, sp1p7, sp2,
sp2p2, sp2p3 and sp2p4 (`scratch/reg/L2/vers.py` compiles one file under every build); every other
MSL function matches under both, and the whole ROM matches with all sixteen MSL files under sp2p2.
MSL ships with the compiler, so a game built with a later CodeWarrior links that release's MSL,
while NitroSDK and NitroSystem were built by Nintendo with their own. The marker between sp1p2 and
the later builds is a 64-bit compare with zero in a loop: the later builds hoist the zero's low
word into a callee-saved register.

For library parks: transcribe the published SDK text literally before any analysis (seven parks in
wm_ds.c, fnd_expheap.c and g3d_glbstate.c fell that way: a macro with its own locals, an inline
accessor returning `void*`, one `||` chain with a repeated load, `int` against `u16` locals,
`continue` against `if (j != i)`, a ternary that re-reads the element), and run the park through
every compiler build first.
