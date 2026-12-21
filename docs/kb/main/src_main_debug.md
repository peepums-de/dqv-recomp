# main: The main program: src/main/debug

[Back to the modules](../README.md)

### `src/main/debug/AutoBattleTest.cpp`

| Function | Address | What it does |
|---|---|---|
| `AutoBattleTest::AutoBattleTest` | `0x02026b3c` | Sets up the debug auto battle tester with its defaults: one play through, tile 1 only, monsters hit at full health, damage allowed after turn 5, and each battle cut off at turn 30. |
| `AutoBattleTest::update` | `0x02026b68` | A debug tool that plays battles by itself and loops through the map tiles' monster groups. Each pass it heals the party, sets the party's battle commands, then starts a battle (a random group or a fixed one), watches the turns on screen, ends it after a turn limit and moves on to the next tile, until all the plays are done and the party's commands are reset. |
| `__sinit_0208b698` | `0x0208b698` | Start-up code the compiler generates to build the global auto battle tester object before the game runs; it seems to just call that object's constructor. |

### `src/main/debug/DebugBattleInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `DebugBattleInfo::DebugBattleInfo` | `0x020271e0` | Sets up the debug battle info screen: nothing shown yet, the first entry selected, status effects on, heap and message numbers off. |
| `DebugBattleInfo::initialize` | `0x020271f8` | Resets the debug battle info screen to the first entry and, for each monster in the fight, reads its health, magic and stats, apparently to prepare the figures it displays. |
| `DebugBattleInfo::draw` | `0x02027288` | Draws the debug battle info screen: optionally the memory use and message numbers, then for the chosen party member or monster its number, command and stats in a window, with an arrow blinking over the monster and a second window for status effects. |
| `DebugBattleInfo::drawHeap` | `0x020273fc` | Draws a small debug box showing the free game memory and the graphics memory in use. |
| `DebugBattleInfo::drawStatusInfo` | `0x02027460` | Draws the stat list of one fighter in the debug battle screen: health, magic, strength, agility and the other stats, attack, defence and damage range; and, if enabled, a second list marking which status effects (sleep, poison, confusion and so on) are on. |
| `DebugBattleInfo::drawMessageIDs` | `0x020278ac` | Draws the short list of message numbers by handing over to the shared debug information screen. |
| `__sinit_0208b6a8` | `0x0208b6a8` | Start-up code the compiler generates to build the global debug battle info object before the game runs; it seems to just call that object's constructor. |

### `src/main/debug/DebugConsole.cpp`

| Function | Address | What it does |
|---|---|---|
| `clearDebugConsole` | `0x02043430` | Clears the whole debug text console and, if console printing is on, writes a title at the top. |
| `debugConsolePrint` | `0x0204348c` | Writes a line of text to the debug console, only if console printing is switched on. |
| `debugConsolePrintfIfEnabled` | `0x020434c8` | Formats a debug message like a printf call and writes it to the console if printing is on; control characters become spaces and the text is cut to 32 characters, the console's width. |

### `src/main/debug/DebugDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `debugConsolePrintf` | `0x02026ffc` | Formats a debug message like a printf call and draws it on the debug text console at the given position. |
| `debugPrint` | `0x02027034` | Draws a plain line of debug text at the given position, unless a menu is being requested. |
| `drawDebugBox` | `0x02027058` | Fills a rectangle on the menu's background layer as a backing for debug text, unless a menu is being requested. |
| `drawDebugWindow` | `0x0202708c` | Draws a framed window with a backing for the debug text, unless a menu is being requested. |
| `initDebugDisplay` | `0x020270dc` | Sets up the debug display: lists the available pages (none, battle info, general info), starts the one that fits the current part of the game, and clears the debug console. |
| `updateDebugDisplay` | `0x0202711c` | Runs every frame to update the debug display: draws the current page, runs the auto battle tester and three other debug tasks, shows a warning when an array overrun has been logged, and flashes a short debug message for a while. |
| `getDebugDisplaySlot` | `0x020271b4` | Chooses which debug page fits the current part of the game: the battle page in battle, the general page for the field parts, and none otherwise. |

### `src/main/debug/DebugInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `DebugInfo::DebugInfo` | `0x020278bc` | Creates the general debug info object with an empty log. |
| `DebugInfo::initialize` | `0x020278ec` | Resets the general debug info: marks the remembered position as not yet known and clears the message number list. |
| `DebugInfo::draw` | `0x02027914` | Draws the general debug info according to which parts are switched on: array warning or log (which take the whole screen), position, message numbers, flags, or else the clock, play time, memory, museum and friends boxes. |
| `DebugInfo::drawArrayWarnings` | `0x020279bc` | Draws a window listing the array overruns recorded so far (index, size and the address of the caller), up to 16, with dashes for the empty rows. |
| `DebugInfo::drawPosition` | `0x02027a38` | Draws the player's position on the debug screen: the party's coordinates and facing, the map name (with its number in town), the town exit link and the walking step counter. The text is rebuilt only when a value changes. |
| `DebugInfo::clearMessageIDs` | `0x02027cdc` | Empties the list of 16 debug message numbers. |
| `DebugInfo::addMessageID` | `0x02027cf0` | Adds a message number to the debug list in the first free slot, ignoring it if the list is full. |
| `DebugInfo::drawMessageIDs` | `0x02027d1c` | Draws a window with the list of up to 16 message numbers shown recently, with dashes for the empty slots. |
| `DebugInfo::drawMessageIDs2` | `0x02027d7c` | Draws a shorter version of the message number window, with only the first 6 entries. |
| `DebugInfo::drawFlags` | `0x02027ddc` | Draws three tables of game flags on the debug screen, with a backing box behind each. |
| `DebugInfo::drawFlagTable` | `0x02027e74` | Draws one table of game flags as rows of 0s and 1s, ten per row; a flag that changed since the last check blinks. |
| `DebugInfo::drawWorldTime` | `0x02027f58` | Draws the world clock on the debug screen: the world time counter, a second time value and the name of the time of day (morning, daytime, evening or night). |
| `DebugInfo::drawPlayTime` | `0x02027fe8` | Draws two clocks on the debug screen, the saved play time and the frame count since start-up, as hours, minutes, seconds and hundredths. |
| `DebugInfo::drawMuseum` | `0x020280e0` | Draws the museum state on the debug screen: its level and a counter, four other values and a star on the current one. |
| `DebugInfo::drawHeap` | `0x020281a0` | Draws a small debug box showing the free game memory and the graphics memory in use. |
| `DebugInfo::drawFriends` | `0x02028204` | Debug screen panel that shows how many friends (recruited monsters) are in the store, both all of them and without the story-event ones, in a small window. |
| `DebugInfo::setShowArrayWarning` | `0x02028258` | Debug setter: turns the on-screen array warning display on or off. |
| `DebugInfo::clearLog` | `0x0202825c` | Empties the debug message log: hides it and wipes all 24 stored lines. |
| `DebugInfo::drawLog` | `0x0202827c` | Debug screen panel that draws the latest 16 lines of the debug message log in a window, reading the 24-line log as a loop that wraps around. |
| `DebugInfo::~DebugInfo` | `0x020282c4` | Constructor of the debug info object: it just starts with an empty log. |
| `__sinit_0208b6b8` | `0x0208b6b8` | Start-up code that seems to build the global debug info object before the game begins (a compiler-generated static initializer for the debug unit). |

### `src/main/debug/DqvDrawStats.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvMapValue::DqvMapValue` | `0x02045eec` | Constructor of a small debug record (a map number paired with a measured value): starts it empty. |
| `DqvMapValue::reset` | `0x02045ef8` | Empties a debug record by setting both the map number and the value to -1, meaning unused. |
| `DqvMapValue::set` | `0x02045f04` | Stores a map number and a measured value in a debug record. |
| `DqvMapValue::getMapNo` | `0x02045f0c` | Returns the map number stored in a debug record. |
| `DqvMapValue::getValue` | `0x02045f10` | Returns the measured value stored in a debug record. |
| `unkfunc_dqv_02045f14` | `0x02045f14` | Keeps a short list of the 'lowest' records for the draw statistics: puts the new map and value in an empty slot, or replaces the largest stored value if the new one is smaller. Used for the amount of free memory. |
| `unkfunc_dqv_02045f74` | `0x02045f74` | Keeps a short list of the 'highest' records for the draw statistics: puts the new map and value in an empty slot, or replaces a stored value that the new one beats. Used for the worst drawing times. |
| `unkfunc_dqv_02045fd4` | `0x02045fd4` | Sorts a list of map and value records so the biggest values come first (simple bubble sort, used before printing the draw statistics). |
| `unkfunc_dqv_02046050` | `0x02046050` | Sorts a list of map and value records so the smallest values come first (simple bubble sort, used before printing the draw statistics). |
| `unkfunc_dqv_020460cc` | `0x020460cc` | Looks up the name of the map in one debug record, as part of printing the draw statistics; the name is fetched but nothing is done with it in this build. |
| `DqvDrawStats::initialize` | `0x020460e4` | Resets the draw statistics debug tool: clears all six top-16 lists of maps and zeroes the running measurements. |
| `DqvDrawStats::update` | `0x0204616c` | Each frame, while the draw statistics are being collected and no screen fade is running, waits a couple of frames after a map loads and then takes a measurement. |
| `DqvDrawStats::start` | `0x02046198` | Starts collecting draw statistics for the current map: turns measuring on, sets a 2 frame wait, and resets the worst times and the lowest free memory figures. |
| `DqvDrawStats::stop` | `0x020461b8` | Stops collecting draw statistics and files the results under the current map number: the worst drawing times go in the 'highest' lists and the lowest free memory and video memory figures in the 'lowest' lists. |
| `DqvDrawStats::print` | `0x02046228` | Sorts the six draw statistics lists (four drawing time lists, free memory, video memory) and goes through each map entry to look up its name for display, then marks the statistics as printed. |
| `DqvDrawStats::measure` | `0x02046310` | Takes one measurement for the draw statistics: records the worst map drawing time seen (kept separately for odd and even frames) and the lowest free game memory and video memory transfer space, in kilobytes. |
