# main: The main program: src/main/global

[Back to the modules](../README.md)

### `src/main/global/Application.cpp`

| Function | Address | What it does |
|---|---|---|
| `DssApplication::unkfunc_02057f8c` | `0x02051658` | Start-up of the game application: sets up the system, clears video memory, initialises the sleep control and the random number generator, then lets the game's own setup step run. |
| `DssApplication::unkfunc_02057fc4` | `0x02051690` | Hands control to the game's main loop (the global game object runs until the game ends). |
| `__sinit_0208c764` | `0x0208c764` | Compiler-made start-up code that runs before the game begins and seems to build the global application object; callers not identified. |

### `src/main/global/DqvGameEndCheck.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvGameEndCheck::DqvGameEndCheck` | `0x0203f2a0` | Empty constructor for the object that checks whether the game has reached its ending part. |
| `DqvGameEndCheck::~DqvGameEndCheck` | `0x0203f2a4` | Empty destructor for the object that checks whether the game has reached its ending part. |
| `DqvGameEndCheck::isGameEndPart` | `0x0203f2a8` | Says whether the game is currently in part 4, which seems to be the town part where the game can be ended or reset from. |
| `__sinit_0208c0b0` | `0x0208c0b0` | Compiler-made start-up code that runs before the game begins and seems to build the game end check object and register its clean-up. |

### `src/main/global/DqvGameStart.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvGameStart::setup` | `0x0201357c` | Sets up the town and map link bookkeeping at the start of a game: clears the counts of links and the Rura flag, and fills the table of eight town exits that loop to each other (which exit leads to which town exit and map number). |
| `DqvGameStart::setExtraFieldPos` | `0x02013658` | Chooses where the player appears when arriving in the field (world map) from a town, using the stored offset and direction depending on how the link was set up. Nudges the height up a little on one special terrain type, then clears the link. |
| `DqvGameStart::checkFieldLink` | `0x020136f4` | Checks whether a field symbol (a place on the world map) has a link in the table. A type 3 link starts the linked town and locks the player in place; a type 4 link is passed back as a code. Returns the link type or 0. |
| `DqvGameStart::checkExtraTownPos` | `0x02013758` | Decides where the player stands when arriving in a town through a special link: either at a stored position and direction, or at the town position moved by an offset. Returns whether it applied one and clears the link. |
| `DqvGameStart::setExtraExitTown` | `0x0201379c` | Sets up leaving through a town exit into another town: records the exit number, starts the town with the given map number, marks the link as a town exit and locks the player so they cannot move during the change. |
| `DqvGameStart::setExtraLinkTown` | `0x020137c4` | Sets up a jump to a town at a fixed position and direction: starts the town with the given map number and stores the position and direction for when it loads. |
| `DqvGameStart::setLinkDataOffset` | `0x020137f4` | Adds or updates an entry in the map link table, with an extra position offset. Ignores it if it is for another map than the current one; an existing entry with the same starting ID is replaced. |
| `DqvGameStart::setLinkData` | `0x02013868` | Adds or updates an entry in the map link table with no position offset. Ignores it if it is for another map than the current one; an existing entry with the same starting ID is replaced. |
| `DqvGameStart::checkTownMapLink` | `0x020138e8` | When the player steps on a town exit, looks up its link and carries out the move: to another town, out to the world map (with the arrival offset), or one of the special types, returning a code for which kind of link was taken or 0 if none. |
| `DqvGameStart::setExtraExitField` | `0x02013a40` | Sets up a jump out to the field (world map) at a given position: stores the arrival position, picks the field symbol and field type, starts the field and locks the player during the change. |
| `DqvGameStart::setTownINN` | `0x02013a98` | Remembers the player's current town spot and facing direction as the place to return to, used when the player rests at an inn, by setting up a link back to this town. |
| `DqvGameStart::setMonstarBookLink` | `0x02013ae4` | Prepares the return trip from the monster book: raises a flag in the party info, then sets up a link back to where the player was, either the town spot or the field position, depending on where the player came from. |
| `DqvGameStart::getFieldTypeBySurface` | `0x02013b84` | Looks up a field symbol by its ID in the field symbol table and returns its field type (the low two bits of its flags). Returns 0 if not found. |
| `DqvGameStart::eraseSurface` | `0x02013bf8` | Marks a collision surface in the town map as erased (removed) or not, depending on the link type, so a blocked path can open. Does nothing when no map number is given. |
| `DqvGameStart::getFieldTypeBySymbol` | `0x02013c2c` | Looks up a field symbol in the field symbol table and returns its field type (the low two bits of its flags). Returns 0 if not found. |
| `DqvGameStart::checkFieldRectLinkNo` | `0x02013c98` | Checks whether a position on the field lies inside one of the stored rectangular link areas and returns the number of the first one, or -1 if none. |
| `DqvGameStart::checkFieldRectLinkByType` | `0x02013d00` | Checks whether the player is in a rectangular link area of a given type and, if so, carries out the move: type 7 starts a town, types 8 to 10 start the field with the matching field type. Returns the result or 0. |
| `DqvGameStart::checkEraseSymbolNo` | `0x02013db4` | Says whether any link in the table of type 4 (an erased surface) uses the given ID. |
| `DqvGameStart::setExtraLinkFieldAbsPos` | `0x02013de0` | Sets up a jump to the field at an exact position and direction: locks the player, stores the position, picks the field type and starts the field. |
| `DqvGameStart::setRuraLink` | `0x02013e1c` | Sets up the player's return from the Rura spell (the warp spell): chooses the town or field place to go back to from the recorded vehicle or town, starts that town or field, and updates the ship's stored position. |
| `DqvGameStart::setRanaLink` | `0x02013f94` | Sets up the return after a special event link: in part 4 it goes back to the saved town exit, in part 6 it goes back to the field position, then resets some party info and a stored value. |
| `DqvFieldUnk02130e54::getPosition` | `0x02014034` | Returns the position stored in this small field object. |
| `DqvGameStart::unkfunc_dqv_0201403c` | `0x0201403c` | Writes one entry in the map link table (starting ID, destination ID, type, offset and the map numbers if given). In part 4 it also erases the matching collision surface when needed. |
| `DqvGameStart::startExitLoop` | `0x02014090` | Looks up an exit number in the table of eight looping town exits and, if found, starts the town it leads to. Returns 1 when it did and 0 when not. |
| `DqvGameStart::unkfunc_dqv_020140d8` | `0x020140d8` | Sends the player to the field at the origin position for a fixed field symbol (0x56); the exit number given is not used. |
| `DqvGameStart::unkfunc_dqv_020140f8` | `0x020140f8` | Says whether a field symbol is the special one with the ID 0x56. |
| `__sinit_0208b328` | `0x0208b328` | Compiler-made start-up code that runs before the game begins and seems to build the map link manager object (and register its clean-up) used for town and field links. |

### `src/main/global/DqvGlobal.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvGlobal::DqvGlobal` | `0x02009b04` | Constructor of the game's global state: picks the first town's map number, sets the default map names, clears the arena and part change flags, and sets the arena's map number. |
| `DqvGlobal::~DqvGlobal` | `0x02009b4c` | Destructor of the game's global state (does nothing of note). |
| `DqvGlobal::initialize` | `0x02009b50` | Resets the game's global state at start-up: sets a base value and then resets the game status. |
| `DqvGlobal::startGame` | `0x02009b60` | Starts the game proper: asks for part 3 as the next game part and fades the screen out to black over 30 frames. |
| `DqvGlobal::startFirstTown` | `0x02009b88` | Starts the first town: sets its map name, asks for part 4 (town) as the next game part and fades out to black. |
| `DqvGlobal::startDebugTown` | `0x02009bbc` | Starts the debug town: sets its map name, asks for part 4 (town) as the next game part and fades out to black. |
| `DqvGlobal::startTown` | `0x02009bf0` | Starts a town by map number: sets the map name, asks for part 4 (town) next, fades out to black and flags that the game part is changing. |
| `DqvGlobal::startTown` | `0x02009c28` | A second entry for the same code as the town start by map number (it seems to be the same function seen twice by the address table). |
| `DqvGlobal::unkfunc_dqv_02009c3c` | `0x02009c3c` | Changes to game part 7 with no map name, fading out to black and flagging the part change. |
| `DqvGlobal::unkfunc_dqv_02009c70` | `0x02009c70` | Changes to game part 9 with no map name, fades out to black, flags the part change and sets two flags (one in the global state, one in the party info) that seem to mark a return trip. |
| `DqvGlobal::unkfunc_dqv_02009cac` | `0x02009cac` | Changes to game part 10 with no map name, fades out to black, flags the part change and sets two flags (one in the global state, one in the party info) that seem to mark a return trip. |
| `DqvGlobal::unkfunc_dqv_02009ce8` | `0x02009ce8` | Changes to game part 8 with no map name, fading out to black and flagging the part change. |
| `DqvGlobal::unkfunc_dqv_02009d1c` | `0x02009d1c` | Changes to game part 22 with no map name, sets a flag in the party info and fades out to black. |
| `DqvGlobal::setMinigame` | `0x02009d54` | Stores which minigame is being played. |
| `DqvGlobal::getMinigame` | `0x02009d58` | Returns which minigame is being played. |
| `DqvGlobal::setOpeningScene` | `0x02009d5c` | Stores which opening scene to show. |
| `DqvGlobal::getOpeningScene` | `0x02009d60` | Returns which opening scene to show. |
| `DqvGlobal::setGameStatus` | `0x02009d64` | Stores the game's overall status value. |
| `DqvGlobal::getGameStatus` | `0x02009d68` | Returns the game's overall status value. |
| `DqvGlobal::setRanarutaFlag` | `0x02009d6c` | Stores the Ranaruta flag (a game-wide on/off value whose exact meaning is not identified). |
| `DqvGlobal::getRanarutaFlag` | `0x02009d70` | Returns the Ranaruta flag. |
| `DqvGlobal::getMapName` | `0x02009d74` | Returns the name of the map the player is going to (the current map's name). |
| `DqvGlobal::setMapName` | `0x02009d78` | Switches the game to a new map number: remembers the previous map number and name, then looks up and stores the new map's name. |
| `DqvGlobal::getMapNameOf` | `0x02009dac` | Looks up the name of a map by its number in the character data and copies it into the given buffer. |
| `DqvGlobal::mapNoOf` | `0x02009dc8` | Does the reverse lookup: given a map name, finds its map number in the character data. |
| `DqvGlobal::isAreaChange` | `0x02009df8` | Tells whether the last map change moved into a different area, by comparing the first two characters of the old and new map names. |
| `DqvGlobal::getFieldType` | `0x02009e18` | Returns the current field type (the kind of overworld the player is in). |
| `DqvGlobal::startField` | `0x02009e1c` | Starts the overworld: sets the map name, asks the game to switch to the field part, and fades the screen to black over 30 frames while it changes. |
| `DqvGlobal::acceptBattle` | `0x02009e54` | Begins a random battle once the player accepts it: plays the battle music for the tile, locks the player, remembers which game part to return to, switches to the battle part, plays the encounter effect and fades out. |
| `DqvGlobal::directStartBattle` | `0x02009eb8` | Begins a scripted battle directly, without the random encounter effect: locks the player, plays battle music 10, remembers the part to return to, switches to the battle part and fades out quickly. |
| `DqvGlobal::endBattle` | `0x02009efc` | Handles the end of a battle. After a win it returns to the part the player came from. After a party wipeout it clears battle state, halves the gold, resets the battle counters and returns the party to the last town; in the arena it sends the player back to the arena's return point instead. Fades out at the end. |
| `DqvGlobal::setArenaReturn` | `0x02009fe0` | Remembers where to send the player after an arena battle (map, position and facing) and marks the arena as active. |
| `DqvGlobal::startTitle` | `0x02009ffc` | Starts the title screen: sets the map name, switches to the opening/ending part in scene 1 and fades out. |
| `DqvGlobal::startStaffRoll` | `0x0200a04c` | Starts the staff roll: sets the map name, switches to the opening/ending part in scene 0 and fades out. |
| `DqvGlobal::startEndingPetals` | `0x0200a098` | Starts the ending petals scene: switches to the opening/ending part in scene 2 and fades out. |
| `DqvGlobal::startTheEnd` | `0x0200a0e4` | Starts the final "The End" scene: switches to the opening/ending part in scene 3 and fades out. |
| `DqvGlobal::startLogo` | `0x0200a130` | Starts the logo screens by switching to the first game part and fading out. |
| `DqvGlobal::isNextPart` | `0x0200a158` | Tells whether the part that is about to start is the given one. |
| `DqvGlobal::fadeOutBlack` | `0x0200a174` | Starts a fade to black over the given number of frames, unless a fade out is already running. If a fade in was running it is cancelled first. |
| `DqvGlobal::fadeOutWhite` | `0x0200a1bc` | Starts a fade to white over the given number of frames, unless a white fade out is already running. |
| `DqvGlobal::fadeInBlack` | `0x0200a1e8` | Starts a fade in from black over the given number of frames. |
| `DqvGlobal::fadeInWhite` | `0x0200a204` | Starts a fade in from white over the given number of frames. |
| `DqvGlobal::fadeIn` | `0x0200a220` | Starts a fade in from whichever colour the screen was faded to, over the given number of frames. |
| `DqvGlobal::updateMapType` | `0x0200a23c` | Remembers the previous map type and looks up the type of the current map (for example town, field or dungeon). |
| `DqvGlobal::unkfunc_dqv_0200a254` | `0x0200a254` | If a certain check passes, removes a few story flags (one from one flag list and two from another). |
| `DqvGlobal::unkfunc_dqv_0200a280` | `0x0200a280` | If a certain check passes, clears a whole flag list. |
| `DqvGlobal::unkfunc_dqv_0200a298` | `0x0200a298` | If a certain check passes, runs another routine with the value 1 and returns 1; otherwise returns 0. |
| `GlobalChangePart::update` | `0x0200a2b0` | Each frame, once the screen fade has finished, tells the game which part to switch to and marks the change as handed over. |
| `GlobalChangePart::isEnd` | `0x0200a2d4` | Tells whether the part change has been handed over (no change is pending). |
| `GlobalChangePart::setNextPart` | `0x0200a2e4` | Sets which game part to switch to. |
| `GlobalFade::GlobalFade` | `0x0200a2e8` | Sets up the screen fade object: no fade running, brightness zero, and the fade allowed to change the screen brightness. |
| `GlobalFade::update` | `0x0200a304` | Does nothing; the fade does its work when drawn. |
| `GlobalFade::draw` | `0x0200a308` | Each frame, advances the fade by one step and works out the screen brightness (from -16 black to +16 white) for the current kind of fade, then applies it to both the top and bottom screens. |
| `GlobalFade::isEnd` | `0x0200a388` | Tells whether the fade has finished. |
| `GlobalFade::fadeOutBlack` | `0x0200a39c` | Starts a fade to black over the given number of frames, carrying on from the current brightness so a half done fade does not jump. Ignored if the fade is being skipped. |
| `GlobalFade::fadeOutWhite` | `0x0200a3dc` | Starts a fade to white over the given number of frames. Ignored if the fade is being skipped. |
| `GlobalFade::fadeInBlack` | `0x0200a400` | Starts a fade in over the given frames, from black or from white depending on which fade out was running. Ignored if the fade is being skipped. |
| `GlobalFade::fadeInWhite` | `0x0200a438` | Starts a fade in from white over the given frames (from black if a black fade out was running). Ignored if the fade is being skipped. |
| `GlobalFade::fadeIn` | `0x0200a464` | Starts a fade in over the given frames, picking black or white to match the fade out that was running. Ignored if the fade is being skipped. |
| `GlobalFade::isFadeEnd` | `0x0200a49c` | Tells whether the fade has run all its frames. |
| `GlobalFade::isFadeOutBlack` | `0x0200a4ac` | Tells whether a fade to black is running and the screen is already partly dark. |
| `GlobalFade::isFadeInBlack` | `0x0200a4c0` | Tells whether a fade in from black is running and the screen is still partly dark. |
| `GlobalFade::isFadeOutWhite` | `0x0200a4d4` | Tells whether a fade to white is running and the screen is already partly bright. |
| `GlobalWaitPart::update` | `0x0200a4e8` | Does nothing; the wait counts its frames when drawn. |
| `GlobalWaitPart::draw` | `0x0200a4ec` | Each frame, advances the wait by one frame up to its set length. |
| `GlobalWaitPart::isEnd` | `0x0200a504` | Tells whether the wait is over. |
| `GlobalWaitPart::isRunning` | `0x0200a518` | Tells whether the wait is still running; when it has run its full length it also sets a small screen blur (8, 8) and reports done. |
| `GlobalPartBase::draw` | `0x0200a538` | Empty drawing step for the base kind of global game part. |
| `__sinit_0208b1c4` | `0x0208b1c4` | Start-up code for this file that sets up its global objects (such as the screen fade) before the game runs; the body was not found in the source so this is a reasonable reading. |

### `src/main/global/DqvMenuBg.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvMenuBg::DqvMenuBg` | `0x02032550` | Sets up the menu background object with no mode and its flags cleared. |
| `DqvMenuBg::~DqvMenuBg` | `0x0203255c` | Destructor of the menu background object; does nothing. |
| `DqvMenuBg::initialize` | `0x02032560` | Starts the menu background in its default mode, marks its three slots as unused (-1) and zeroes its nine values. |
| `DqvMenuBg::setUseBank` | `0x0203258c` | Turns the "uses the video memory bank" flag on or off. |
| `DqvMenuBg::isUseBank` | `0x020325a4` | Tells whether the "uses the video memory bank" flag is on. |
| `DqvMenuBg::unkfunc_dqv_020325b4` | `0x020325b4` | Turns one of the menu background's flags (value 4) on or off; its exact meaning is not identified. |
| `DqvMenuBg::unkfunc_dqv_020325cc` | `0x020325cc` | Tells whether the menu background flag with value 4 is on. |
| `DqvMenuBg::unkfunc_dqv_020325dc` | `0x020325dc` | Turns one of the menu background's flags (value 8) on or off; its exact meaning is not identified. |
| `DqvMenuBg::unkfunc_dqv_020325f4` | `0x020325f4` | Tiny getter: reports whether a menu background flag (bit 8) is set; its meaning is not identified. |
| `DqvMenuBg::setMedalExplained` | `0x02032604` | Sets or clears the flag that remembers the player has already had the mini medal rewards explained. |
| `DqvMenuBg::isMedalExplained` | `0x0203261c` | Tiny getter: reports whether the mini medal explanation has already been given. |
| `DqvMenuBg::unkfunc_dqv_0203262c` | `0x0203262c` | Sets or clears one of a few menu background flags chosen by an index (0, 1 or 3). Turning on flag 1 also turns off flag 0; what each flag shows is not identified. |
| `DqvMenuBg::unkfunc_dqv_0203268c` | `0x0203268c` | Reads back the menu background flag picked by an index (0, 1 or 3); other indexes report 1. |
| `DqvMenuBg::unkfunc_dqv_020326dc` | `0x020326dc` | Stores a menu background mode (1 to 3) and sets two shared status values to match: mode 1 turns the shared status flag off, modes 2 and 3 turn it on with a second value of 1 or 2. |
| `__sinit_0208bd9c` | `0x0208bd9c` | Start-up code the compiler generates to build the global menu background object before the game runs. |

### `src/main/global/DqvMuseum.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvMuseum020f0ed8::DqvMuseum020f0ed8` | `0x020422e0` | Constructor for the museum record, the object that holds the town specialty collection and visitors met through the wireless meeting feature (seems to be). |
| `DqvMuseum020f0ed8::~DqvMuseum020f0ed8` | `0x02042318` | Destructor for the museum record; it has nothing of its own to clean up. |
| `DqvMuseum020f0ed8::initialize` | `0x02042344` | Resets the museum record to a blank start: clears the player's own visitor entry and all 24 stored visitors, fills the 51 town slots with their map and ID from a fixed table (nothing collected yet), and zeroes the level and score totals. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020423b8` | `0x020423b8` | Removes one visitor from the list of 24, closes the gap by moving the later ones up, then refreshes the town slots linked to the visitors. |
| `DqvMuseum020f0ed8::findEnvoy` | `0x0204248c` | Looks for a stored visitor with a given ID among the 24 slots and returns its position, or -1 if none matches. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020424b4` | `0x020424b4` | Counts how many of the 24 visitor slots are in use. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020424d0` | `0x020424d0` | Finds the first empty visitor slot and returns its position, or -1 if all 24 are full. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020424f0` | `0x020424f0` | Makes a backup copy of the player's own visitor entry. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042568` | `0x02042568` | Restores the player's own visitor entry from the backup copy. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020425e0` | `0x020425e0` | Clears the backup copy of the player's own visitor entry. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020425f0` | `0x020425f0` | Finds the town slot (out of 51) that belongs to a given map ID and returns its position, or -1 if there is none. |
| `DqvMuseum020f0ed8::findSpecialty` | `0x02042618` | Looks for the town slot (among the first 26) that holds a given specialty item and returns its position, or -1 if none does. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042640` | `0x02042640` | Returns the museum's current level; if it has not been worked out yet (level 0), calculates it first. |
| `DqvMuseum020f0ed8::unkfunc_dqv_0204265c` | `0x0204265c` | Looks up each visitor's data (the player's own entry plus the 24 stored ones) and copies the specialty item each one brings into the matching town slots (26 onward). |
| `DqvMuseum020f0ed8::unkfunc_dqv_020426d4` | `0x020426d4` | Refreshes the museum from scratch: updates the visitor-linked slots, then rebuilds the specialty records and the level. |
| `DqvMuseum020f0ed8::unkfunc_dqv_020426e4` | `0x020426e4` | Loads the specialty goods table and copies the matching record into each of the 51 town slots by its item, then recalculates the score and level. |
| `DqvMuseum020f0ed8::getSpecialty` | `0x02042728` | Finds the specialty goods record for a given item in the table and returns it; if the item is not listed, returns the first (empty) record. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042774` | `0x02042774` | Works out the museum's totals. For every filled town slot in the three display rooms it adds the item's score (a bonus for the first copy, a smaller one for repeats), a penalty if the item is too low in grade for the room, and three extra category totals. The total then sets the museum level from 1 to 5 (80, 220, 350 and 400 are the steps), and finally unlocks visitors. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042928` | `0x02042928` | Compares the three category totals and returns which one is highest (0, 1 or 2), preferring the earlier on a tie. |
| `DqvMuseum020f0ed8::unkfunc_dqv_0204295c` | `0x0204295c` | Puts a new specialty item into the town slot for a given map ID and returns the item that was there before, or -1 if the map has no slot. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042990` | `0x02042990` | Takes in a visitor's data received from another player: remembers it, finds that visitor's slot (or the first free one), and copies in the ID, name, hero name and comment, then marks that visitor type as met. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042a38` | `0x02042a38` | Counts how many town slots on a given map hold an item (any non-empty slot). |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042a64` | `0x02042a64` | Counts how many town slots on a given map hold one particular item. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042a90` | `0x02042a90` | Checks whether an item completes the full set: 12 copies in the first room, 8 in the second and 1 in the third. Returns 1 if so, otherwise 0. |
| `DqvMuseum020f0ed8::unkfunc_dqv_02042adc` | `0x02042adc` | Goes through the 63 visitor types and marks as unlocked those that qualify: ones with no condition, and ones whose required item has been collected, as long as the museum level is high enough. |
| `__sinit_0208c13c` | `0x0208c13c` | Start-up code the compiler generates to build the global museum record before the game runs. |

### `src/main/global/DqvPartPresets.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_020443c0` | `0x020443c0` | Part preset: switches off the usual set of game parts, then turns part 2 back on. |
| `unkfunc_dqv_020443d4` | `0x020443d4` | Part preset: switches off the usual set of game parts, then turns parts 2 and 7 on. |
| `unkfunc_dqv_020443f4` | `0x020443f4` | Part preset: switches off the usual set of game parts, then turns part 3 on. |
| `unkfunc_dqv_02044408` | `0x02044408` | Part preset: switches off the usual set of game parts, then turns part 5 on. |
| `unkfunc_dqv_0204441c` | `0x0204441c` | Part preset: switches off the usual set of game parts, then turns part 4 on. |
| `unkfunc_dqv_02044430` | `0x02044430` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_0204443c` | `0x0204443c` | Part preset: switches off the usual set of game parts, then turns part 9 on. |
| `unkfunc_dqv_02044450` | `0x02044450` | Part preset: switches off the usual set of game parts, then turns part 4 on (same as another preset). |
| `unkfunc_dqv_02044464` | `0x02044464` | Part preset: switches off the usual set of game parts, then turns parts 6 and 7 on. |
| `unkfunc_dqv_02044484` | `0x02044484` | Part preset: switches off the usual set of game parts, then turns parts 6, 7 and 9 on. |
| `unkfunc_dqv_020444b0` | `0x020444b0` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_020444bc` | `0x020444bc` | Part preset: switches off the usual set of game parts, then turns parts 6 and 7 on. |
| `unkfunc_dqv_020444dc` | `0x020444dc` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_020444e8` | `0x020444e8` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_020444f4` | `0x020444f4` | Part preset: switches off the usual set of game parts, then turns part 5 on. |
| `unkfunc_dqv_02044508` | `0x02044508` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_02044514` | `0x02044514` | Part preset: switches off the usual set of game parts and turns none back on. |
| `unkfunc_dqv_02044520` | `0x02044520` | Part preset: switches off the usual set of game parts, then turns parts 6, 7 and 9 on. |
| `unkfunc_dqv_0204454c` | `0x0204454c` | Part preset: switches off the usual set of game parts, then turns part 9 on. |
| `unkfunc_dqv_02044560` | `0x02044560` | Switches off the running of parts 2, 3, 4, 5, 6, 7 and 9 in the part manager; the presets call this first to start from a clean slate. |
| `unkfunc_dqv_020445b0` | `0x020445b0` | Part preset (second family): resets the part set with a helper, then turns parts 3 and 17 on. |
| `unkfunc_dqv_020445d0` | `0x020445d0` | Part preset (second family): resets the part set with a helper, then turns parts 3, 17 and 14 on. |
| `unkfunc_dqv_020445fc` | `0x020445fc` | Part preset (second family): resets the part set with a helper, then turns parts 3 and 14 on. |
| `unkfunc_dqv_0204461c` | `0x0204461c` | Part preset (second family): resets the part set with a helper, then turns parts 17 and 14 on. |
| `unkfunc_dqv_0204463c` | `0x0204463c` | Part preset (second family): resets the part set with a helper, then turns parts 4, 17, 11 and 19 on. |
| `unkfunc_dqv_02044670` | `0x02044670` | Part preset (second family): resets the part set with a helper, then turns parts 17 and 11 on. |
| `unkfunc_dqv_02044690` | `0x02044690` | Part preset (second family): resets the part set with a helper, then turns parts 17 and 11 on (same as another preset). |
| `unkfunc_dqv_020446b0` | `0x020446b0` | Town preset: switches the town's optional parts off, then turns on parts 7 and 17 (the part manager runs only the enabled ones). Started by one of the town's triggers. |
| `unkfunc_dqv_020446d0` | `0x020446d0` | Town preset: switches the town's optional parts off, then turns on parts 5 and 17. |
| `unkfunc_dqv_020446f0` | `0x020446f0` | Town preset: switches the town's optional parts off, then turns on parts 6 and 17. |
| `unkfunc_dqv_02044710` | `0x02044710` | Town preset: switches the town's optional parts off, then turns on parts 17 and 21 (21 is the window part). |
| `unkfunc_dqv_02044730` | `0x02044730` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 11, 12 and 14. |
| `unkfunc_dqv_02044770` | `0x02044770` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11 and 14. |
| `unkfunc_dqv_020447b0` | `0x020447b0` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11, 13, 14 and 16. |
| `unkfunc_dqv_02044804` | `0x02044804` | Town preset: switches the town's optional parts off, then leaves only part 17 on. |
| `unkfunc_dqv_02044818` | `0x02044818` | Town preset: switches the town's optional parts off, then turns on parts 17 and 16. |
| `unkfunc_dqv_02044838` | `0x02044838` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11, 13 and 16. |
| `unkfunc_dqv_02044880` | `0x02044880` | Town preset: switches the town's optional parts off, then turns on parts 17 and 16. |
| `unkfunc_dqv_020448a0` | `0x020448a0` | Town preset: switches the town's optional parts off, then leaves only part 17 on. |
| `unkfunc_dqv_020448b4` | `0x020448b4` | Town preset: switches the town's optional parts off, then turns on parts 4, 17, 8, 10 and 11. |
| `unkfunc_dqv_020448f4` | `0x020448f4` | Town preset: switches the town's optional parts off, then turns on parts 4, 17, 8, 10, 11 and 16. |
| `unkfunc_dqv_0204493c` | `0x0204493c` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11, 13, 14, 16 and 19. |
| `unkfunc_dqv_02044998` | `0x02044998` | Town preset: switches the town's optional parts off, then leaves only part 17 on. |
| `unkfunc_dqv_020449ac` | `0x020449ac` | Town preset: switches the town's optional parts off, then leaves only part 17 on. |
| `unkfunc_dqv_020449c0` | `0x020449c0` | Town preset: switches the town's optional parts off, then leaves only part 17 on. |
| `unkfunc_dqv_020449d4` | `0x020449d4` | Town preset: switches the town's optional parts off, then turns on parts 5 and 17. Started by one of the town's triggers. |
| `unkfunc_dqv_020449f4` | `0x020449f4` | Town preset: switches the town's optional parts off, then turns on parts 6 and 17. |
| `unkfunc_dqv_02044a14` | `0x02044a14` | Town preset: switches the town's optional parts off, then turns on parts 17 and 8. |
| `unkfunc_dqv_02044a34` | `0x02044a34` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11, 12, 13, 14 and 16. Called from a town part's code. |
| `unkfunc_dqv_02044a90` | `0x02044a90` | Town preset: switches the town's optional parts off, then turns on parts 17, 8, 10, 11, 13, 14 and 16. Called from a town part's code. |
| `unkfunc_dqv_02044ae4` | `0x02044ae4` | Town preset: switches the town's optional parts off, then leaves only part 17 on. Also used by the sound step command's start. |
| `unkfunc_dqv_02044af8` | `0x02044af8` | Switches off 16 of the town's parts (3 to 8, 10 to 14, 16, 17, 19 to 21) in the part manager. Every town preset calls this first and then turns its own set back on. |

### `src/main/global/DqvSaveInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSaveInfo::DqvSaveInfo` | `0x02043adc` | Sets up the save information record: a count of 0, a second value of 0 and a third value of 1. |
| `DqvSaveInfo::~DqvSaveInfo` | `0x02043af8` | Destructor of the save information record; it does nothing. |
| `unkfunc_dqv_02043afc` | `0x02043afc` | Returns the one shared save information record, creating it the first time it is asked for. |

### `src/main/global/DqvSpecialty.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020f2490::Entry::unkfunc_dqv_02042098` | `0x02042098` | Changes the specialty item of a town (the local product shown in town menus) and refreshes the related record. If the player is standing in that town's map, it removes the old item's mark from the map object and shows the new one. |

### `src/main/global/DqvStageFlags.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvStageFlags::initialize` | `0x02031954` | Resets the map's shared state when a new game or stage starts: the time of day, the parchment map's symbols, veil, furniture and door flags, the vehicle and world map positions, the ride state, the puzzle board, and a handful of counters. Seems to be the starting point for all of these values. |
| `DqvStageFlags::unkfunc_dqv_02031af8` | `0x02031af8` | Copies the stage flags (map symbols, map veil, furniture, broken objects, opened doors and the saved positions) into the save data. Broken objects are only stored for one save type; otherwise they are saved as cleared. |
| `DqvStageFlags::unkfunc_dqv_02031bb0` | `0x02031bb0` | Loads the stage flags back from the save data (map symbols, map veil, furniture, broken objects and the saved positions). Seems to copy the door flags the wrong way round, writing the current ones into the save data instead of reading them. |
| `DqvStageFlags::setMapVeil` | `0x02031c64` | Covers the whole parchment map with its veil (nonzero) or clears the veil from all of it (zero). |
| `DqvStageFlags::unkfunc_dqv_02031c90` | `0x02031c90` | Uncovers one square of the parchment map's veil from a position, except in chapter 5. Seems to be how the map fills in as the player explores. |
| `DqvStageFlags::isMapVeil` | `0x02031cc8` | Asks whether one square of the parchment map is still under the veil. |
| `DqvStageFlags::setSymbolFlag` | `0x02031ce0` | Marks one parchment map symbol as found, by index. |
| `DqvStageFlags::getSymbolFlag` | `0x02031d08` | Asks whether one parchment map symbol has been found. |
| `DqvStageFlags::initSymbolFlag` | `0x02031d34` | Clears all the parchment map symbol flags. |
| `DqvStageFlags::setFurnFlag` | `0x02031d44` | Marks one piece of furniture as present or owned, by index. |
| `DqvStageFlags::getFurnFlag` | `0x02031d6c` | Asks whether one piece of furniture is flagged, by index. |
| `DqvStageFlags::removeFurnFlag` | `0x02031d9c` | Clears the flag for one piece of furniture, by index. |
| `DqvStageFlags::initFurnFlag` | `0x02031dc4` | Clears all the furniture flags. |
| `DqvStageFlags::setDoorOpenFlag` | `0x02031dd8` | Marks one door as opened, by index. |
| `DqvStageFlags::removeDoorOpenFlag` | `0x02031e00` | Marks one door as closed again, by index. |
| `DqvStageFlags::getDoorOpenFlag` | `0x02031e28` | Asks whether one door has been opened, by index. |
| `DqvStageFlags::unkfunc_dqv_02031e58` | `0x02031e58` | Clears all the opened door flags. |
| `DqvStageFlags::setFurnBreakFlag` | `0x02031e6c` | Marks one piece of furniture or object as broken, by index. |
| `DqvStageFlags::getFurnBreakFlag` | `0x02031e94` | Asks whether one object has been broken, by index. |
| `DqvStageFlags::unkfunc_dqv_02031ec4` | `0x02031ec4` | Clears all the broken object flags. |
| `DqvStageFlags::unkfunc_dqv_02031ed8` | `0x02031ed8` | Sets the time of day (a time zone from 1 to 4) and loads the world clock value that matches it. |
| `DqvStageFlags::unkfunc_dqv_02031f2c` | `0x02031f2c` | Returns a value from the world clock helper; callers not identified. |
| `DqvStageFlags::getTimeZone` | `0x02031f34` | Returns the current time of day: 0 to 2 day, 3 evening, 4 night. |
| `DqvStageFlags::setWorldTime` | `0x02031f3c` | Sets the world clock to a given time and updates the time of day to match the current one. |
| `DqvStageFlags::getWorldTime` | `0x02031f54` | Returns the world clock time. |
| `DqvStageFlags::unkfunc_dqv_02031f5c` | `0x02031f5c` | Given a map, finds its church entry for the current chapter, remembers the church place used before, and records which church a defeat and which church a save should send the player back to. At night, a church that is not for saving only moves the save entry on to the next one. |
| `DqvStageFlags::unkfunc_dqv_02032078` | `0x02032078` | Works out where the party restarts after a defeat (seems to). It clears the door and broken flags, picks a church entry (a special case can take over when its story flag is set, and one case needs a party member still alive), then sets the restart map, position and facing and notes whether the floor type allows the carriage. |
| `DqvStageFlags::unkfunc_dqv_020322e4` | `0x020322e4` | Sets the restart place to the church used by the last church save: its map, position and facing. |
| `DqvStageFlags::initPuzzle` | `0x020323c4` | Lays out the 3 by 3 sliding puzzle board in its starting order (pieces 1 to 8 and one empty space). |
| `DqvStageFlags::unkfunc_dqv_02032400` | `0x02032400` | Returns the piece at one spot of the sliding puzzle board. |
| `DqvStageFlags::unkfunc_dqv_02032410` | `0x02032410` | Puts a piece at one spot of the sliding puzzle board. |
| `DqvStageFlags::unkfunc_dqv_02032424` | `0x02032424` | Remembers which map the player is on now and which exit they are leaving through, in the stage flags. |
| `DqvStageFlags::unkfunc_dqv_02032438` | `0x02032438` | Stores a map number in the stage flags. |
| `DqvStageFlags::unkfunc_dqv_02032440` | `0x02032440` | Sets a stage flag, and when it is turned on, locks the player's movement: the field player in one game part, or the town player otherwise. |
| `DqvStageFlags::unkfunc_dqv_02032474` | `0x02032474` | Stores the type of field (stage) in the stage flags. |
| `DqvStageFlags::unkfunc_dqv_0203247c` | `0x0203247c` | Returns the stored field type. |
| `DqvStageFlags::setFallFlag` | `0x02032484` | Sets the fall flag kept in the stage flags. |
| `DqvStageFlags::getFallFlag` | `0x0203248c` | Returns the fall flag kept in the stage flags. |
| `DqvStageFlags::pushCameraAngle` | `0x02032494` | Saves a copy of the camera's three angles so they can be restored later. |
| `DqvStageFlags::popCameraAngle` | `0x020324bc` | Returns the saved camera angles so the caller can restore them. |
| `DqvStageFlags::unkfunc_dqv_020324c4` | `0x020324c4` | Clears several stage flags and resets the party's riding state (no longer on a mount or ship) and a few related values, for example when entering a new area. |
| `DqvStageFlags::unkfunc_dqv_02032504` | `0x02032504` | Clears four stage flag values; in the town part it instead asks the town player's current action to reset itself. |
| `DqvStageFlags::unkfunc_dqv_02032544` | `0x02032544` | Thin wrapper that calls another unnamed function; its purpose is not clear. |
| `DqvStageFlags::~DqvStageFlags` | `0x0203254c` | Destructor of the stage flags object; does nothing. |
| `__sinit_0208bcd4` | `0x0208bcd4` | Start-up routine that builds the global stage flags object before the game begins; seems to also register it for clean-up. |

### `src/main/global/DqvSugorokuState.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020dc07c::DqvUnk020dc07c` | `0x0203828c` | Constructor of the board game (sugoroku) state: empties the square list and the walked route, and zeroes the counters, the chance points and the saved position. |
| `DqvUnk020dc07c::reset` | `0x02038394` | Resets the board game state for a new board: clears the squares, the route and the four marked squares (setting their fixed IDs), and, if the game has not been started, also clears the chance points and the current square. |
| `DqvUnk020dc07c::addSquare` | `0x02038470` | Adds a square to the board: its ID, panel, kind, the map and square it exits to, and its position in the world. |
| `DqvUnk020dc07c::linkNext` | `0x020384b8` | Links one board square to the next square along a given path branch. |
| `DqvUnk020dc07c::linkBack` | `0x020384d4` | Links one board square back to the square before it. |
| `DqvUnk020dc07c::getSteps` | `0x020384f0` | Returns how many steps have been taken this walk. |
| `DqvUnk020dc07c::step` | `0x020384fc` | Records a move onto a square in the route, counts it as a step and uses up one chance point if any are left, then adds the square to the history. |
| `DqvUnk020dc07c::stepBack` | `0x02038538` | Undoes the last move: gives the chance point back, lowers the step count and removes the latest square from the history. |
| `DqvUnk020dc07c::getSavedBoard` | `0x02038558` | Returns which board the player was on when the position was saved. |
| `DqvUnk020dc07c::getSavedPos` | `0x02038564` | Returns the saved position on the board. |
| `DqvUnk020dc07c::getSavedDir` | `0x02038570` | Returns the saved facing direction. |
| `DqvUnk020dc07c::startWalk` | `0x0203857c` | Starts a new walk by setting the step count to zero. |
| `DqvUnk020dc07c::endWalk` | `0x02038588` | Empty; nothing is done when a walk ends. |
| `DqvUnk020dc07c::push` | `0x0203858c` | Adds a square to the front of the list of recently visited squares (the last 60) and makes it the current square. If it is one of the four marked squares, it is remembered as walked. |
| `DqvUnk020dc07c::pop` | `0x02038640` | Removes the latest square from the history, shifting the rest forward, and updates the current square. Unless the game is flagged otherwise, it also forgets the marked square being left. |
| `DqvUnk020dc07c::isStarted` | `0x02038704` | Returns whether the board game has been started. |
| `DqvUnk020dc07c::isMarkWalked` | `0x02038714` | Returns whether the given square ID is one of the four special marked squares. |
| `DqvUnk020dc07c::getMarked` | `0x02038738` | Returns the board square the player has marked for the given ID, or nothing if it is not one of the four or not reached. |
| `__sinit_0208bfac` | `0x0208bfac` | Start-up routine that builds the global board game state object before the game begins. |

### `src/main/global/DqvUnk020c3d30.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020c3d30::reset` | `0x0203092c` | Resets this sound effect player to idle: clears its settings and sets the timer to -1. |
| `DqvUnk020c3d30::unkfunc_dqv_02030944` | `0x02030944` | Starts a jingle or sound cue chosen by number. Looks up which sound to play and how long it lasts, remembers the music that was playing, and starts it at once in one mode. |
| `DqvUnk020c3d30::unkfunc_dqv_02030a84` | `0x02030a84` | Each frame, counts the jingle's timer: starts the sound at the right moment, stops it when its length is up, and then returns to the music that was playing before, except for a few cues. |
| `DqvUnk020c3d30::unkfunc_dqv_02030b04` | `0x02030b04` | Fades out the current background music over the given time, if any is playing, and marks it to restart later. |

### `src/main/global/DqvUnk020ef2f0.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020ef2f0::clear` | `0x0203f0ac` | Clears this record of actions and fields: sets its default values and empties the lists of three and eight entries. |
| `DqvUnk020ef2f0::setActions` | `0x0203f140` | Copies a list of action numbers into the record's list of up to eight actions. |
| `DqvUnk020ef2f0::unkfunc_dqv_0203f170` | `0x0203f170` | Looks for the given action number among the eight stored; if found, remembers it as the current one and returns 1, otherwise 0. |
| `DqvUnk020ef2f0::unkfunc_dqv_0203f1a0` | `0x0203f1a0` | Empties the list of eight stored actions. |
| `DqvUnk020ef2f0::~DqvUnk020ef2f0` | `0x0203f1c0` | Destructor of this record; does nothing. |
| `__sinit_0208c07c` | `0x0208c07c` | Start-up routine that builds this global record before the game begins; seems to also register it for clean-up. |

### `src/main/global/DqvUnk020f3348.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020f3348::unkfunc_dqv_02043a30` | `0x02043a30` | Empties the table of ten records (score and extra value), then fills the item list with its default values. |
| `DqvUnk020f3348::unkfunc_dqv_02043a4c` | `0x02043a4c` | Fills the list of 17 entries with a fixed set of item numbers and sets each one's second value to zero. |
| `DqvUnk020f3348::unkfunc_dqv_02043a88` | `0x02043a88` | Inserts a new value and its partner into the ten record table in sorted order, pushing lower ones down, and remembers whether the table changed. Seems to be a high score style list. |
| `__sinit_0208c1a4` | `0x0208c1a4` | Start-up routine that builds this global object before the game begins. |

### `src/main/global/GameApplication.cpp`

| Function | Address | What it does |
|---|---|---|
| `GameApplication::vf00` | `0x0200861c` | Main start-up of the game: sets up memory, files, fonts, the text system and its tables, picks the game's language from the console's region and owner settings, loads the sound data, and then calls the other set-up steps. |
| `GameApplication::vf04` | `0x02008a88` | Sets up the DS display hardware: which memory banks hold the backgrounds, sprites and 3D textures, the layer settings for both screens, the 3D clear colour and fog, then turns both screens on. |
| `GameApplication::vf08` | `0x02008bd4` | Empty set-up step; does nothing. |
| `GameApplication::vf0c` | `0x02008bd8` | Registers every game part (title, town, field, battle, casino, menu and others) under its number, then sets the callbacks used when the part changes, each frame, and when a part ends. |
| `GameApplication::unkfunc_02008768` | `0x02008d5c` | Late set-up: loads the list of battle backgrounds, picks the 3D display, names the party's bag in the current language, initialises map and character data, stage links and encounters. |
| `GameApplication::vf14` | `0x02008e50` | Empty step; does nothing. |
| `GameApplication::unkfunc_dqv_02008e54` | `0x02008e54` | Called when the game part changes: resets the shared map data and the characters' stored status. |
| `GameApplication::unkfunc_020087b4` | `0x02008e6c` | Called every frame: adds one to the play time. |
| `GameApplication::unkfunc_020087cc` | `0x02008e84` | Called when a game part ends: clears the part change flag. |
| `GameApplication::unkfunc_020087e0` | `0x02008e98` | Called every frame: updates the sound system. |
| `GameApplication::vf10` | `0x02008ea4` | Returns the number 0x12; callers not identified. |
| `GameApplication::~GameApplication` | `0x02008eac` | Destructor of the game application; does nothing of its own. |
| `DssApplication::vf14` | `0x02008f14` | Empty step on the base application class; does nothing. |
| `DssApplication::vf10` | `0x02008f18` | An empty hook of the application base class that just returns 0; the game's own application class replaces it. |
| `DssApplication::vf0c` | `0x02008f20` | An empty hook of the application base class that does nothing by default. |
| `DssApplication::vf08` | `0x02008f24` | An empty hook of the application base class that does nothing by default. |
| `DssApplication::vf04` | `0x02008f28` | An empty hook of the application base class that does nothing by default. |
| `DssApplication::vf00` | `0x02008f2c` | An empty hook of the application base class that does nothing by default. |
| `__sinit_0208b00c` | `0x0208b00c` | Start-up code that runs before the game proper and builds the application's global objects (the application itself, the build date record and the battle map list) in this file. |

### `src/main/global/GlobalDQ4.cpp`

| Function | Address | What it does |
|---|---|---|
| `GlobalDQ4::GlobalDQ4` | `0x020516b4` | Builds the object that runs the game's top-level parts: no current task, no part chosen, no change pending, and the frame counter at zero. |
| `GlobalDQ4::~GlobalDQ4` | `0x020516e0` | Tears down the top-level part runner; it has nothing to clean up so it does nothing. |
| `GlobalDQ4::run` | `0x020516e4` | The game's outer loop. For the chosen part (title, field, battle and so on) it starts that part's task, runs it frame after frame until a switch to another part is requested, ends it, then moves on to the requested part and repeats forever. |
| `GlobalDQ4::setTask` | `0x020517c0` | Registers the task that runs a given game part, with a check that the part number is within the 24 available. |
| `GlobalDQ4::setNextPartId` | `0x02051800` | Requests a switch to another game part, which the main loop carries out at the end of the current frame. |
| `GlobalDQ4::getNextPartId` | `0x02051808` | Returns the game part that is queued to run next, or -1 if no switch is pending. |
| `GlobalDQ4::getPartId` | `0x02051810` | Returns the number of the game part that is running now. |
| `GlobalDQ4::isPartId` | `0x02051818` | Tells whether the given game part is the one running now. |
| `GlobalDQ4::setFrameFunc` | `0x0205182c` | Sets a function that the main loop calls once every frame. |
| `GlobalDQ4::setPartChangeFunc` | `0x0205183c` | Sets a function that the main loop calls after switching from one game part to another. |
| `GlobalDQ4::setTaskEndFunc` | `0x0205184c` | Sets a function that is called whenever a game part's task ends. |
| `GlobalDQ4::startTask` | `0x0205185c` | Starts a game part by calling its start-up step. |
| `GlobalDQ4::endTask` | `0x02051870` | Ends a game part by calling its shut-down step, then calls the task-end function if one is set. |
| `GlobalDQ4::execTask` | `0x0205189c` | Runs one frame of a game part by calling its three per-frame steps in order. |
| `GlobalDQ4TaskHook::vf00` | `0x020518d4` | An empty start-up step of the default hook task; does nothing. |
| `GlobalDQ4TaskHook::vf04` | `0x020518d8` | An empty shut-down step of the default hook task; does nothing. |
| `GlobalDQ4TaskHook::vf08` | `0x020518dc` | An empty per-frame step of the default hook task; does nothing. |
| `GlobalDQ4TaskHook::vf10` | `0x020518e0` | An empty per-frame step of the default hook task; does nothing. |
| `GlobalDQ4TaskHook::vf0c` | `0x020518e4` | An empty per-frame step of the default hook task; does nothing. |
| `__sinit_0208c77c` | `0x0208c77c` | Start-up code that runs before the game proper and builds the global part runner and its default hook in this file. |

### `src/main/global/GlobalGamePart.cpp`

| Function | Address | What it does |
|---|---|---|
| `GlobalGamePart::vf00` | `0x020675f4` | Start-up of a standard game part: sets up the menu system and text, lets the part do its own set-up while graphics transfers are allowed during the vertical blank, then starts the menu system and text, timing the whole thing. |
| `GlobalGamePart::initialize` | `0x02067684` | An empty slot for a game part's own set-up; specific parts replace it. |
| `GlobalGamePart::vf04` | `0x02067688` | Shut-down of a standard game part: clears the debug console, closes the menu system and text, lets the part do its own clean-up, and times the whole thing. |
| `GlobalGamePart::terminate` | `0x02067708` | An empty slot for a game part's own clean-up; specific parts replace it. |
| `GlobalGamePart::vf08` | `0x0206770c` | First per-frame step of a game part: reads the buttons and touch screen, clears the sprite lists, and updates the menus and text. |
| `GlobalGamePart::vf10` | `0x02067734` | Last per-frame step of a game part: waits for the right point in the screen refresh, draws the menus and text, swaps the 3D buffers, updates fog and screen positions, hands the finished picture over, and does the pending graphics memory transfers. It also records line counts for timing. |
| `GlobalGamePart::vf0c` | `0x02067818` | Middle per-frame step of a game part: runs the menus and text, then the part's own logic and drawing, the fade overlay sprites and the part's windows, updates the fade managers and sound, and calls the per-frame callback. It records timings at each stage. |
| `GlobalGamePart::onExecutePart` | `0x02067a48` | An empty slot for a game part's own per-frame logic; specific parts replace it. |
| `GlobalGamePart::onDrawPart` | `0x02067a4c` | An empty slot for a game part's own drawing; specific parts replace it. |
| `GlobalGamePart::onWindowPart` | `0x02067a50` | An empty slot for a game part's own windows drawing; specific parts replace it. |
| `GlobalGamePart::onDebugPart` | `0x02067a54` | An empty slot for a game part's own debug drawing; specific parts replace it. |
| `unkfunc_0203f1a8` | `0x02067a58` | A small helper that passes straight on to another function, called when a game part starts and finishes. |
| `updatePolygonOverflow` | `0x02067a64` | Checks the 3D hardware's flag for too many polygons being drawn and keeps a copy of the result. |
| `updateRenderedLines` | `0x02067aa4` | Keeps a copy of how many lines the 3D hardware rendered last frame, for timing. |
| `GlobalGamePart::unkfunc_0203f210` | `0x02067ac0` | Returns whether the part's own logic is allowed to run this frame, which is true when no extra menu is open. |
| `GlobalGamePart::onSwapBuffersPart` | `0x02067ad8` | Tells the 3D hardware to swap its buffers so the finished frame is shown, with interrupts switched off meanwhile. |
| `setPartFrameCallback` | `0x02067b00` | Sets a function that the standard game part calls once every frame. |
| `GlobalSpriteFade::isEnd` | `0x02067b10` | Tells whether the screen fade has finished. |
| `GlobalSpriteFade::draw` | `0x02067b28` | An empty drawing step for the screen fade; does nothing. |
| `GlobalSpriteFade::update` | `0x02067b2c` | Advances the screen fade by one frame and sets the fade sprites' transparency from how far along it is; fading out runs the value the other way. |
| `__sinit_0208d1c4` | `0x0208d1c4` | Start-up code that runs before the game proper and builds the global objects in this file (the standard game part, the screen fade and the timing data). |

### `src/main/global/GlobalGamePartManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `GlobalGamePartManager::GlobalGamePartManager` | `0x020518e8` | Builds the manager that holds up to 8 extra parts running alongside the game part, all empty at first. |
| `GlobalGamePartManager::~GlobalGamePartManager` | `0x02051904` | Tears down the manager of extra parts; it has nothing to clean up so it does nothing. |
| `GlobalGamePartManager::unkfunc_020581f4` | `0x02051908` | Each frame, updates every extra part in the manager's 8 slots and frees the slot of any that has finished. |
| `GlobalGamePartManager::unkfunc_02058244` | `0x02051958` | Each frame, draws every extra part in the manager's 8 slots and frees the slot of any that has finished. |
| `GlobalGamePartManager::unkfunc_02058294` | `0x020519a8` | Adds an extra part to the first free slot of the manager, if any. |
| `GlobalGamePartManager::unkfunc_020582b8` | `0x020519cc` | Removes the given extra part from the manager's slots. |
| `__sinit_0208c7bc` | `0x0208c7bc` | Start-up code that runs before the game proper and builds the global manager of extra parts. |

### `src/main/global/StageLink.cpp`

| Function | Address | What it does |
|---|---|---|
| `StageLink::initialize` | `0x0200a53c` | Loads the map link data file, which describes how the maps connect, and hands it to the map link code. |
| `StageLink::getName` | `0x0200a568` | Looks up a name in the map link data for a map and index; on the world map the index is changed first so it finds the world map's entries. |
| `StageLink::getSymbolIndex` | `0x0200a598` | Returns the exit ID currently held in the map link data. |
| `StageLink::setTownExitIndex` | `0x0200a5a4` | Remembers which exit the player left a town by. |
| `StageLink::resetTownExitIndex` | `0x0200a5b0` | Forgets the remembered town exit by setting it to -1. |
| `StageLink::getTownExitIndex` | `0x0200a5c0` | Returns the remembered town exit, or -1 if none. |
| `StageLink::setFieldSymbolIndex` | `0x0200a5cc` | Stores which field symbol (map location entry) the stage link currently points at. |
| `StageLink::getFieldSymbolIndex` | `0x0200a5d8` | Returns the field symbol index the stage link currently points at. |
| `__sinit_0208b208` | `0x0208b208` | Start-up routine generated by the compiler for the stage link file: it runs once before the game starts to build that file's global object; the exact object was not identified. |
