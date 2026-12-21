# main: The main program: src/main/encount

[Back to the modules](../README.md)

### `src/main/encount/Encount.cpp`

| Function | Address | What it does |
|---|---|---|
| `encount::Encount::Encount` | `0x02023ae0` | Builds the random-encounter manager in its starting state: no encounter area chosen yet, encounters switched on, and no battle pending. |
| `encount::Encount::getSingleton` | `0x02023b1c` | Returns the one shared random-encounter manager, creating it the first time it is asked for. |
| `encount::Encount::~Encount` | `0x02023b58` | Cleanup for the random-encounter manager; it has nothing to release. |
| `encount::Encount::unkfunc_dqv_02023b84` | `0x02023b84` | Sets up random encounters for a new map: remembers the area kind and time of day, looks up which encounter table the map uses, and if there is one, loads its encounter rate and restarts the step counters. |
| `encount::Encount::unkfunc_dqv_02023bdc` | `0x02023bdc` | A simpler setup for random encounters that skips the map lookup: stores the area kind and time of day, uses a fixed encounter rate of 3, and restarts the step counters. |
| `encount::Encount::execDungeon` | `0x02023c04` | Per-frame check for dungeon-style encounters: if an encounter has just triggered, it keeps counting, and once the battle is ready to start it picks the monsters and tells the game to begin the battle. |
| `encount::Encount::unkfunc_dqv_02023c38` | `0x02023c38` | Does the same as the dungeon encounter check: when an encounter has triggered, it advances the count, and when the next stage is reached it picks the monsters and starts the battle. Callers not identified. |
| `encount::Encount::execWalk` | `0x02023c6c` | Called once per step the party walks: after enough steps it resets the step counter, bumps a longer step tally and rolls the encounter check. |
| `encount::Encount::exec` | `0x02023c8c` | Rolls whether a random battle starts. It does nothing if encounters are off, a battle is already building, the stage does not allow encounters or the map has no encounter table; otherwise it counts down the encounter rate and, when it runs out, marks an encounter as triggered. |
| `encount::Encount::unkfunc_dqv_02023d04` | `0x02023d04` | Returns a small value (0, 1 or 2) rolled for the current encounter table entry; it seems to say whether the enemies get the first move or the party does. |
| `encount::Encount::isEncounted` | `0x02023d0c` | Tells whether an encounter has just triggered (the first stage of starting a battle). |
| `encount::Encount::isEncountedNext` | `0x02023d1c` | Tells whether the encounter has moved on to its second stage, when the monsters are picked and the battle starts. |
| `encount::Encount::unkfunc_dqv_02023d2c` | `0x02023d2c` | Switches to a new kind of ground and looks up which encounter table applies at the given map position, remembering the result. |
| `encount::Encount::setTimeZone` | `0x02023d5c` | Meant to set the time of day for encounters, but the body is empty and does nothing. |
| `encount::Encount::brew` | `0x02023d60` | Prepares the enemy group for a battle: reads the current encounter table for the time of day, copies up to four kinds of monster and how many of each, trims the group so it fits on screen, and records the name count types. Returns false if there is no encounter table. |
| `encount::Encount::forceBrew` | `0x02023dc0` | Forces a battle right away: optionally switches to a given encounter table, prepares the enemy group and tells the game to start the battle. |
| `encount::Encount::forceEventBrew` | `0x02023de8` | Forces a scripted battle: refreshes the battle map for the current place, then starts the forced battle with the given encounter table. |
| `encount::Encount::forceEncount` | `0x02023e04` | Forces an encounter to trigger on the next check, as long as the map has a valid encounter table. |
| `encount::Encount::getEncountNumberType` | `0x02023e18` | Works out what kind of enemy group this is (a single monster, several of one kind, or a mixed group), and records which monster name the battle text should use. Returns 0, 1 or 2 for those three cases. |
| `encount::Encount::setMonsterCountName` | `0x02023ed8` | Goes through the enemy slots and records, for each, whether there is more than one of that monster so the battle text can say it in the plural. The loop reads a little oddly, so it may not handle every slot as intended. |
| `encount::Encount::getMonsterCountName` | `0x02023f50` | Returns true if more than one enemy of the given monster kind is in the current group, so the text should use the plural. |

### `src/main/encount/EncountLookup.cpp`

| Function | Address | What it does |
|---|---|---|
| `encount::Encount::DqvUnk02036bbc::DqvUnk02036bbc` | `0x02036bbc` | Builds the helper that looks up which encounter table a map uses; nothing to set up. |
| `encount::Encount::DqvUnk02036bbc::~DqvUnk02036bbc` | `0x02036bc0` | Cleanup for the encounter lookup helper; nothing to release. |
| `encount::Encount::DqvUnk02036bbc::unkfunc_dqv_02036bc4` | `0x02036bc4` | Finds the encounter table for a map and area kind. If none exists for kind 3 it falls back to kind 2, and then to kind 1, so the map gets the closest match available. |
| `encount::Encount::DqvUnk02036bbc::unkfunc_dqv_02036c08` | `0x02036c08` | Finds the encounter table at a map position by reading the right area grid for the ground kind and mode. Some kinds have a second grid that is used when the land type is 0. |
| `unkfunc_dqv_02036c98` | `0x02036c98` | Searches the list of encounter layouts for the one matching an area kind and map number, and returns its encounter table id, or 0 if there is none. |
| `unkfunc_dqv_02036cec` | `0x02036cec` | Reads the encounter table id stored in the first area grid of the field at the given x and y. |
| `unkfunc_dqv_02036d04` | `0x02036d04` | Reads the encounter table id stored in the second area grid of the field at the given x and y. |
| `unkfunc_dqv_02036d1c` | `0x02036d1c` | Reads the encounter table id stored in the third area grid of the field at the given x and y. |
| `unkfunc_dqv_02036d34` | `0x02036d34` | Reads the encounter table id from another area grid of the field at the given x and y; it is used as an alternative to the second grid. |
| `unkfunc_dqv_02036d4c` | `0x02036d4c` | Reads the encounter table id from another area grid of the field at the given x and y; it is used as an alternative to the third grid. |
| `unkfunc_dqv_02036d64` | `0x02036d64` | Reads the encounter table id stored in a further area grid of the field at the given x and y. |
| `unkfunc_dqv_02036d7c` | `0x02036d7c` | Reads the encounter table id stored in the last area grid of the field at the given x and y. |

### `src/main/encount/EncountThinning.cpp`

| Function | Address | What it does |
|---|---|---|
| `encount::EncountThinning::EncountThinning` | `0x02036f98` | Builds the helper that shrinks enemy groups that are too wide for the screen, with nothing removed yet. |
| `encount::EncountThinning::~EncountThinning` | `0x02036fa0` | Cleanup for the group shrinking helper; nothing to release. |
| `encount::EncountThinning::setup` | `0x02036fa4` | Gives the group shrinking helper the lists of monster kinds and counts it will work on. |
| `encount::EncountThinning::execThinning` | `0x02036fac` | Keeps removing enemies, one pass at a time, until the group fits the screen width. |
| `encount::EncountThinning::checkScreenOver` | `0x02036fcc` | Adds up how much screen width the enemy group takes (each monster's width times its count) and returns true if it is too wide for the screen. |
| `encount::EncountThinning::setThinning` | `0x02037028` | Removes one enemy from the largest group in the battle. At first it only trims groups of two or more; after several passes it will also take away the last one. |

### `src/main/encount/EncountTile.cpp`

| Function | Address | What it does |
|---|---|---|
| `encount::Encount::Tile::Tile` | `0x02035080` | Builds the object that holds the monsters of one encounter table entry; nothing to set up. |
| `encount::Encount::Tile::~Tile` | `0x02035090` | Cleanup for that object; nothing to release. |
| `encount::Encount::Tile::unkfunc_dqv_020350a0` | `0x020350a0` | Loads one encounter table entry and rolls the enemy group from it: clears the old group, reads the table, picks which group is used and, when asked, fills in the monsters. |
| `encount::Encount::Tile::unkfunc_dqv_020350e0` | `0x020350e0` | Same as loading an encounter table entry but also stores the time of day first, so the special groups that depend on day or night can be chosen. |
| `encount::Encount::Tile::clearMonsters` | `0x02035128` | Empties the four enemy slots: no monster, a count of zero and no group for each. |
| `pickWeighted` | `0x02035148` | Picks one choice at random where each choice has a weight; a heavier weight makes it more likely. Returns the number of the chosen entry. |
| `encount::Encount::Tile::readTable` | `0x0203518c` | Reads an encounter table record and splits its packed bits into the entry's settings (level, encounter rate, event flags, music) and ten monster groups, each with a weight, a monster and a count, plus one special group. When asked, it turns the stored counts into real counts. |
| `encount::Encount::Tile::setup` | `0x020353c0` | Loads just the basic settings of an encounter table entry (level, encounter rate, event flags and music), without the monster groups. |
| `encount::Encount::Tile::unkfunc_dqv_02035430` | `0x02035430` | Rolls a small value (0, 1 or 2) for the entry using odds taken from its settings; it seems to decide who gets the first move in the battle. |
| `encount::Encount::Tile::pickGroup` | `0x02035540` | Picks which of the entry's groups will appear in this battle, at random according to each group's weight (the special group is included). |
| `encount::Encount::Tile::brewSpecial` | `0x02035598` | If the special group was picked, fills all four enemy slots from the special group's list. On certain times of day it swaps in an alternative special group. |
| `encount::Encount::Tile::brewGroup` | `0x0203562c` | If one of the single-monster groups (five to nine) was picked, puts that one monster and its count into the first enemy slot and empties the other three. |
| `encount::Encount::Tile::brewMonsters` | `0x0203567c` | If one of the five main groups was picked, fills the enemy slots with monsters by adding one at a time, switching between groups at random, until no more fit. |
| `encount::Encount::Tile::pickCount` | `0x020356a8` | Picks how many enemy slots the battle may use, from one to three, at random according to weights in the table entry. It returns that number plus one. |
| `encount::Encount::Tile::pickSmallGroup` | `0x02035704` | Picks one of the five main monster groups at random according to their weights. |
| `encount::Encount::Tile::addMonster` | `0x02035740` | Tries to add one monster of the given group to the enemy line-up: it takes a free slot, or adds to a slot already holding that group if its count limit is not reached. Returns 1 if it added one, 0 if there was no room. |
| `encount::Encount::Tile::unkfunc_dqv_020357bc` | `0x020357bc` | Picks a random encounter table entry whose level suits the given level (between 7 and a limit set by the level), and returns its number. It seems used to build a battle that fits the party. |
| `encount::Encount::Tile::unkfunc_dqv_02035854` | `0x02035854` | Picks a random encounter table entry whose level is between two limits, skipping entries marked as event encounters. If none fit it lowers both limits until one does, and returns its number. |
| `encount::Encount::Special::Special` | `0x02035914` | Builds the object that holds a special enemy group; nothing to set up. |
| `encount::Encount::Special::~Special` | `0x02035918` | Cleanup for the special enemy group object; nothing to release. |
| `encount::Encount::Special::setup` | `0x0203591c` | Reads one special encounter record (a fixed set of up to four monsters with counts) and stores the monsters and counts so the battle can use them. |
| `countOf` | `0x020359d4` | Turns a monster group's size code from the encounter data into an actual head count: codes 0 to 3 mean that many monsters, codes 4 to 7 roll a random count in a range (for example 1 or 2, or 4 to 7), and code 8 means eight. |

### `src/main/encount/TownEncountStep.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownEncountStep::check` | `0x020373f0` | Each step in a town, runs the town's damage floor check, then asks the encounter system whether a random battle starts (only if the stage allows encounters and they are switched on). If one is triggered it locks the player in place so the battle can begin. |
| `TownEncountStep::isEnd` | `0x02037438` | Tells the caller that this step check is always finished at once (always returns 1). |
| `TownEncountStep::start` | `0x0203743c` | When a town step begins, and the stage allows encounters and they are enabled, prepares the encounter system for dungeon-style battles and calls one more unidentified helper. |
