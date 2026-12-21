# main: The main program: src/main/Commands

[Back to the modules](../README.md)

### `src/main/Commands/CommonCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_get_flag` | `0x0202e13c` | Event script command that checks a story flag. It picks one of three flag banks, then tells the script whether the flag is set or cleared, depending on which state the script asked for. |
| `cmd_dqv_0202e1e0` | `0x0202e1e0` | Event script command that sets or clears one story flag in one of three flag banks. |
| `cmd_setup` | `0x0202e250` | Event script command that switches a scripted object (such as a character or prop) on, by its object ID. |
| `cmd_dqv_0202e260` | `0x0202e260` | Event script command that freezes or releases the player during a cutscene. Freezing also resets the party's talk state, and the town and field maps each use their own player manager for the lock. |
| `cmd_dqv_0202e334` | `0x0202e334` | Event script command that does nothing and reports that it is not finished. |
| `cmd_dqv_0202e338` | `0x0202e338` | Event script command that gives items to the party or takes them away. Giving puts them in a chosen member's own item list (12 slots) with the overflow going to the shared bag, or to the first living member with room; taking removes them from the members and then the bag. Item 0xd1 is handled as medal coins, and a give sets up the item name for the message. |
| `cmd_dqv_0202e574` | `0x0202e574` | Event script command that adds gold to the party, or subtracts it (never below zero). |
| `cmd_dqv_0202e5a8` | `0x0202e5a8` | Event script command that adds casino coins to the party, or subtracts them (never below zero). |
| `cmd_set_random` | `0x0202e5dc` | Event script command that sets or clears a flag by a dice roll: set with a one in N chance, cleared otherwise. |
| `cmd_set_random2` | `0x0202e60c` | Event script command that sets or clears a flag by a dice roll, with a chance given as a number out of a total. |
| `cmd_set_ruura_lock` | `0x0202e63c` | Event script command that turns the Return and Evac warp magic on or off, as the story needs, by setting two switches on the stage. |
| `cmd_dqv_0202e658` | `0x0202e658` | Event script command that turns one more warp or travel option on or off for the current stage. |
| `cmd_dqv_0202e66c` | `0x0202e66c` | Event script command that tests the party's gold: either at least the given amount, or less than it, and returns yes or no to the script. |
| `cmd_dqv_0202e698` | `0x0202e698` | Event script command that starts a wait of a set length on the shared timer object. |
| `cmd_dqv_0202e6ac` | `0x0202e6ac` | Event script command that reports whether the wait started earlier has run out. |
| `cmd_dqv_0202e6bc` | `0x0202e6bc` | Event script command that reports whether the player has pressed a button. |
| `cmd_set_day_count` | `0x0202e6cc` | Event script command that starts counting in-game days, given two values from the script. |
| `cmd_is_day_count` | `0x0202e6e4` | Event script command that reports whether the day count started earlier has finished. |
| `cmd_dqv_0202e6f8` | `0x0202e6f8` | Event script command that tells the shared timer object that the day has changed. |
| `cmd_dqv_0202e708` | `0x0202e708` | Event script command run when the party is reset for a story section. For one case (2) it seems to swap party members: it adds two, levels one up to ten above the other, strips and re-gives their gear, and copies a name onto a monster member. Then it clears a few status effect lists and tells the game data about the new section. |
| `cmd_dqv_0202e900` | `0x0202e900` | Event script command that checks that the hero's level lies between two limits given by the script, and returns yes or no. |
| `cmd_dqv_0202e93c` | `0x0202e93c` | Event script command that does nothing and reports done. |
| `cmd_dqv_0202e940` | `0x0202e940` | Event script command that does nothing and reports done. |
| `cmd_dqv_0202e944` | `0x0202e944` | Event script command that sets whether the party's wagon is allowed to be with the party. In a town it also resets how the party is lined up behind the player. |
| `cmd_dqv_0202e97c` | `0x0202e97c` | Event script command that reads a small state value (0 to 3) and tells the script yes if it is 1 to 3 and no otherwise. The script can ask for the opposite answer. |
| `cmd_dqv_0202e9bc` | `0x0202e9bc` | Event script command that brings the wagon along: turns it on, puts the party back to normal mode and records the order of up to nine party members in a saved table. |
| `cmd_map_black` | `0x0202ea10` | Event script command that turns the current map's 3D model black by setting its colour palette to zero brightness. |
| `cmd_dqv_0202ea4c` | `0x0202ea4c` | Event script command that asks a game data object for a state number and answers yes if it matches 1, or 2, depending on the script's choice. What the state means is not identified. |
| `cmd_dqv_0202ea84` | `0x0202ea84` | Event script command that tells the script whether the current time of day (1 to 4) equals the one it asked about. |
| `cmd_dqv_0202eae0` | `0x0202eae0` | Event script command that changes the time of day and reloads the field or town stage so the lighting matches. |
| `cmd_dqv_0202eb1c` | `0x0202eb1c` | Stores a number from the script in a field of the stage data; its meaning is not identified. |
| `__cmd_key_wait_type_b::initialize` | `0x0202eb2c` | Setup step of a script wait that ends on a button press; nothing to set up. |
| `__cmd_key_wait_type_b::execute` | `0x0202eb30` | Per-frame step of a script wait that ends on a button press; does nothing. |
| `__cmd_key_wait_type_b::isEnd` | `0x0202eb34` | Tells the script whether the player has pressed a button, which ends this wait. |
| `cmd_dqv_0202eb44` | `0x0202eb44` | Event script command that turns the placed character in a town to face the given angles. The script gives degrees, which are converted to the game's angle units. |
| `cmd_dqv_0202ebc0` | `0x0202ebc0` | Event script command that sets how a sleeping character is drawn: offsets for body, head and height. If the script leaves a value at zero, a built-in default is used (one set for each of two kinds). |
| `cmd_dqv_0202ed28` | `0x0202ed28` | Event script command that starts a mini game or opens a menu from a cutscene. Kinds 0 and 1 lock the player and start a mini game, 2, 3 and 4 face the player toward a character and open a menu, and 5 saves the player's spot and restarts the town map. |
| `cmd_dqv_0202ee5c` | `0x0202ee5c` | Event script command that does nothing and reports done. |
| `cmd_dqv_0202ee60` | `0x0202ee60` | Event script command that returns to the title screen, remembering a number and a 3D position given by the script, and plays a sound. |
| `cmd_dqv_0202eeac` | `0x0202eeac` | Event script command that starts the game's ending screen, the end title. |
| `cmd_dqv_0202eebc` | `0x0202eebc` | Event script command that asks whether the ending sequence part has finished, using one of two ending parts depending on a state. |
| `cmd_dqv_0202eedc` | `0x0202eedc` | Event script command that asks whether the ending's falling petals part has finished. |
| `cmd_dqv_0202eee8` | `0x0202eee8` | Event script command that allows the time of day to change on this stage and sets it to the value the script gives. |
| `cmd_dqv_0202ef08` | `0x0202ef08` | Event script command that tells the script whether the player's town position is inside a box given by two corners. |
| `cmd_dqv_0202ef6c` | `0x0202ef6c` | Event script command that stores one number, or zero, in the first slot of a small table used by a scripted action sequence; the table's purpose is not identified. |
| `cmd_dqv_0202ef84` | `0x0202ef84` | Event script command that fills three entries of a small table with a number each and a sound ID chosen by a kind number (0 to 4). Seems to prepare a short sequence with a sound for each step. |
| `cmd_dqv_0202eff8` | `0x0202eff8` | Event script command that waits for a scripted action sequence to finish. While running it keeps the script waiting; when done it unlocks the player and clears the sequence. |
| `cmd_dqv_0202f04c` | `0x0202f04c` | Event script command that hands a list of eight action numbers to a scripted action sequence and waits for it. When the sequence has finished, it unlocks the player and clears it. |
| `cmd_dqv_0202f0a8` | `0x0202f0a8` | Event script command that tells the script yes if the scripted action sequence has reached the step it names. |
| `cmd_dqv_0202f0c0` | `0x0202f0c0` | Event script command that waits for a scripted action sequence to finish, as the one above, but only for the town map. It unlocks the player when done. |
| `__cmd_dqv_0202f0f8::initialize` | `0x0202f0f8` | Setup step of a script command that remembers the placed character as the one involved and asks the field stage to carry on with its next command (number 0x19). |
| `__cmd_dqv_0202f0f8::execute` | `0x0202f124` | Per-frame step of this script command; does nothing. |
| `__cmd_dqv_0202f0f8::isEnd` | `0x0202f128` | Tells the script whether the field stage has finished the step started by the setup, which ends the wait. |
| `cmd_dqv_0202f138` | `0x0202f138` | Event script command that sets a game state number to 7; what that state means is not identified. |
| `cmd_dqv_0202f148` | `0x0202f148` | Event script command that puts the party back behind the player after a scene, unlocks the player, and resets some saved state. On one particular map (0x223) it also starts the player falling. |
| `TownPlayerManager::unkVirtual_14` | `0x0202f1f0` | Resets how many party members are drawn behind the player in a town. |
| `cmd_dqv_0202f1fc` | `0x0202f1fc` | Event script command that adds items to the shared bag or removes them from it (never touching members' own lists). Item 0xd1 is handled as medal coins instead. |
| `__cmd_dqv_0202f2b4::initialize` | `0x0202f2b4` | Setup step of a script wait that lasts a set number of frames: resets the counter and stores the length from the script. |
| `__cmd_dqv_0202f2b4::execute` | `0x0202f2c0` | Per-frame step of the timed script wait: counts one more frame. |
| `__cmd_dqv_0202f2b4::isEnd` | `0x0202f2c8` | Tells the script whether the timed wait has counted up to its set length. |
| `cmd_dqv_0202f2d8` | `0x0202f2d8` | Event script command: when its first value is 0, tells the town player manager to run the raft movement driven by script (seems to be the raft). Always reports done. |
| `cmd_dqv_0202f2ec` | `0x0202f2ec` | Event script command that checks whether every party member's item bag is full (12 items). Passes when the script asked for 'not all full' and some bag has room, or asked for 'all full' and every bag is full. |
| `cmd_dqv_0202f344` | `0x0202f344` | Event script command that sets a name for a message: it loads two stored names and puts the first one in the message slot unless the second party member already carries that name, in which case it uses the other. Then sets a message macro for a text line. |
| `cmd_dqv_0202f3ac` | `0x0202f3ac` | Event script command that updates the party link data (seems to be a link to another character), then lowers the second party member's MP by 8, keeping it between 0 and 999. |
| `cmd_dqv_0202f3fc` | `0x0202f3fc` | Event script command that reorders the party into the order of four character IDs given by the script, then resets the party in the town and refreshes the stage. |
| `cmd_dqv_0202f4ac` | `0x0202f4ac` | Event script command that passes one value to a stage setting (it toggles a stage flag). |
| `cmd_dqv_0202f4c0` | `0x0202f4c0` | Event script command that switches the party to battle mode and picks up to three monster companions (not one special character) from the party. It stores their member numbers for later script commands, leaving -1 for unused slots. |
| `cmd_dqv_0202f528` | `0x0202f528` | Event script command that checks whether the chosen companion slot (0 to 2) holds a monster picked by the earlier selection. Passes if it does. |
| `cmd_dqv_0202f544` | `0x0202f544` | Event script command that changes the pose of a town character to match the icon of the chosen companion monster, if that slot is filled. |
| `cmd_dqv_0202f58c` | `0x0202f58c` | Event script command that sets a message macro to the member number stored in the chosen companion slot, so a message can show that monster's name. |
| `cmd_dqv_0202f5ac` | `0x0202f5ac` | Event script command that sets a message macro to a stored time value divided by 60, seems to turn frames into seconds for a message. |
| `__cmd_dqv_0202f5cc::initialize` | `0x0202f5cc` | Starts a speech line from a recruited monster: loads the monster talk data, finds the record for the third companion slot's monster, picks the talking sound that fits it, and opens the town window with its message. |
| `__cmd_dqv_0202f5cc::isEnd` | `0x0202f678` | Reports this monster speech command as finished once the message has been shown and the town window is closed. |
| `cmd_dqv_0202f69c` | `0x0202f69c` | Event script command that passes one value to a stage setting (it toggles a stage flag). |
| `cmd_dqv_0202f6b0` | `0x0202f6b0` | Event script command that chooses which of three shop types applies, either directly from the script's value or, for value 0, from the current map mode, and looks up that shop's record for the current map to store on the stage. |
| `cmd_dqv_0202f710` | `0x0202f710` | Event script command that resets four stored map values to -1 (a thin wrapper around a helper). |
| `cmd_dqv_0202f71c` | `0x0202f71c` | Event script command that stores different settings by its first value: two numbers in one case, a setting plus a number in another, and a single number in the third. Seems to be camera or movement tuning for town scenes. |
| `cmd_dqv_0202f760` | `0x0202f760` | Event script command that sets a stage flag on (value 1). |
| `__cmd_dqv_0202f774::initialize` | `0x0202f774` | Starts an item rising animation in town: finds a party member (by position in the carriage line or by sort order), looks up the item they have equipped in the slot the script names, and shows it floating up from the player's spot or from a position the script gives. |
| `__cmd_dqv_0202f774::isEnd` | `0x0202f8bc` | Reports the item rising animation as finished once it is no longer in use. |
| `cmd_dqv_0202f8d8` | `0x0202f8d8` | Event script command that makes the global screen fade skip its next step. |
| `cmd_dqv_0202f8e4` | `0x0202f8e4` | Event script command that starts the world map field system (a thin wrapper around a helper). |
| `__cmd_dqv_0202f774::execute` | `0x0202f8f0` | Empty per-frame step of the item rising script command; it does nothing. |
| `__cmd_dqv_0202f5cc::execute` | `0x0202f8f4` | Empty per-frame step of the monster speech script command; it does nothing. |
| `__cmd_dqv_0202f2b4::terminate` | `0x0202f8f8` | Empty cleanup step of a script command; it does nothing. |
| `__cmd_key_wait_type_b::~__cmd_key_wait_type_b` | `0x0202f8fc` | Empty destructor of the key wait script command; it does nothing. |
| `__cmd_dqv_0202f0f8::~__cmd_dqv_0202f0f8` | `0x0202f900` | Empty destructor of a script command object; it does nothing. |
| `__cmd_dqv_0202f2b4::~__cmd_dqv_0202f2b4` | `0x0202f904` | Empty destructor of a script command object; it does nothing. |
| `__cmd_dqv_0202f5cc::~__cmd_dqv_0202f5cc` | `0x0202f908` | Empty destructor of the monster speech script command; it does nothing. |
| `__cmd_dqv_0202f774::~__cmd_dqv_0202f774` | `0x0202f90c` | Empty destructor of the item rising script command; it does nothing. |
| `__sinit_0208bb3c` | `0x0208bb3c` | Start-up code for this file: builds the file's global script command objects before the game runs (seems to be the usual compiler generated setup of globals). |

### `src/main/Commands/DqvBattleCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_dqv_02034aac` | `0x02034aac` | Event script command that forces a battle with the encounter group named by the script (a normal or an event encounter, depending on the first value) and stores two pairs of numbers for the battle. |
| `cmd_dqv_02034af0` | `0x02034af0` | Event script command that forces a battle with a chosen encounter group (normal or event kind), then pauses script running so the battle can take over. |
| `cmd_dqv_02034b28` | `0x02034b28` | Event script command that forces a battle with a chosen encounter group (normal or event kind), stores one pair of numbers for it, then pauses script running. |
| `cmd_dqv_02034b70` | `0x02034b70` | Event script command that marks the battle result so the player's side cannot be wiped out in this battle. |
| `cmd_set_encount_disable` | `0x02034b84` | Event script command that turns random encounters on or off (0 means off). |
| `cmd_set_encount_stage_disable` | `0x02034b9c` | Event script command that turns random encounters on or off for the current stage (0 means off). |
| `cmd_dqv_02034bb8` | `0x02034bb8` | Event script command that compares a number against the current battle turn count. Depending on the second value, passes when the turn count is above it, or at or below it. |
| `cmd_dqv_02034be0` | `0x02034be0` | Event script command that asks the battle what moment it is in: the round is ending, the command after the round has run, the previous encounter happened, or the previous first attack happened. Passes if the chosen one is true. |
| `cmd_dqv_02034c40` | `0x02034c40` | Event script command that switches the battle system on or off with the script's value. |
| `cmd_dqv_02034c54` | `0x02034c54` | Event script command that adds a character (by the script's number) to the party. |
| `cmd_dqv_02034c6c` | `0x02034c6c` | Event script command that reorders the party from four slot numbers in the script, treating the number 4 as an empty slot. |
| `cmd_dqv_02034cbc` | `0x02034cbc` | Event script command that ends the battle at once with a scripted result: value 0 counts as a player victory, value 1 as a defeat with the first attack on the player's side. |
| `cmd_check_member_type` | `0x02034cf8` | Event script command that asks the battle whether a party member of the given kind can use an item, and returns the answer. |
| `cmd_dqv_02034d08` | `0x02034d08` | Event script command that finds the party member with the given number, sets their battle slot from the script, rebuilds their monster battle setup, and clears their multi flag. |
| `cmd_dqv_02034d7c` | `0x02034d7c` | Event script command that finds the enemy monster with the given character number and passes a script value to one of its status routines (purpose not identified). |
| `cmd_dqv_02034dc4` | `0x02034dc4` | Event script command that finds the enemy with the given character number and plays an animation on it in battle, looping as the script says. |
| `cmd_dqv_02034e18` | `0x02034e18` | Event script command that finds the enemy with the given character number but does nothing with it; seems to be an unfinished or stripped lookup. |
| `cmd_dqv_02034e58` | `0x02034e58` | Event script command that turns a special battle event mode on or off for the battle actors (on picks one named event, off picks none). |
| `DqvBattleMessageCommand::initialize` | `0x02034e7c` | Starts showing a battle message from the script in the battle window, with auto advance turned off. |
| `DqvBattleMessageCommand::execute` | `0x02034ea0` | Empty per-frame step of the battle message command; it does nothing. |
| `DqvBattleMessageCommand::isEnd` | `0x02034ea4` | Reports the battle message command as finished once the message has been sent and shown. |
| `DqvBattleMessage8Command::initialize` | `0x02034eb8` | Starts showing a battle message made of eight script values in the battle window, with auto advance turned off. |
| `DqvBattleMessage8Command::execute` | `0x02034ef0` | Empty per-frame step of the eight part battle message command; it does nothing. |
| `DqvBattleMessage8Command::isEnd` | `0x02034ef4` | Reports the eight part battle message command as finished once the message has been sent and shown. |
| `DqvBattleEffectCommand::initialize` | `0x02034f08` | Starts a battle visual effect named by the script and aims it at the target the script gives, if the effect could be started. |
| `DqvBattleEffectCommand::execute` | `0x02034f40` | Empty per-frame step of the battle effect command; it does nothing. |
| `DqvBattleEffectCommand::isEnd` | `0x02034f44` | Reports the battle effect command as finished when no effect was started or when the effect has ended. |
| `DqvBattleEffectCommand::terminate` | `0x02034f64` | Empty cleanup step of the battle effect command; it does nothing. |
| `DqvBattleMessage8Command::terminate` | `0x02034f68` | Empty cleanup step of the eight part battle message command; it does nothing. |
| `DqvBattleMessageCommand::terminate` | `0x02034f6c` | Does nothing. The end step of the script command that shows one message in the battle's message window. |
| `DqvBattleMessageCommand::~DqvBattleMessageCommand` | `0x02034f70` | Empty destructor of the script command that shows one message in the battle window. |
| `DqvBattleMessage8Command::~DqvBattleMessage8Command` | `0x02034f74` | Empty destructor of the script command that shows a message made of up to eight parts in the battle window. |
| `DqvBattleEffectCommand::~DqvBattleEffectCommand` | `0x02034f78` | Empty destructor of the script command that plays a battle effect on a monster. |
| `__sinit_0208bdbc` | `0x0208bdbc` | Start-up code that builds the global script command objects defined in this file (the battle message and effect commands) before the game runs; seems to be compiler generated. |

### `src/main/Commands/DqvBattleEndFlag.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvBattleEndFlag::DqvBattleEndFlag` | `0x02034f7c` | Creates the battle end flag holder with nothing waiting to be set. |
| `DqvBattleEndFlag::set` | `0x02034f84` | Records a story flag that a scripted battle should set when it ends: which flag list, which flag, and whether it applies on a victory (0) or a defeat (1). |
| `DqvBattleEndFlag::execute` | `0x02034fb8` | Run when a scripted battle ends. For each recorded flag it sets the flag if the outcome matches (victory or defeat) and clears it otherwise, then forgets all entries. |
| `__sinit_0208be24` | `0x0208be24` | Start-up code that builds the global battle end flag holder before the game runs; seems to be compiler generated. |

### `src/main/Commands/DqvMemberCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_dqv_0202d1ac` | `0x0202d1ac` | Script check: does anyone in the party, or the party's shared item sack when it is in use, hold the given item? Returns 1 if so. |
| `cmd_dqv_0202d208` | `0x0202d208` | Script check on the first living member of the walking party: is it one of up to five listed characters, and does it match the wanted kind (human or monster) and role? Returns 1 if all given conditions hold. |
| `cmd_dqv_0202d2d0` | `0x0202d2d0` | The opposite of the check at 0x0202d208: returns 1 when that check fails, so scripts can test for "not this character". |
| `cmd_dqv_0202d2e4` | `0x0202d2e4` | Script command that moves dead members to the back of the walking party so the living lead, then refreshes the party on the map. Does nothing when the party has fewer than four walkers. |
| `cmd_dqv_0202d3b8` | `0x0202d3b8` | Script command that makes a map character (found by the script's id) take the pose of a chosen party member, shifting the index by two for some later members in a special party layout. |
| `unkfunc_dqv_0202d404` | `0x0202d404` | Script helper: checks that a party member's type (0 or 1) matches the wanted kind (1 or 2). Returns 1 on a match. |
| `unkfunc_dqv_0202d458` | `0x0202d458` | Script helper: checks a party member against a wanted kind of member, using the member's type and whether it is a growing (leveling) member. Returns 1 when it fits. |
| `cmd_dqv_0202d4c4` | `0x0202d4c4` | Script check: does a chosen group of the party (walkers, wagon riders or everyone), or one named member, still have room in the item bag (fewer than 12 items)? Returns 1 if so. |
| `cmd_is_party_ride_carriage` | `0x0202d558` | Script check: is the given character currently riding inside the party's wagon? Returns 1 or 0. |
| `cmd_dqv_0202d56c` | `0x0202d56c` | Script check: is a given character in the party? Small numbers are normal characters, large ones are monsters found by their character graphic. Returns 1 if present. |
| `cmd_dqv_0202d5e4` | `0x0202d5e4` | Script check on one party member's health and magic points: full, empty or partly used. Returns 1 when the chosen condition holds. |
| `cmd_dqv_0202d69c` | `0x0202d69c` | Extended script check on one party member's HP and MP: full, empty, partly used, at least or below a percentage, or at least or below a fixed number. Returns 1 when the condition holds. |
| `cmd_dqv_0202d7e8` | `0x0202d7e8` | Script command that sets one party member's HP and MP to chosen values (keep, full, zero, 1, or a percentage of the maximum), then refreshes the party display. |
| `cmd_dqv_0202d8c4` | `0x0202d8c4` | Script check: does the party, a chosen part of it, or its item sack hold any (or all, depending on a setting) of up to four listed items? Returns 1 if so. |
| `cmd_dqv_0202da04` | `0x0202da04` | The opposite of the check at 0x0202d8c4: returns 1 when that item check fails. |
| `cmd_dqv_0202da18` | `0x0202da18` | Script check: does one chosen party member (by character id or by position) hold any (or all) of up to four listed items? Returns 1 if so. |
| `cmd_dqv_0202dadc` | `0x0202dadc` | The opposite of the check at 0x0202da18: returns 1 when that item check fails. |
| `unkfunc_dqv_0202daf0` | `0x0202daf0` | Helper for the item checks: goes through a growing member's items and marks which of the four wanted items were found. |
| `cmd_dqv_0202db80` | `0x0202db80` | Script check that counts party members who are walking, in the wagon or in total (filtered by human or monster and by alive or dead) and compares the count with a number (equal, at most or at least). Returns 1 if the comparison holds. |
| `cmd_dqv_0202dd9c` | `0x0202dd9c` | The opposite of the count check at 0x0202db80: returns 1 when that check fails. |
| `unkfunc_dqv_0202ddb0` | `0x0202ddb0` | Helper for the party count check: tells whether one member passes the filters for human or monster and for alive or dead. |
| `cmd_dqv_0202de08` | `0x0202de08` | Script command that raises or lowers one stat of a party member (strength, agility, defense, wisdom, luck, maximum HP or maximum MP) by a small amount. |
| `cmd_dqv_0202dea4` | `0x0202dea4` | Script command that applies a harm to chosen party members (one by id, one by position, the walkers, the wagon riders or all): drop HP to 0 or 1, a status ailment, or a status clear. Then refreshes the party display. |
| `unkfunc_dqv_0202dfe8` | `0x0202dfe8` | Helper for the command above: applies one harm to one party member, either setting HP to 0 or 1, adding one of several status ailments to a living member, or clearing status changes. |
| `cmd_dqv_0202e09c` | `0x0202e09c` | Script check: returns 1 when the number of members kept in storage, not counting four special ones, is exactly 76; seems to be a recruiting-everyone completion test. |
| `cmd_dqv_0202e0e4` | `0x0202e0e4` | Script check: is a given character or monster currently stored away? Small numbers are checked directly, larger ones check their three monster store slots. Returns 1 if so. |
| `cmd_dqv_0202e114` | `0x0202e114` | Script command that stores a value in a small game state field; purpose of the field not identified. |
| `cmd_dqv_0202e128` | `0x0202e128` | Script command that triggers an effect on a sprite object and sets a flag in a game state table; purpose not identified. |

### `src/main/Commands/DqvMessageCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `__cmd_message1::initialize` | `0x0202c198` | Starts a one-part message script command: picks which character is talking (for voice and talk sound), then opens the message in the field or town message window, and remembers it as the previous message. |
| `__cmd_message1::isEnd` | `0x0202c24c` | The one-message command finishes at once, so it always reports done. |
| `__cmd_message2::initialize` | `0x0202c250` | Starts a message script command made of up to eight message parts: picks the talker for sound, counts the parts, shows each in the field or town message window, and remembers the last as the previous message. |
| `__cmd_message2::isEnd` | `0x0202c350` | The eight-part message command finishes at once, so it always reports done. |
| `__cmd_dqv_0202c354::initialize` | `0x0202c354` | Start of a message command that waits for the player; it simply starts the plain one-message command. |
| `__cmd_dqv_0202c354::isEnd` | `0x0202c364` | Reports done once the message window for this command has closed, checking the field window or the town window depending on the current part of the game. |
| `__cmd_dqv_0202c3a4::initialize` | `0x0202c3a4` | Start of an eight-part message command that waits for the player; it simply starts the plain eight-part message command. |
| `__cmd_dqv_0202c3a4::isEnd` | `0x0202c3b4` | Reports done once the message window for this command has closed, checking the field window or the town window depending on the current part of the game. |
| `cmd_dqv_0202c3f4` | `0x0202c3f4` | Script command that fills a message text slot (for inserting a value into the text) from a stored game state value. |
| `cmd_dqv_0202c410` | `0x0202c410` | Script command that fills a message text slot with a party member's name: the remembered member if one is set, otherwise the first living member with room in their item bag, or the first growing member as a fallback. |
| `cmd_dqv_0202c4dc` | `0x0202c4dc` | Script command that fills a message text slot with the name of the party member whose id the script gives. |
| `cmd_dqv_0202c4f0` | `0x0202c4f0` | Script command that fills a message text slot with the name of the nth living member of the walking party. |
| `cmd_dqv_0202c56c` | `0x0202c56c` | Script command that fills a message text slot with a character's name; large ids are first converted through the member store. |
| `cmd_dqv_0202c58c` | `0x0202c58c` | Script command that fills a message text slot with the name of the nth walking party member after ordering the living first; uses the first one when that position is empty. |
| `cmd_dqv_0202c67c` | `0x0202c67c` | Script command that fills a message text slot with a character or monster name, converting the id through the member store unless the game is in one particular story part. |
| `cmd_dqv_0202c6b4` | `0x0202c6b4` | Script command that fills a message text slot with a value the script supplies. |
| `cmd_dqv_0202c6c8` | `0x0202c6c8` | Script command that fills a message text slot with a number: the script's value, or a remembered one (cleared afterwards) when the script gives 0. |
| `cmd_dqv_0202c6fc` | `0x0202c6fc` | Script command that fills a message text slot with a value from the board game (sugoroku) square table, for the last square of the board matching the current map. Loads and unloads that table around the lookup. |
| `cmd_dqv_0202c7b4` | `0x0202c7b4` | Script command that opens the window showing the party's money, with a value from the script. |
| `__cmd_menu_yes_no::initialize` | `0x0202c7c8` | Starts the yes or no question script command: opens the question in the town message menu and remembers which flag list and flag the answer should set. |
| `__cmd_menu_yes_no::isEnd` | `0x0202c7e8` | Waits until the message window is closed and the player has answered yes or no, then stores the answer in the flag and reports done. Reports not done while still waiting. |
| `__cmd_menu_yes_no::setFlag` | `0x0202c854` | Stores the player's yes or no answer in a story flag: sets the flag for yes, clears it for no, in one of three flag lists. |
| `__cmd_dqv_0202c8bc::initialize` | `0x0202c8bc` | Starts the script command that opens the materiel menu (a party-related menu type 0x11), in the town or on the field. When the mode is 1 it also rebuilds the party: runs a helper on members outside a fixed list of nine, then adds those nine and marks them as no longer in storage; seems to be a party reset for a story event. |
| `__cmd_dqv_0202c8bc::unkfunc_dqv_0202c9d0` | `0x0202c9d0` | Script helper that, for one party member, counts the equipped items in the bag and moves every other item out of the member's bag into the party's shared item sack. |
| `__cmd_dqv_0202c8bc::unkfunc_dqv_0202ca2c` | `0x0202ca2c` | Script helper that removes the first party member and sends them to storage: monsters go to the monster storage kept by Jisan, people to Luida's tavern roster (the hero is not stored). |
| `__cmd_dqv_0202c8bc::isEnd` | `0x0202ca78` | Tells the script when this command is finished: in one chapter it waits for a state value of 8, otherwise it waits for a window to end, and for type 0 it sets the next map to a fixed one before finishing. |
| `cmd_dqv_0202cac8` | `0x0202cac8` | Script command that shows one message picked at random from up to seven choices. It sets the speaking character's voice and talk sound, opens the town message window and remembers the message number. |
| `__cmd_message_with_sound::initialize` | `0x0202cb68` | Starts a script command that shows one to several message lines while the music changes to a chosen track. It saves the current music, sets the timing, opens the talk window and queues the lines with a key wait at the end. |
| `__cmd_message_with_sound::execute` | `0x0202cc54` | Each frame, runs the timing of the message-with-music command: once the text is waiting it stops the old music, starts the new track after a delay, restores the old music afterwards, and reopens the last line if the window was closed early. |
| `__cmd_message_with_sound::isEnd` | `0x0202cd08` | Says when the message-with-music command is done: either after the player presses a key (when it waits for one) or once the music timing has finished, then it closes the message window. |
| `cmd_set_message_sound` | `0x0202cd50` | Script command that sets which talk sound (none, high, middle, low, the player's voice or the most heroic voice) each upcoming message line will use. |
| `__cmd_message1_self_closing::initialize` | `0x0202cdd8` | Starts a script command that shows one message that closes by itself after a number of frames. It opens the talk window, shows the line and locks the player so they cannot move meanwhile. |
| `__cmd_message1_self_closing::execute` | `0x0202ce1c` | Each frame, adds one to the frame counter of the self closing message. |
| `__cmd_message1_self_closing::isEnd` | `0x0202ce24` | Finishes the self closing message once enough frames have passed: closes the window and lets the player move again. |
| `__cmd_dqv_0202ce50::initialize` | `0x0202ce50` | Starts a script command that shows one message while the screen shakes. It sets the speaker's voice, asks for the shake and opens the message in the field or town window system depending on the current part of the game. |
| `__cmd_dqv_0202ce50::isEnd` | `0x0202cef0` | Always reports this message command as finished at once. |
| `__cmd_dqv_0202cef4::initialize` | `0x0202cef4` | Starts a script command that shows one message with a print delay set from the script. It sets the speaker's voice, then opens the message in the field or town window system depending on the current part of the game. |
| `__cmd_dqv_0202cef4::isEnd` | `0x0202cf94` | Says when the delayed message command is done: when the field or town message window has closed. |
| `__cmd_dqv_0202cfd4::initialize` | `0x0202cfd4` | Starts a script command that shows one or more consecutive message lines on the screen window (not tied to a speaker), setting the talk sound for each. |
| `__cmd_dqv_0202cfd4::isEnd` | `0x0202d04c` | Says when the screen message command is done: when the player has confirmed or cancelled the message, then it closes the window. |
| `__cmd_dqv_0202d06c::initialize` | `0x0202d06c` | Starts a script command that shows up to eight messages in a row on the screen window, counting them until the first empty entry, and sets the talk sound for each. |
| `__cmd_dqv_0202d06c::isEnd` | `0x0202d12c` | Says when the multi message screen command is done: when the player has confirmed or cancelled, then it closes the window. |
| `__cmd_dqv_0202d06c::execute` | `0x0202d14c` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_dqv_0202cfd4::execute` | `0x0202d150` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_dqv_0202cef4::execute` | `0x0202d154` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_dqv_0202ce50::execute` | `0x0202d158` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_message1_self_closing::terminate` | `0x0202d15c` | Empty clean up step of the self closing message command; nothing needs undoing. |
| `__cmd_dqv_0202c8bc::execute` | `0x0202d160` | Empty per frame update: this script command does all its work when it starts and when it ends. |
| `__cmd_menu_yes_no::terminate` | `0x0202d164` | Empty clean up step of the yes/no menu command; nothing needs undoing. |
| `__cmd_menu_yes_no::execute` | `0x0202d168` | Empty per frame update of the yes/no menu command; the menu itself handles input. |
| `__cmd_dqv_0202c3a4::execute` | `0x0202d16c` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_dqv_0202c354::execute` | `0x0202d170` | Empty per frame update: this message command does all its work when it starts and when it ends. |
| `__cmd_message2::execute` | `0x0202d174` | Empty per frame update of the plain two line message command. |
| `__cmd_message1::execute` | `0x0202d178` | Empty per frame update of the plain one line message command. |
| `__cmd_message1::~__cmd_message1` | `0x0202d17c` | Empty destructor of the plain one line message command; nothing to free. |
| `__cmd_message2::~__cmd_message2` | `0x0202d180` | Empty destructor of the plain two line message command; nothing to free. |
| `__cmd_dqv_0202c354::~__cmd_dqv_0202c354` | `0x0202d184` | Empty destructor of a message script command; nothing to free. |
| `__cmd_dqv_0202c3a4::~__cmd_dqv_0202c3a4` | `0x0202d188` | Empty destructor of a message script command; nothing to free. |
| `__cmd_menu_yes_no::~__cmd_menu_yes_no` | `0x0202d18c` | Empty destructor of the yes/no menu script command; nothing to free. |
| `__cmd_dqv_0202c8bc::~__cmd_dqv_0202c8bc` | `0x0202d190` | Empty destructor of a message script command; nothing to free. |
| `__cmd_message_with_sound::~__cmd_message_with_sound` | `0x0202d194` | Empty destructor of the message-with-music command; nothing to free. |
| `__cmd_message1_self_closing::~__cmd_message1_self_closing` | `0x0202d198` | Empty destructor of the self closing message command; nothing to free. |
| `__cmd_dqv_0202ce50::~__cmd_dqv_0202ce50` | `0x0202d19c` | Empty destructor of the shaking message command; nothing to free. |
| `__cmd_dqv_0202cef4::~__cmd_dqv_0202cef4` | `0x0202d1a0` | Empty destructor of the delayed message command; nothing to free. |
| `__cmd_dqv_0202cfd4::~__cmd_dqv_0202cfd4` | `0x0202d1a4` | Empty destructor of the screen message command; nothing to free. |
| `__cmd_dqv_0202d06c::~__cmd_dqv_0202d06c` | `0x0202d1a8` | Empty destructor of the multi message screen command; nothing to free. |
| `__sinit_0208b9b0` | `0x0208b9b0` | Start-up code that seems to build the global message command objects (the one and two line messages, the yes/no menu and the other message commands) before the game runs. |

### `src/main/Commands/DqvPartyCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_dqv_0202b8b0` | `0x0202b8b0` | Script condition that checks whether certain characters (by party slot number or by character ID) are in the current party, using one of three modes: any of them, all of them, or a count match. It can also require a given kind of member or a living/dead state, and returns yes or no. |
| `cmd_dqv_0202bc04` | `0x0202bc04` | Script condition that is the opposite of the party check: returns yes when the check finds no match. |
| `cmd_dqv_0202bc18` | `0x0202bc18` | Script condition that compares a stored game value (seems to be a counter in the save data) against a number, true when it is at least or at most that number depending on the mode. |
| `cmd_dqv_0202bc40` | `0x0202bc40` | Script command that changes the party through a party function using a script value, then rebuilds the party as it is drawn in the world. |
| `cmd_dqv_0202bc5c` | `0x0202bc5c` | Script command that removes one member from the party, found by its icon number, then refreshes the party in the world. |
| `cmd_dqv_0202bcac` | `0x0202bcac` | Script condition that is true when the party already has eight members and the monster storage of 80 entries is full, so nobody more can be added. |
| `cmd_dqv_0202bcd8` | `0x0202bcd8` | Script command that removes a member from the party, found by character or by position. They go to storage (monsters to the monster barn, people to the tavern), their non-equipped items go to the shared sack, a name is put into the message, and the party is refreshed. |
| `cmd_dqv_0202bddc` | `0x0202bddc` | Script command that puts a chosen character first in the party order, keeps the others in their old order, and refreshes the party in the world. |
| `cmd_dqv_0202be68` | `0x0202be68` | Script command that reorders the party in one of four ways: drop a chosen member from the front, drop a position, keep only monsters and the hero, or keep only the non-monsters. The result is applied and the party is refreshed. |
| `cmd_dqv_0202bfc4` | `0x0202bfc4` | Script command that builds a new party of the hero plus up to three people or three monsters, then moves any fainted members to the back, applies the order and refreshes the party in the world. |
| `cmd_dqv_0202c194` | `0x0202c194` | Script command that does nothing and reports success. |

### `src/main/Commands/DqvPartyLinkCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_dqv_0202f910` | `0x0202f910` | Script condition that checks whether the first party member in battle order is a monster, returning yes or the opposite depending on the script's choice. |
| `cmd_dqv_0202f948` | `0x0202f948` | Script command that sets how the party travels: on foot, on the ship, or another mode. It tells the world player to change its movement and records the choice in the party info. |
| `cmd_dqv_0202f9d0` | `0x0202f9d0` | Script command that turns the shadow under party members on or off, either for everyone or for one chosen member, in the town. |
| `cmd_dqv_0202fa30` | `0x0202fa30` | Script command that turns the shadow under every party member on or off in the current field scene. |
| `cmd_dqv_0202fa70` | `0x0202fa70` | Script command that removes one character from the party by ID or position, puts their name into the message, and may re-sort the party if fewer than four are out while more are waiting. Then the party is refreshed. |
| `cmd_dqv_0202fafc` | `0x0202fafc` | Script command: brings a character into the party. A stored member (id above 16) is looked up in the member store, a story character is skipped if already in the party; then it is added, optionally placed in a chosen slot of the party order, and the party talk and party display are refreshed. |
| `cmd_dqv_0202fbe8` | `0x0202fbe8` | Script command: revives the party. With the first parameter at 1 every member is brought back (from death too) and their status ailments cleared, and the party display is refreshed; otherwise only members who are still alive are restored. |
| `cmd_dqv_0202fc58` | `0x0202fc58` | Script check: answers whether the given character is at the given position in the party order (normal mode view). Returns 1 if so, 0 if not. |
| `cmd_dqv_0202fc7c` | `0x0202fc7c` | Script check: the same position test as the one before it, but using the display view of the party order. Returns 1 if the character is at that position, 0 if not. |
| `cmd_dqv_0202fca0` | `0x0202fca0` | Script check: tests whether a party member is dead. The second parameter picks the question (0 asks if the member is alive, otherwise if the member is dead), and the result is 1 for yes, 0 for no. |
| `cmd_dqv_0202fcec` | `0x0202fcec` | Script command: turns on the wagon flag in the party (seems to mean the wagon is in use) and refreshes the party display. |
| `cmd_dqv_0202fd04` | `0x0202fd04` | Script command: calls the party's wagon (carriage) through the shared party info. |
| `cmd_dqv_0202fd14` | `0x0202fd14` | Script command: changes one party member's health state. With the second parameter at 0 a living member is healed up; otherwise the member is brought back from the dead with best condition, and, outside one particular game part, the ailments are cleared and the party display refreshed. |
| `cmd_dqv_0202fd88` | `0x0202fd88` | Script command: when the wagon is in use, adds a character to the party, keeping the current order of those out of the wagon, then refreshes the party display and the party talk. |
| `cmd_dqv_0202fe20` | `0x0202fe20` | Script command: teaches a party member a spell or a skill. It checks which of the two the given ID is and adds it to the member's list of actions. |
| `cmd_dqv_0202fe74` | `0x0202fe74` | Script command: gives a party member up to five pieces of equipment in one go, one per equipment type, skipping any parameter left at 0. |
| `unkfunc_dqv_0202feec` | `0x0202feec` | Equips one item on a party member if it fits that equipment slot and the member can use it. A displaced item (or the last carried item when the 12 item bag is full) goes to the party's shared bag, then the new item is added and put on. |
| `cmd_dqv_0202fffc` | `0x0202fffc` | Script command: stores a number in a global record (seems to be the choice used by the naming command that follows). |
| `cmd_dqv_0203000c` | `0x0203000c` | Script command: picks one of ten texts by the number stored earlier and sets it as the name of the two stored characters with ids 16 and 17. |
| `cmd_dqv_02030158` | `0x02030158` | Script command: changes the pose of a party member on the map, using the town party display in towns or the field one in other game parts. |
| `cmd_dqv_02030198` | `0x02030198` | Script command: stores a position for one of three on-screen objects (chosen by the first parameter) and tells a helper to switch it on or off; the exact object is not identified. |
| `cmd_dqv_02030224` | `0x02030224` | Script check used while a character is being talked to: it asks the town or field player manager about the given map character and, when the event count is set and that character is the one searched, ends the party talk and returns 1; otherwise returns 0. |
| `cmd_dqv_020302ac` | `0x020302ac` | Script command: takes all the items carried by a character (a party member or a stored member) and moves them into the party's shared bag. |
| `cmd_dqv_02030330` | `0x02030330` | Script command: marks a character as in use in the member store, by stored member id or by story character id. |
| `cmd_dqv_02030350` | `0x02030350` | Script check: compares a given value with one computed from the name of stored member 1 (seems to be a test of what the character is called). Returns 1 on a match, 0 otherwise. |
| `cmd_dqv_0203036c` | `0x0203036c` | Script command: shows or hides the party on the map. With the first parameter at 1 the party is shown (and made fully visible in towns), otherwise it is hidden, using the town or field player manager as fits. |
| `TownPlayerManager::unkVirtual_18` | `0x020303c8` | Town player manager hook that resets the transparency of the party sprites, making them fully opaque. |
| `TownPlayerManager::unkVirtual_28` | `0x020303d4` | Town player manager hook that stops drawing the party members on the map. |
| `cmd_dqv_020303e0` | `0x020303e0` | Script command: with the first parameter at 0 draws only one party member on the map; otherwise it puts the whole party at the leader's position and shows everyone again, in towns or in the field. |
| `TownPlayerManager::unkVirtual_24` | `0x020304a4` | Town player manager hook that draws only one party member on the map instead of the whole line. |
| `cmd_dqv_020304b0` | `0x020304b0` | Script command: shows the party on the map (and in towns makes it fully opaque), using the town or field player manager as fits. |
| `cmd_dqv_020304e8` | `0x020304e8` | Script command: turns a party member to face a direction and sets a flag on that member's map entry, in towns or in the field. Does nothing if the character is not in the party order. |
| `cmn::DqvPartyActionBase::setMemberDirIdx` | `0x02030588` | Stores the facing direction of one party member in the field party's map data. |
| `cmd_dqv_02030598` | `0x02030598` | Script command: clears the flag that the facing command set on a party member's map entry, in towns or in the field. |
| `cmd_dqv_020305fc` | `0x020305fc` | Script command: sets up a move to another spot in the town (position and facing from the parameters) and stops the running script. In towns it also frees the characters, restarts their animations and the party walk, and can set a flag; in the field it can set a sound flag for leaving. |
| `cmd_dqv_0203069c` | `0x0203069c` | Script command: sets up leaving the town through a given exit and stops the running script. In towns it frees the characters and restarts the animations; in the field it can set a sound flag for leaving. |
| `cmd_dqv_02030720` | `0x02030720` | Script command: records a map link for the next map change (a first parameter picks the destination, a second one picks the kind of link), for the field or town game part as appropriate. |
| `cmd_dqv_02030784` | `0x02030784` | Script command: records a map link for the next map change that uses the current map number and a few parameters (destination, direction type and extra values). |
| `cmd_dqv_020307b0` | `0x020307b0` | Script command: sets up leaving to the field map at a given position. In towns it also frees the characters and restarts their animations and the party walk; in the field it can set a sound flag for leaving. |
| `cmd_is_doorway` | `0x02030840` | Script check: returns 1 if the town exit the player just used matches the given doorway number. |
| `cmd_dqv_02030858` | `0x02030858` | Script command: records a map link for the next map change that carries a position offset (the first parameters form the offset). |
| `cmd_dqv_02030898` | `0x02030898` | Script command: records a map link of type 3 for the next map change from the parameters (destination and two extra values). |
| `cmd_dqv_020308bc` | `0x020308bc` | Script command: removes a symbol (a marker) from the field map. |
| `cmd_field_symbol_disp` | `0x020308d0` | Script command: shows or hides a field map symbol (marker) according to the second parameter. |
| `cmd_dqv_020308e8` | `0x020308e8` | Script command: sets up the ending scene's data (an ID, a 3D position and one more value) and starts the falling petals effect of the ending. |

### `src/main/Commands/DqvSoundCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_set_se` | `0x02035a38` | Script command: plays a sound effect. |
| `cmd_cut_se` | `0x02035a48` | Script command: stops a sound effect. |
| `cmd_set_bgm` | `0x02035a58` | Script command: starts the background music for the map, using the town or the field music call as fits, or stops it when the music number is 0. |
| `cmd_set_sub_bgm` | `0x02035a98` | Script command: plays a second, sub music track. |
| `cmd_cut_sub_bgm` | `0x02035aa8` | Script command: stops the sub music track with a short fade. |
| `DqvMusicFadeCommand::initialize` | `0x02035ab4` | Starts a music fade script command. For a fade in it starts the new song silent and ramps up the volume; for a fade out it ramps the volume down. The length in frames comes from the parameters. |
| `DqvMusicFadeCommand::execute` | `0x02035b0c` | Empty per-frame step of the music fade command (the work is done in its end check). |
| `DqvMusicFadeCommand::isEnd` | `0x02035b10` | Each frame, moves the music volume one step. When the time is up it returns that the command is finished, first stopping the music if it was fading out. |
| `DqvMusicFadeCommand::terminate` | `0x02035b48` | Empty clean-up step of the music fade command. |
| `DqvMusicFadeCommand::~DqvMusicFadeCommand` | `0x02035b4c` | Empty destructor of the music fade command. |
| `__sinit_0208be34` | `0x0208be34` | Start-up code generated by the compiler that builds the global music fade command object. |

### `src/main/Commands/DqvSoundStepCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSoundStepCommand::check` | `0x0208ac50` | Trigger check for the sound step command: when the sound stepper is on, it advances it one step (a timed music cue) and returns 1; otherwise returns 0. |
| `DqvSoundStepCommand::isEnd` | `0x0208ac6c` | Always reports that the sound step command is finished. |
| `DqvSoundStepCommand::start` | `0x0208ac70` | Starts the sound step command by switching on the game parts that run the sound-related work. |

### `src/main/Commands/ScriptCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `checkCommandType` | `0x02024104` | Checks whether a script command should run now. A command with its first flag set runs only once, by setting a second flag the first time; returns 0 on later passes and 1 otherwise. |
| `CommandFunction` | `0x02024120` | The script dispatcher: a very large switch that takes a command number from the script and calls the matching command function with its parameters, after checking it should run now. Returns the command's result, or 1 for commands that do nothing. |
| `__cmd_fade_in::initialize` | `0x02026544` | Starts a screen fade in script command: begins the fade-in over the given number of frames and resets the counter. |
| `__cmd_fade_in::execute` | `0x02026560` | Each frame, counts one more frame for the fade in command. |
| `__cmd_fade_in::isEnd` | `0x0202656c` | Reports whether the fade in command has run for its full number of frames. |
| `__cmd_fade_out::initialize` | `0x02026580` | Starts a screen fade out script command: fades to black or to white over the given frames, depending on the type, and resets the counter. |
| `__cmd_fade_out::execute` | `0x020265b0` | Each frame of a cutscene fade to black, adds one to the frame counter that tells when the fade is done. |
| `__cmd_fade_out::isEnd` | `0x020265bc` | Says whether the cutscene fade to black has run for its set number of frames. |
| `__cmd_fade_in2::initialize` | `0x020265d0` | Starts a cutscene screen fade (the fade-in2 script command): picks the fade direction from the current fade state, sets its length in frames and hands the fade to the game part manager. |
| `__cmd_fade_in2::execute` | `0x02026618` | Each frame of this cutscene fade, adds one to the frame counter. |
| `__cmd_fade_in2::isEnd` | `0x02026624` | Says whether this cutscene fade has run for its set number of frames. |
| `__cmd_fade_out2::initialize` | `0x02026638` | Starts a cutscene screen fade (the fade-out2 script command): either a fade to black, or a fade from white, depending on the script's type value, with its length in frames, then hands the fade to the game part manager. |
| `__cmd_fade_out2::execute` | `0x020266b8` | Each frame of this cutscene fade, adds one to the frame counter. |
| `__cmd_fade_out2::isEnd` | `0x020266c4` | Says whether this cutscene fade has run for its set number of frames. |
| `cmd_is_trigger_forward` | `0x020266d8` | Script command that checks whether the player is standing inside a box-shaped area on the map and facing the right way, so a script can react to the player walking up to a spot. Returns the result of the area check. |
| `cmd_set_music` | `0x02026778` | Script command that starts the music track the script names. Always reports success. |
| `cmd_music_pause` | `0x02026788` | Script command that stops the music when its parameter is 1. Always reports success. |
| `cmd_play_music_now_map` | `0x0202679c` | Script command that restarts the normal music for the place the player is in: the town tune in a town, or the field tune on the world map. Always reports success. |
| `cmd_not_play_normal_sound` | `0x020267d0` | Script command that turns off the automatic town music, so the script can play its own. Always reports success. |
| `__cmd_music_volume::initialize` | `0x020267dc` | Starts a music volume change (the music-volume script command): works out the target volume from a percentage, reads the current volume and sets the step to take each frame. |
| `__cmd_music_volume::isEnd` | `0x02026820` | Each frame, moves the music volume one step toward its target and sets it; returns true and sets the exact target volume once the set number of frames has passed. |
| `__cmd_play_music::initialize` | `0x02026860` | Starts the play-music script command: remembers the track, how long to hold it and whether to return to the normal music afterwards, and stops the current music first. |
| `__cmd_play_music::execute` | `0x02026880` | Steps the play-music command through its stages: waits a few frames after the old music stops, starts the new track, lets it play for the set time, stops it, and then, if asked, brings back the town or field music. |
| `__cmd_play_music::isEnd` | `0x02026904` | Says whether the play-music command has finished. |
| `cmd_dqv_02026908` | `0x02026908` | Script command that takes three numbers, scales them by 16 into a map position and stores it in a shared global slot. What reads it is not identified. |
| `cmd_dqv_0202693c` | `0x0202693c` | Script command that stores its first parameter in a field of a shared global record. The field's purpose is not identified. |
| `cmd_dqv_0202694c` | `0x0202694c` | Script command that returns whether the player has already had the medals explained to them. |
| `__cmd_music_volume::execute` | `0x0202695c` | Does nothing; the music-volume command has no per-frame work of its own here (its work happens in the end check). |
| `__cmd_fade_out2::terminate` | `0x02026960` | Does nothing; the fade-out2 command needs no clean-up when it ends. |
| `__cmd_fade_in2::terminate` | `0x02026964` | Does nothing; the fade-in2 command needs no clean-up when it ends. |
| `__cmd_fade_out::terminate` | `0x02026968` | Does nothing; the fade-out command needs no clean-up when it ends. |
| `__cmd_fade_in::terminate` | `0x0202696c` | Does nothing; the fade-in command needs no clean-up when it ends. |
| `__cmd_fade_in::~__cmd_fade_in` | `0x02026970` | Empty destructor of the fade-in script command. |
| `__cmd_fade_out::~__cmd_fade_out` | `0x02026974` | Empty destructor of the fade-out script command. |
| `__cmd_fade_in2::~__cmd_fade_in2` | `0x02026978` | Empty destructor of the fade-in2 script command. |
| `__cmd_fade_out2::~__cmd_fade_out2` | `0x0202697c` | Empty destructor of the fade-out2 script command. |
| `__cmd_music_volume::~__cmd_music_volume` | `0x02026980` | Empty destructor of the music-volume script command. |
| `__cmd_play_music::~__cmd_play_music` | `0x02026984` | Empty destructor of the play-music script command. |
| `__sinit_0208b5c0` | `0x0208b5c0` | Start-up initializer for this file's global objects; it seems to build the script command objects before the game starts running. |

### `src/main/Commands/ScriptCommand3.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScriptCommand::exec` | `0x02023f78` | Runs one script command through its life: the first time it calls the command's setup, then each frame runs it and checks whether it is done, and when it is calls its clean-up. Returns whether the command has finished. |
| `ScriptCommand::execute` | `0x02023fe4` | Does nothing; the default per-frame step that script commands can replace. |
| `ScriptCommand::terminate` | `0x02023fe8` | Does nothing; the default clean-up that script commands can replace. |
| `StartFunction` | `0x02023fec` | Places a script-controlled character in a town, using the index, facing direction and position from the script. Only does so when the game is in a part where such characters exist, and returns the new character's control number (0 otherwise). |
| `initializeScriptObjectEnable` | `0x02024044` | Clears the list of 48 flags that say which script objects are switched on. |
| `setScriptObjectEnable` | `0x02024058` | Switches one script object on or off in the list of 48. |
| `isScriptObjectEnable` | `0x02024064` | Returns whether one script object is switched on. |
| `getObjectCount` | `0x02024070` | Returns how many script objects have been registered. |
| `initializeScriptObjectCtrl` | `0x0202407c` | Clears the table that links each of the 48 control numbers to a script object, and resets the count of registered objects. |
| `setScriptObjectCtrl` | `0x02024098` | Registers a script object under a control number and adds one to the count of registered objects. |
| `getScriptObjectCtrl` | `0x020240b0` | Looks up which control number a script object was registered under; returns -1 if it is not found. |
| `getScriptObjectIndex` | `0x020240d0` | Returns the script object registered under a control number. |
| `setPlacementCtrlId` | `0x020240dc` | Remembers the control number of the object currently being placed. |
| `getPlacementCtrlId` | `0x020240e8` | Returns the control number remembered for the object currently being placed. |
| `getPlacementCtrlId` | `0x020240f4` | Returns the control number remembered for the object currently being placed (a second copy of the same getter). |
| `getPlacementIndex` | `0x020240fc` | Returns the script object index for a control number; just passes the question to the lookup table. |
