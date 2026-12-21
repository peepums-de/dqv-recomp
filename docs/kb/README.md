# DQV knowledge base

What the code of Dragon Quest V (Nintendo DS) does, module by module and
function by function, as far as this decompilation has worked it out. It is
written for people who want to learn how a DS game is put together: open a
module, then a source file, and read what each function is for.

- **Modules**: the DS loads the main program at start-up and swaps
  *overlays* (ov000, ov001, ...) in and out of memory as the game needs them:
  battles, towns, the world map, each minigame and menu has its own.
- **Functions** are listed by source file, with their address in the game's
  memory and, where written, what they do. Names come from the decompilation
  (some still placeholders such as `unkfunc_...` where nothing gives the real
  name). Library functions (Nintendo's SDK, the compiler's runtime) are listed
  by file only.
- The descriptions live in `docs/kb/modules.json` and
  `docs/kb/functions/<module>.json`; these pages are generated from them by
  `tools/kb.py`.

## Modules

| Module | What it does | Functions | Described |
|---|---|---|---|
| [main](main.md) | **The main program**: Always in memory. Holds the game's core: start-up and the main loop (GameApplication), the data every mode shares (party, members, monsters, items, spells, save data), common calculations (damage, experience, level ups), the battle rules that run outside the battle overlay (BattleExecLevelup and friends), the menu framework the overlays build on (MenuManager, MaterielMenu), text and window drawing, sound, and the engine layer (dss: models, sprites, files, effects). Nintendo's NitroSDK and NitroSystem and the Metrowerks runtime are linked in here too (the libraries). | 5065 | 5065 |
| [itcm](itcm.md) | **Fast memory (ITCM)**: A few library routines that the DS copies into its small, fast instruction memory at start-up: copy and fill loops and interrupt handling from Nintendo's SDK. No game code. | 0 | 0 |
| [ov000](ov000.md) | **Battles**: The battle system: the actors on the battlefield (party and monsters), their animations and effects, the battle camera, turn order and the action queue, AI for monsters and for party members on auto tactics, calling allies, what happens after each action (messages, damage, status changes), and the end of a battle (victory, experience, gold, escaping). | 865 | 865 |
| [ov001](ov001.md) | **Towns and dungeons**: The town and dungeon field: the map and its 3D cells, the characters walking in it, doors, stairs and warps, damage floors and booby traps, lights and colour changes, billboard sprites, the event script commands (camera moves, effects, waits, character moves), shops and inns opened from the field, and the town map. | 1976 | 1976 |
| [ov002](ov002.md) | **Slime Touch**: The Slime Touch minigame: its pieces, stage, timer, scoring, effects and touch handling, with its own parameters. | 173 | 173 |
| [ov003](ov003.md) | **Slime Racing**: The slime racing minigame: the racers, their stamina and actions chosen by weights, the track and the race draw, odds and betting results. It shares much of its code base with Slime Touch. | 175 | 175 |
| [ov004](ov004.md) | **Opening and ending**: The opening (logo, staff credits, the opening stage and its camera and director) and the ending (falling petals, The End). | 57 | 57 |
| [ov005](ov005.md) | **World map**: The world map field: the hero walking or running, carriers (ship, carpet, the great bird), random encounters and their tables, field actions and commands, and the party following behind. | 610 | 610 |
| [ov006](ov006.md) | **Wireless exchange**: The DS wireless link used to exchange data with another player (MPExchange), and its helper. | 106 | 106 |
| [ov009](ov009.md) | **Monster book**: The monster encyclopedia (picture book): its camera, the 3D monster shown in it, its effects, and the book's menu pages. | 52 | 52 |
| [ov012](ov012.md) | **Casino**: The casino: poker (draw, double up) and the slot machines, their screens, cameras and card motion, and the betting menus. | 229 | 229 |
| [ov018](ov018.md) | **Battle menus**: The menus the player uses in battle: fight, spells, items, tactics, party order, the battle history, target selection, and how the menus are drawn and controlled. | 289 | 289 |
| [ov019](ov019.md) | **Field menus**: The field (pause) menu: items and equipment, spells, attributes, sorting, renaming, money, the specialty requests, church messages, and the window manager they share. | 442 | 439 |
| [ov020](ov020.md) | **Overlay 20**: A small overlay holding one tile buffer and the function that hands it out. | 1 | 1 |
| [ov023](ov023.md) | **Inn**: The inn's menu and its messages. | 11 | 11 |
| [ov024](ov024.md) | **Tag mode**: The tag mode (DS wireless pass-by) menu. | 14 | 14 |
| [ov025](ov025.md) | **Envoys (tag mode)**: The envoy menus for tag mode: the list of envoys met, looking at one, editing your own envoy and its greeting, and objects. | 33 | 33 |
| [ov026](ov026.md) | **Church and saving**: The church menus (confession and saving, experience to the next level, curing and reviving) and the save menu. | 59 | 59 |
| [ov027](ov027.md) | **Shops, gifts and medals**: Exchanging casino tokens for prizes (the prize list, choosing who gets it, the equip check), the medal king's prizes and lists, and shop messages. | 179 | 179 |
| [ov028](ov028.md) | **Sugoroku board**: The T 'n' T board game (sugoroku): its menus and the board's square commands. | 427 | 427 |
| [ov029](ov029.md) | **Casino token sale**: The casino's token sale room: buying tokens with gold. | 18 | 18 |
| [ov030](ov030.md) | **Bank**: The bank: depositing and withdrawing gold. | 26 | 26 |
| [ov031](ov031.md) | **Lottery**: The lottery (fukubiki) and its prizes. | 23 | 23 |
| [ov032](ov032.md) | **Monster sanctuary**: The monster keeper's menus for recruited monsters: viewing, swapping, taking and leaving them, renaming, farewells. | 70 | 70 |
| [ov033](ov033.md) | **Luida's menus**: The Luida menus (named so in the source): viewing, adding and removing party members, with their messages. | 42 | 42 |
| [ov034](ov034.md) | **Slime race menus**: The slime race's menus: entering, betting, the counter and the results. | 47 | 47 |
| [ov035](ov035.md) | **Local specialties**: The local specialty (meisanhin) menu. | 16 | 16 |
| [ov036](ov036.md) | **Loading a save**: The load menu at the start of the game. | 13 | 13 |
| [ov037](ov037.md) | **Fight stadium**: The monster fight stadium: its manager and menu. | 22 | 22 |
