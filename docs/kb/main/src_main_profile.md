# main: The main program: src/main/profile

[Back to the modules](../README.md)

### `src/main/profile/Profile.cpp`

| Function | Address | What it does |
|---|---|---|
| `profile::Profile::presetMember` | `0x0203f970` | Points the save data's section pointers (system, party, players, place, state, monsters, envoys) at their spots inside one save record, then fills the record and a spare area with marker bytes so unset data is easy to spot. |
| `profile::Profile::collectGameFlag` | `0x0203f9c8` | Packs a table of game flags (yes/no switches that record story progress) into bytes, 8 flags per byte, for saving. |
| `profile::Profile::deliverGameFlag` | `0x0203fa00` | Unpacks saved flag bytes back into the game's flag table, setting or clearing each of the 1024 flags. |
| `profile::Profile::calcCheckSum` | `0x0203fa48` | Adds up every byte of the save record to get a checksum, stores it, and returns whether it matched the checksum that was there before, which tells if the save is intact. |
| `profile::Profile::isValidData` | `0x0203fa7c` | Checks that a save record carries the expected identifier and version number, so unrelated or old data is rejected. |
| `profile::Profile::func_0203faa4` | `0x0203faa4` | Copies a text string into a fixed size buffer. |
| `profile::Profile::func_0203fab4` | `0x0203fab4` | Copies a 3D position (three numbers) from one place to another. |
| `profile::Profile::func_0203fac4` | `0x0203fac4` | Copies a 3D position (three numbers) from one place to another; same job as its neighbour. |

### `src/main/profile/ProfileCollect.cpp`

| Function | Address | What it does |
|---|---|---|
| `profile::Profile::collectDATA` | `0x0203fad4` | Builds the whole save record from the live game: save header, options and progress flags, party and bag, hero and members, position and map, battle record and envoy cards. A new game or an auto save may reset the restart map to the starting town, and the checksum is calculated last. |
| `profile::Profile::func_0203fb54` | `0x0203fb54` | Copies the battle record of each of the 202 monsters (times beaten, items obtained, level, whether met) into the save record. |
| `profile::Profile::collectDATA_ENVOY` | `0x0203fb84` | Copies the stored envoy cards (hero cards swapped with other players over wireless; 24 received plus the player's own) into the save record, leaving unused entries blank. |
| `profile::Profile::func_0203fc40` | `0x0203fc40` | Fills the save record's header: identifier, version, a zeroed checksum, the game's unique ID, which save book slot is used, the kind of save (new, church, interval and so on) and one story flag. |
| `profile::Profile::func_0203fcb4` | `0x0203fcb4` | Copies the game's state into the save record: the option settings (bag sort, music and sound volume, battle speed), the global and area flags, the chapter, play time, world time and time zone, plus several counters and small tables of progress data. |
| `unkfunc_dqv_0203fe88` | `0x0203fe88` | Returns a stored yes/no value saying whether a skill has been learned at level 81 (seems to be a per game progress marker). |
| `unkfunc_dqv_0203fe9c` | `0x0203fe9c` | Returns a stored yes/no value saying whether a skill has been learned at level 42 (seems to be a per game progress marker). |
| `profile::Profile::func_0203feb0` | `0x0203feb0` | Copies the party's data into the save record: gold, the bag with up to 99 of each of its 263 item slots, which members stand in each party slot and their flags, the order and icon of the hero and wagon members, some list data and the bag's name. |
| `profile::Profile::collectDATA_PLAYER` | `0x02040064` | Copies every saved party member's data into the save record: name, level, experience, hit points, magic points, the main stats and the 12 item slots (marking which ones are equipped). A member is saved if in a fixed set of slots or marked as used. |
| `profile::Profile::func_020401c8` | `0x020401c8` | Copies the party's place into the save record: its position and facing, how it is travelling, the ship's position and map, the map name to restart from and where the church is, plus a set of camera and map related values. |

### `src/main/profile/ProfileDeliver.cpp`

| Function | Address | What it does |
|---|---|---|
| `profile::Profile::deliverDATA` | `0x020403e4` | Restores the game from a save record. It rejects bad or damaged data, then loads the flags, party, bag, members, envoy cards and monster record, rebuilds the party slots and icons, and finally restores the map and position. |
| `profile::Profile::func_0204055c` | `0x0204055c` | Copies the battle record of each of the 202 monsters from the save record back into the live game. |
| `profile::Profile::deliverDATA_ENVOY` | `0x0204058c` | Copies the envoy cards (24 received plus the player's own) from the save record back into the live game, skipping blank entries. |
| `profile::Profile::deliverRESTART_MAP` | `0x02040630` | After loading a save, decides where the party appears: back at the church or interval save point if that kind of save, in the open field, or in a town at the saved position and facing. |
| `profile::Profile::func_020406b4` | `0x020406b4` | Part of loading a save: copies the slot number and the kind of save (church, interval, new game) from the save record into the game's live data, and sets the game's unique ID. |
| `profile::Profile::func_020406dc` | `0x020406dc` | Part of loading a save: restores the game-wide state from the save record. That covers the options (bag sorting, music and effect volume, battle speed), the global and area progress flags, the chapter, play time, world clock and time zone, the random encounter setting, and several small tables of counters whose purpose is not named yet. |
| `profile::Profile::func_0204088c` | `0x0204088c` | Part of loading a save: restores the party's shared belongings from the save record, namely gold, casino coins, the contents and name of the bag, and clears the party order slots (the party and carriage lists) so they can be rebuilt afterwards. |
| `profile::Profile::deliverDATA_PLAYER` | `0x02040978` | Part of loading a save: goes through up to 97 possible party members in the save record and, for each one in use, restores the name (if one was saved), level, experience, HP, MP and the other stats, the 12 item slots with their equipped marks, and the learned actions for that level. |
| `profile::Profile::func_02040b80` | `0x02040b80` | Part of loading a save: restores where the party is from the save record, namely the ride type, the ship's map and position, the party's position and several saved positions, the map related counters, and the map layout values, then finishes with a follow up call that seems to apply them. |

### `src/main/profile/SaveLoad.cpp`

| Function | Address | What it does |
|---|---|---|
| `profile::SaveLoad::checkbank` | `0x02040cec` | Checks one of the four save slots by reading its first 512 bytes and testing the magic marker and version. Returns 1 for a good slot, -1 if the slot is not valid, and -3 if the save memory could not be read. |
| `profile::SaveLoad::getCatalogView` | `0x02040d40` | Builds the list shown on the load and save screens: reads each of the four save slots, and for the valid ones fills a summary (slot number, hero name, save type, chapter, level, town name code, play time). Also notes which slot was used last. Returns NULL if memory or reading fails. |
| `profile::SaveLoad::getCatalogRecent` | `0x02040e7c` | Returns which save slot was used most recently, as found when the slot list was last built. |
| `profile::SaveLoad::loadbank` | `0x02040e88` | Loads one save slot: checks the save memory works, reads the slot into a temporary buffer, and hands it over to be applied to the game. Returns 0 on failure, otherwise the result of applying the save. |
| `profile::SaveLoad::savebank` | `0x02040ee4` | Writes the current game into one save slot (with the given save type): gathers the game's state into a temporary buffer and writes it to save memory, then remembers which slot was last used. Waits until the write is done. Returns whether it worked. |
| `profile::SaveLoad::savebankAsync` | `0x02040f5c` | Starts saving the current game to a slot without waiting: gathers the state into a buffer and begins the write to save memory in the background. Callers poll for completion with the Wait and Result functions. |
| `profile::SaveLoad::savebankAsyncWait` | `0x02040fcc` | Polls a background save: returns 1 at once if the save never started properly, otherwise reports whether the write to save memory has finished. |
| `profile::SaveLoad::savebankAsyncResult` | `0x02040fe4` | Finishes a background save: frees the temporary buffer, collects the result of the write, and on success remembers the slot as the most recently used one. Returns whether it worked. |
| `profile::SaveLoad::killbank` | `0x02041034` | Erases a save slot by filling a buffer with a filler byte and writing its first 512 bytes, so the slot no longer looks valid. Returns whether the write worked. |
| `profile::SaveLoad::verifybank` | `0x02041078` | Checks that a save slot is intact: reads it and, if the marker looks valid, runs the checksum test. Returns 0 if the card cannot be used or the slot is damaged. |
| `profile::SaveLoad::memorysave` | `0x020410d8` | Low level save write: turns off sleep mode while writing, locks the save chip, writes the data and verifies it, then unlocks and restores sleep mode. Returns 1 on success. |
| `profile::SaveLoad::memorysaveAsync` | `0x02041140` | Low level start of a background save write: turns off sleep mode, locks the save chip and begins writing and verifying the data without waiting. |
| `profile::SaveLoad::memorysaveAsyncWait` | `0x02041194` | Asks whether the background save write has finished yet. |
| `profile::SaveLoad::memorysaveAsyncResult` | `0x0204119c` | Ends a background save write: reads the result, unlocks the save chip, restores sleep mode, and returns 1 on success. |
| `profile::SaveLoad::memoryload` | `0x020411c8` | Low level save read: locks the save chip, reads the requested bytes from save memory, unlocks it, and returns 1 on success. |
| `profile::SaveLoad::setCatalogMacro` | `0x0204121c` | Prepares the text for a save slot's summary line: sets the slot number, town name, chapter and level values, formats the play time as hours and minutes, and gives the text system the hero's name and the time to print. |
| `profile::SaveLoad::getPlaceNameNo` | `0x020412dc` | Picks the text code for a town name from the map name saved with the church save. It tests the first two letters of the map name against a list of about 25 known maps and returns that town's code, or 0 if none match. |
| `profile::SaveLoad::getPlaceNameByChapter` | `0x0204156c` | Returns the town name text code for a save made at the start of a chapter: one code for chapter 1, one for chapter 2, and a default for any other chapter. |
| `profile::SaveLoad::isThisMap` | `0x0204158c` | Returns whether the first two characters of a map name equal the first two characters of another name; a helper for recognising maps. |
| `profile::SaveLoad::isCardOK` | `0x020415b0` | Checks that the save memory can be read at all by reading its first 512 bytes. Returns 1 if so. |
| `profile::SaveLoad::checkBackup` | `0x020415c8` | Checks the whole save memory at start up. If the header marker is missing it formats the memory: writes the header, selects slot 0 and wipes all four slots. Otherwise it checks each slot and wipes any that is damaged. Returns 1 if all is well, -2 if a bad slot was wiped, and -3, -4 or -5 for read, write or wipe failures. |
| `profile::SaveLoad::setSaveBank` | `0x02041694` | Records which of the four save slots was used last by writing a small marked block (with a simple checksum) at the second 512 byte block of save memory. Returns whether the write worked. |
| `profile::SaveLoad::getSaveBank` | `0x020416d8` | Reads back which save slot was used last. If the marker or checksum is wrong it answers slot 0, and if the memory cannot be read it returns -1. |
