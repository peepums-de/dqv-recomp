# main: The main program: src/main/part

[Back to the modules](../README.md)

### `src/main/part/BattleMenuPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `BattleMenuPart::BattleMenuPart` | `0x02009060` | Builds a battle menu part (a step in the event data that sets up a fight) with its default values: one group of monsters, the first slot holding one monster of kind 0, and the other three slots empty. |
| `BattleMenuPart::initialize` | `0x02009084` | Sets up the debug battle menu screen: puts the cursor and text position at their start, loads the list of battle backgrounds if it is not loaded yet, and fades the screen in. |
| `BattleMenuPart::terminate` | `0x020090bc` | Nothing to clean up when the debug battle menu closes; an empty function. |
| `BattleMenuPart::onExecutePart` | `0x020090c0` | Each frame, moves the menu cursor, switches between the two modes (random encounter or hand-picked monsters), and runs the current mode's input. When A is pressed it checks that the chosen battle background exists, sets up the enemy group (from an encounter tile or from the chosen monsters and counts), and starts the battle directly. |
| `dss::loop` | `0x020091f4` | Small helper that wraps a number around inside a range: past the top it goes to the bottom and past the bottom it goes to the top. Used here for the menu cursor. |
| `BattleMenuPart::onDrawPart` | `0x02009208` | Draws the debug battle menu: the cursor arrow, the current mode's title, and the rows for that mode. |
| `BattleMenuPart::onWindowPart` | `0x02009264` | Nothing to do for this part's window layer; an empty function. |
| `BattleMenuPart::onDebugPart` | `0x02009268` | Draws the title text of the debug battle menu on the debug console. |
| `BattleMenuPart::updateEncountMode` | `0x0200928c` | Handles left and right presses on the row under the cursor in the random encounter mode: changes the encounter tile number, the time of day (none, day, night), the battle background group, or the background map. |
| `dss::clamp` | `0x02009358` | Small helper that keeps a number inside a minimum and maximum. Used for the debug menu's values. |
| `dss::max` | `0x02009368` | Small helper that returns the larger of two numbers. |
| `dss::min` | `0x02009370` | Small helper that returns the smaller of two numbers. |
| `BattleMenuPart::updateSelectMode` | `0x02009378` | Handles left and right presses on the row under the cursor in the hand-picked monsters mode: which of the four enemy groups is being edited, that group's monster number (holding a shoulder button steps by 10), how many of them appear, and the battle background group and map. |
| `BattleMenuPart::drawEncountMode` | `0x02009504` | Draws the rows of the random encounter mode: the encounter tile number, the time of day, and the names of the battle background group and map. |
| `BattleMenuPart::drawSelectMode` | `0x0200959c` | Draws the rows of the hand-picked monsters mode: the group being edited, its monster number and count, the background group and map, and a summary list of all four enemy groups. |
| `__sinit_0208b11c` | `0x0208b11c` | Start-up code that builds the global battle menu part object before the game runs; a compiler generated static initializer. |

### `src/main/part/BattlePart.cpp`

| Function | Address | What it does |
|---|---|---|
| `BattlePart::initialize` | `0x02008f30` | Sets up the battle screen: resets and assigns the video memory banks, picks the single 3D display mode, loads the battle overlay (extra code), starts the battle system and its window system, and fades the screen in. |
| `BattlePart::terminate` | `0x02008fd8` | Tears the battle screen down: shuts down the battle window system and battle system, unloads the battle overlay, and releases the video memory it used. |
| `BattlePart::onExecutePart` | `0x0200901c` | Each frame, runs one step of the battle system. |
| `BattlePart::onDrawPart` | `0x0200902c` | Each frame, draws the battle scene. |
| `BattlePart::onWindowPart` | `0x0200903c` | Each frame, updates and draws the battle's windows (messages and command menus). |
| `BattlePart::onDebugPart` | `0x02009054` | Updates the debug display while in battle. |
| `__sinit_0208b104` | `0x0208b104` | Start-up code that builds the global battle part object before the game runs; a compiler generated static initializer. |

### `src/main/part/BookPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `BookPart::initialize` | `0x0203f324` | Sets up the book screen: resets and assigns the video memory banks, picks the double 3D display mode (both screens), loads the book overlay and a shared overlay, starts the book system, and fades the screen in. |
| `BookPart::terminate` | `0x0203f39c` | Tears the book screen down: shuts down the book system, unloads both overlays, and releases the video memory it used. |
| `BookPart::onExecutePart` | `0x0203f3d4` | Each frame, runs one step of the book system. |
| `BookPart::onDrawPart` | `0x0203f3e0` | Each frame, draws the book screen. |
| `BookPart::onWindowPart` | `0x0203f3ec` | Nothing to do for this part's window layer; an empty function. |
| `BookPart::onDebugPart` | `0x0203f3f0` | Nothing to do for debug output in the book part; an empty function. |
| `__sinit_0208c0d0` | `0x0208c0d0` | Start-up code that builds the global book part object before the game runs; a compiler generated static initializer. |

### `src/main/part/CardCheckPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `CardCheckPart::initialize` | `0x02041954` | Checks the save memory when the game starts and picks what comes next: on a good or empty result it goes on to the menu part, and on the error results it shows one of the game end messages (such as a missing or damaged save card). |
| `CardCheckPart::terminate` | `0x020419c0` | Nothing to clean up for the save check part; an empty function. |
| `CardCheckPart::onExecutePart` | `0x020419c4` | Nothing to run each frame in the save check part; an empty function. |
| `CardCheckPart::onDrawPart` | `0x020419c8` | Nothing to draw in the save check part; an empty function. |
| `CardCheckPart::onWindowPart` | `0x020419cc` | Nothing to do for this part's window layer; an empty function. |
| `CardCheckPart::onDebugPart` | `0x020419d0` | Nothing to do for debug output in the save check part; an empty function. |
| `__sinit_0208c0f0` | `0x0208c0f0` | Start-up code that builds the global save check part object before the game runs; a compiler generated static initializer. |

### `src/main/part/CasinoPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `CasinoPart::initialize` | `0x0203e380` | Sets up the casino screen: resets and assigns the video memory banks, picks the double 3D display mode (both screens), loads the casino overlay and a shared overlay, starts the casino system, and fades the screen in. |
| `CasinoPart::terminate` | `0x0203e3f8` | Tears the casino screen down: shuts down the casino system, unloads both overlays, and releases the video memory it used. |
| `CasinoPart::onExecutePart` | `0x0203e430` | Each frame, runs one step of the casino system. |
| `CasinoPart::onDrawPart` | `0x0203e43c` | Each frame, draws the casino screen. |
| `CasinoPart::onWindowPart` | `0x0203e448` | Nothing to do for this part's window layer; an empty function. |
| `CasinoPart::onDebugPart` | `0x0203e44c` | Nothing to do for debug output in the casino part; an empty function. |
| `__sinit_0208c008` | `0x0208c008` | Start-up code that builds the global casino part object before the game runs; a compiler generated static initializer. |

### `src/main/part/DqvEndingFinPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvEndingFinPart::DqvEndingFinPart` | `0x0208ae38` | Constructor for the ending's final "fin" picture part; it has nothing of its own to set up. |
| `DqvEndingFinPart::~DqvEndingFinPart` | `0x0208ae70` | Destructor for the ending's final "fin" picture part; it has nothing of its own to clean up. |
| `unkfunc_dqv_0208ae8c` | `0x0208ae8c` | Returns the one shared instance of the ending's final "fin" picture part, creating it the first time it is asked for. |
| `DqvEndingFinPart::initialize` | `0x0208aec8` | Prepares the ending's final "fin" picture: loads the first frame as a texture, puts it in video memory, and sets up a sprite showing it on one screen near the middle, then marks the part as running. |
| `DqvEndingFinPart::terminate` | `0x0208af38` | Frees the ending's final "fin" picture: the frame being read, the texture in video memory, and the loaded texture file. |
| `DqvEndingFinPart::execute` | `0x0208af54` | Each frame, advances the ending's final "fin" picture. |
| `DqvEndingFinPart::draw` | `0x0208af5c` | Draws the ending's final "fin" picture as a flat sprite. |
| `DqvEndingFinPart::update` | `0x0208af70` | On every second frame, loads the next numbered picture file and copies its image into the texture on screen, making a short animation. After 181 frames it marks the part as finished. |
| `DqvEndingFinPart::isEnd` | `0x0208affc` | Tells whether the ending's final "fin" picture has finished playing (1 when done, 0 while it still runs). |

### `src/main/part/DqvOpeningPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvOpeningPart::initialize` | `0x0204390c` | Sets up the opening (title movie) screen: resets and assigns the video memory banks, picks the double 3D display mode, turns off the background gradient, loads the opening overlay and a shared overlay, starts the opening director, and fades the screen in. |
| `DqvOpeningPart::terminate` | `0x02043994` | Tears the opening screen down: shuts down the opening director, unloads both overlays, and releases the video memory it used. |
| `DqvOpeningPart::onExecutePart` | `0x020439d8` | Each frame, runs one step of the opening director. |
| `DqvOpeningPart::onDrawPart` | `0x020439e8` | Each frame, draws the opening. |
| `DqvOpeningPart::onWindowPart` | `0x020439f8` | Nothing to do for this part's window layer; an empty function. |
| `DqvOpeningPart::onDebugPart` | `0x020439fc` | Updates the debug display while the opening runs. |
| `DqvOpeningPart::onSwapBuffersPart` | `0x02043a08` | Writes a hardware register at the end of each frame to tell the 3D engine to swap its buffers, with interrupts switched off for the write and restored afterwards. |
| `__sinit_0208c18c` | `0x0208c18c` | Start-up code that builds the global opening part object before the game runs; a compiler generated static initializer. |

### `src/main/part/DqvPartManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTriggerList::DqvTriggerList` | `0x020552c8` | Builds an empty list of 64 trigger slots (events a scene checks every frame), all unset. |
| `DqvTriggerList::~DqvTriggerList` | `0x020552e4` | Destructor of the trigger list; does nothing, there is nothing to release. |
| `DqvTriggerList::clear` | `0x020552e8` | Empties the trigger list by unsetting all 64 slots. |
| `DqvTriggerList::set` | `0x02055304` | Puts a trigger into one numbered slot of the list. |
| `DqvTriggerList::execute` | `0x0205530c` | Runs the trigger list each frame: once the running trigger reports it has ended, it looks for the first trigger whose condition is true, starts it and remembers it as the running one. |
| `DqvTrigger::DqvTrigger` | `0x0205537c` | Constructor of the base trigger type, the thing a scene checks for to know whether an event should start; it sets up nothing else. |
| `DqvTrigger::~DqvTrigger` | `0x0205538c` | Destructor of the base trigger type; does nothing. |
| `DqvPartManager::DqvPartManager` | `0x02055390` | Constructor of the part manager (it runs a scene's pieces); does nothing by itself. |
| `DqvPartManager::~DqvPartManager` | `0x02055394` | Destructor of the part manager; does nothing. |
| `DqvPartManager::getSingleton` | `0x02055398` | Returns the one shared part manager, creating it the first time it is asked for. |
| `DqvPartManager::setPart` | `0x020553ec` | Registers a scene piece (a part) in the manager: its place in the update order, its place in the draw order, and whether it can be switched off. |
| `DqvPartManager::setExecEnable` | `0x02055408` | Switches the update of one registered part on or off. |
| `DqvPartManager::setDrawEnable` | `0x02055414` | Switches the drawing of one registered part on or off. |
| `DqvPartManager::clear` | `0x02055420` | Empties the part manager: removes all 64 parts from both orders, turns everything back on and zeroes the timing figures. |
| `DqvPartManager::initialize` | `0x02055468` | Starts every registered part in order by calling its set-up routine. |
| `DqvPartManager::terminate` | `0x0205549c` | Shuts every registered part down, going from the last slot to the first so they are undone in reverse order. |
| `DqvPartManager::execute` | `0x020554cc` | Updates every registered part once per frame in order (skipping any that are switched off), and records how long each took in game ticks. |
| `DqvPartManager::draw` | `0x0205553c` | Draws every registered part once per frame in draw order (skipping any that are switched off), and records how long each took in game ticks. |
| `DemoPart::DemoPart` | `0x020555b0` | Constructor of the base scene piece (demo part) type; does nothing else. |
| `DemoPart::~DemoPart` | `0x020555c0` | Destructor of the base scene piece type; does nothing. |

### `src/main/part/DqvSlimeRacePart.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSlimeRacePart::initialize` | `0x020420e4` | Sets up the slime race mini game part: clears and assigns the graphics memory banks, switches to the two screen 3D display, loads the two overlays (code modules) it needs, picks the race variant and course from the party and the game's current mode (with a random choice among two otherwise), reserves a 512 KB work area, starts the race, fades in and opens a menu window. |
| `DqvSlimeRacePart::terminate` | `0x02042244` | Tears down the slime race part: clears the button mask, stops the race, frees its work area and unloads the two overlays it used. |
| `DqvSlimeRacePart::onExecutePart` | `0x02042290` | Each frame, advances the slime race; when it reports a result, it copies two values from it into the shared text hook (seems to be numbers shown in messages, such as the prize or placement). |
| `DqvSlimeRacePart::onDrawPart` | `0x020422b4` | Draws the slime race by handing over to the race code. |
| `DqvSlimeRacePart::onWindowPart` | `0x020422bc` | Empty: this part has no window handling. |
| `DqvSlimeRacePart::onDebugPart` | `0x020422c0` | Empty: this part has no debug display. |
| `DqvSlimeRacePart::onSwapBuffersPart` | `0x020422c4` | At the end of the frame, swaps the 3D graphics buffers, with interrupts held off while the hardware register is written. |
| `__sinit_0208c12c` | `0x0208c12c` | Compiler generated start-up routine for the slime race part's file, which seems to build the global object of this part before the game runs. |

### `src/main/part/DqvWirelessPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvWirelessPart::initialize` | `0x02042cbc` | Sets up the wireless (slime touch) part: clears and assigns the graphics memory banks, switches to the two screen 3D display, loads the two overlays it needs, starts the slime touch mini game with a 6 player, wireless style setting, reserves a 512 KB work area, fades in and resets the flag that says the result was already used. |
| `DqvWirelessPart::terminate` | `0x02042d6c` | Tears down the wireless part: clears the button mask, ends the slime touch mini game, frees its work area, marks a value in the shared data as 10 and unloads the two overlays. |
| `DqvWirelessPart::onExecutePart` | `0x02042dc0` | Each frame, advances the slime touch mini game; the first time it reports a finished result, it stores the result and 17 per player values in the shared data, then sends the game back to the town it came from. |
| `DqvWirelessPart::onDrawPart` | `0x02042e1c` | Draws the slime touch mini game by handing over to its code. |
| `DqvWirelessPart::onWindowPart` | `0x02042e24` | Empty: this part has no window handling. |
| `DqvWirelessPart::onDebugPart` | `0x02042e28` | Empty: this part has no debug display. |
| `DqvWirelessPart::onSwapBuffersPart` | `0x02042e2c` | At the end of the frame, swaps the 3D graphics buffers, with interrupts held off while the hardware register is written. |
| `__sinit_0208c16c` | `0x0208c16c` | Compiler generated start-up routine for the wireless part's file, which seems to build the global object of this part before the game runs. |

### `src/main/part/FieldPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `FieldPart::initialize` | `0x020096a0` | Sets up the field part, the part that runs the walk around world: clears and assigns the graphics memory banks, switches to the two screen 3D display, turns off the background gradient, loads the field overlay (code module), starts the field system and the field windows, fades in and starts the debug display. |
| `FieldPart::terminate` | `0x0200972c` | Tears down the field part: shuts down the field windows and the field system, unloads the field overlay, clears the button mask and releases the graphics transfer state. |
| `FieldPart::onExecutePart` | `0x02009770` | Each frame, updates the field world (map, characters, events) and then the field windows (messages and menus on it). |
| `FieldPart::onDrawPart` | `0x02009788` | Each frame, draws the field world and then the field windows over it. |
| `FieldPart::onWindowPart` | `0x020097a0` | Empty: the field part has no extra window handling here. |
| `FieldPart::onDebugPart` | `0x020097a4` | Updates the debug display shown while developing. |
| `FieldPart::onSwapBuffersPart` | `0x020097b0` | At the end of the frame, swaps the 3D graphics buffers, with interrupts held off while the hardware register is written. |
| `__sinit_0208b12c` | `0x0208b12c` | Compiler generated start-up routine for the field part's file, which seems to build the global object of this part before the game runs. |

### `src/main/part/GameEndPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `GameEndPart::GameEndPart` | `0x020419d4` | Constructor of the game end part: starts with its type set to 1 (a message with no next part). |
| `GameEndPart::initialize` | `0x020419e4` | Starts the game end part by fading the screen in. |
| `GameEndPart::terminate` | `0x020419f4` | Empty: nothing to clean up when the game end part ends. |
| `GameEndPart::onExecutePart` | `0x020419f8` | Each frame, if a type is set, opens a message box with the chosen message once; when a next part was requested and the player has dismissed the message, it switches the game to that part and turns itself off. |
| `GameEndPart::onDrawPart` | `0x02041a40` | Empty: the game end part draws nothing itself. |
| `GameEndPart::onWindowPart` | `0x02041a44` | Empty: this part has no window handling. |
| `GameEndPart::onDebugPart` | `0x02041a48` | Empty: this part has no debug display. |
| `GameEndPart::setType` | `0x02041a4c` | Sets which end message to show, with no next part to go to afterwards. |
| `GameEndPart::setTypeAndNextPart` | `0x02041a58` | Sets the kind of end message (types 1 to 5, each with its own message, type 0 or anything else none) and which part to go to once the message is dismissed (-1 for none). |
| `GameEndPart::start` | `0x02041ab8` | Shows a game end message of the given type by choosing it and switching the game to the game end part. |
| `GameEndPart::startWithNextPart` | `0x02041acc` | Shows a game end message of the given type and then moves on to the given part, by choosing both and switching the game to the game end part. |
| `__sinit_0208c100` | `0x0208c100` | Compiler generated start-up routine for the game end part's file, which seems to build the global object of this part before the game runs. |

### `src/main/part/GameStartPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `GameStartPart::initialize` | `0x02041864` | Sets up the game start part (the title and load screen): switches to a single 3D screen display, stops music, fades in, loads an overlay, checks that the save card is usable, and if so opens the load menu and starts the title music; with no usable card it just returns so the update shows an error message. |
| `GameStartPart::terminate` | `0x020418c4` | Tears down the game start part: stops the music and unloads its overlay. |
| `GameStartPart::onExecutePart` | `0x020418d8` | Each frame, shows a message if the save card check failed. Otherwise it watches the load menu: when the player has chosen, it closes the menu and finishes; when they cancel, it closes the menu and starts the debug town. |
| `GameStartPart::onDrawPart` | `0x02041948` | Empty: the game start part draws nothing itself. |
| `GameStartPart::onWindowPart` | `0x0204194c` | Empty hook for the start-up screen's window drawing; this screen has nothing to do here. |
| `GameStartPart::onDebugPart` | `0x02041950` | Empty hook for the start-up screen's debug display; does nothing. |
| `__sinit_0208c0e0` | `0x0208c0e0` | Compiler generated start-up code that builds this file's static objects before the game runs; callers not identified. |

### `src/main/part/MPExchangePart.cpp`

| Function | Address | What it does |
|---|---|---|
| `MPExchangePart::MPExchangePart` | `0x02042e64` | Constructor of the local wireless exchange screen (where two players swap hero cards); does nothing special. |
| `MPExchangePart::initialize` | `0x02042e78` | Sets up the wireless exchange screen: loads its overlay (a code module brought in on demand), prepares video memory and a single 3D display, starts a 30-frame fade in, and turns off the DS sleep mode so the connection is not lost. |
| `MPExchangePart::terminate` | `0x02042f00` | Closes the wireless exchange screen: allows sleep mode again, frees the video memory managers and unloads its overlay. |
| `MPExchangePart::onExecutePart` | `0x02042f20` | The wireless exchange screen's main step, run as a state machine. It shows the talk messages, sends the player's own hero card, waits for another DS and for an A press, receives the other player's card and says whether it was new or already known, handles errors and retries, then fades out and returns to the town. |
| `MPExchangePart::onDebugPart` | `0x02043364` | Each frame in debug mode, keeps the wireless data sharing running. |
| `MPExchangePart::setState` | `0x02043370` | Asks the wireless exchange screen to switch to another state at the end of the frame. |
| `MPExchangePart::updateState` | `0x02043374` | Applies a pending state change on the wireless exchange screen and restarts its frame counter, otherwise counts one more frame in the current state. |
| `MPExchangePart::updateLcdPower` | `0x0204338c` | While waiting for another player, turns the DS screens off when the console lid is folded and back on after the lid has been open for a short moment, so waiting saves battery. |
| `MPExchangePart::playWaitSe` | `0x020433f4` | Plays a waiting sound effect once every 60 frames while searching for another player. |
| `MPExchangePart::restoreLcdAndSleep` | `0x02043410` | Turns the screens back on if they were off and allows the DS to go to sleep again. |
| `MPExchangePart::onWindowPart` | `0x02043428` | Empty hook for the wireless exchange screen's window drawing; does nothing. |
| `MPExchangePart::onDrawPart` | `0x0204342c` | Empty hook for the wireless exchange screen's drawing; the messages are drawn elsewhere. |
| `__sinit_0208c17c` | `0x0208c17c` | Compiler generated start-up code that builds this file's static objects before the game runs; callers not identified. |

### `src/main/part/MenuPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuPart::initialize` | `0x02009948` | Sets up the logo screen: prepares video memory and a double 3D display, loads the publisher logo for the top screen and the developer logo for the bottom screen (a different picture file per region), and starts a 60-frame fade in. |
| `MenuPart::terminate` | `0x02009a6c` | Closes the logo screen: unloads both logo pictures, the renderer and the video memory managers. |
| `MenuPart::onExecutePart` | `0x02009a98` | Counts frames on the logo screen and, after 120 frames (240 for the other regions), starts the next stage once; the callee is named as the staff roll start. |
| `MenuPart::onDrawPart` | `0x02009ad4` | Draws the two logos each frame. |
| `MenuPart::onWindowPart` | `0x02009ae4` | Empty hook for the logo screen's window drawing; does nothing. |
| `MenuPart::onDebugPart` | `0x02009ae8` | Empty hook for the logo screen's debug display; does nothing. |
| `__arraydtor$1711` | `0x02009aec` | Compiler generated code that destroys the array of two logo sprites when the program shuts down. |
| `__sinit_0208b178` | `0x0208b178` | Compiler generated start-up code that builds the logo screen's static objects (the renderer and the two logo sprites) before the game runs. |

### `src/main/part/TitlePart.cpp`

| Function | Address | What it does |
|---|---|---|
| `TitlePart::initialize` | `0x020097d8` | Empty set-up for the title part; the title is not handled here. |
| `TitlePart::terminate` | `0x020097dc` | Empty clean-up for the title part; does nothing. |
| `TitlePart::onExecutePart` | `0x020097e0` | Empty per-frame step for the title part; does nothing. |
| `TitlePart::onDrawPart` | `0x020097e4` | Empty drawing step for the title part; does nothing. |
| `TitlePart::onWindowPart` | `0x020097e8` | Empty hook for the title part's window drawing; does nothing. |
| `TitlePart::onDebugPart` | `0x020097ec` | Empty hook for the title part's debug display; does nothing. |
| `__sinit_0208b144` | `0x0208b144` | Compiler generated start-up code that builds this file's static objects before the game runs; callers not identified. |

### `src/main/part/TownPart.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownPart::initialize` | `0x020097f0` | Sets up the town mode: prepares video memory and a double 3D display, loads the town overlay (a code module brought in on demand), starts the town and town window systems, and fades in over 33 frames. It also tracks the lowest free memory seen, for debugging. |
| `TownPart::terminate` | `0x020098c0` | Closes the town mode: shuts down the town window and town systems, unloads the town overlay and frees the video memory managers. |
| `TownPart::onExecutePart` | `0x02009910` | Runs one frame of the town (people, movement, events) through the town system. |
| `TownPart::onDrawPart` | `0x02009920` | Draws the town through the town system. |
| `TownPart::onWindowPart` | `0x02009930` | Empty hook for the town mode's window drawing; does nothing. |
| `TownPart::onDebugPart` | `0x02009934` | Each frame in debug mode, runs the town system's debug step and updates the debug display. |
| `__sinit_0208b160` | `0x0208b160` | Compiler generated start-up code that builds this file's static objects before the game runs; callers not identified. |
