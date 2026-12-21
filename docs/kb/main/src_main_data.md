# main: The main program: src/main/data

[Back to the modules](../README.md)

### `src/main/data/ActionData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ActionData::load` | `0x02030b24` | Opens the action data table when it is needed: reads its header and the first page of records into a buffer; it also notes which of two file variants to use. |

### `src/main/data/ActionTypeData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ActionTypeData::load` | `0x0203cdf8` | Opens the action type data table when it is needed: reads its header and the first page of records into a buffer; it also notes which of two file variants to use. |

### `src/main/data/AppriseItemData.cpp`

| Function | Address | What it does |
|---|---|---|
| `AppriseItemData::load` | `0x02036410` | Opens the appraisal item data table (items that can be appraised) by reading its header into a buffer; it also notes which of two file variants to use. |

### `src/main/data/BattleMapData.cpp`

| Function | Address | What it does |
|---|---|---|
| `BattleMapData::load` | `0x020375f4` | Opens the battle map data table (the battle backgrounds and their settings) by reading its header and first page of records; it also notes which of two file variants to use. |

### `src/main/data/BookData.cpp`

| Function | Address | What it does |
|---|---|---|
| `BookData::load` | `0x0203f924` | Opens the book data table by reading its header into a buffer; it also notes which of two file variants to use. |

### `src/main/data/CharaData.cpp`

| Function | Address | What it does |
|---|---|---|
| `CharaData::load` | `0x02037080` | Opens the character data table (the people and monsters on the map) by reading its header into a buffer; it also notes which of two file variants to use. |

### `src/main/data/CharaDataLookup.cpp`

| Function | Address | What it does |
|---|---|---|
| `CharaData::CharaData` | `0x020387d0` | Empty constructor for the character data class; does nothing. |
| `CharaData::~CharaData` | `0x020387d4` | Empty destructor for the character data class; does nothing. |
| `CharaData::getShopIndexRecord` | `0x020387d8` | Finds which entry in one of four shop index tables belongs to a given map and returns its position, or -1 if that map has no shop entry; the table argument picks the first, second, third or the sugoroku (board game) table. |
| `CharaData::getColorCorrectRecord` | `0x020388d0` | Finds the screen colour correction entry for a given map and returns its position, or -1 if the map has none. |
| `CharaData::getFurnitureRecord` | `0x0203891c` | Finds the furniture list entry for a given map (loading and then unloading that table around the search) and returns its position, or -1 if none. |
| `CharaData::find` | `0x02038978` | Finds a character in the character table by its id and returns its position, or 0 if it is not found. |
| `CharaData::getRuraTownVehiclesRecord` | `0x020389c4` | Finds the table entry for the symbol 0x41 among the vehicles records that belong to the current world, and returns its position, or -1; seems to find the town marker used for Rura (the vehicle map). |
| `CharaData::getTownSymbol` | `0x02038a5c` | For the current world, counts through the vehicle/town table, numbering each new town symbol, and returns the symbol number of the town matching a given map, or -1 if none matches. |
| `CharaData::getVehiclesRecordBySymbol` | `0x02038b64` | The reverse of the town symbol lookup: counts the town symbols in the current world's vehicle table and returns the position of the entry for a given symbol number, or -1 if none. |
| `CharaData::getMapCameraRecord` | `0x02038c54` | Finds the map camera setting for a given map and returns its position, or -1 if that map has none. |
| `CharaData::getMapCameraRecordByType` | `0x02038ca0` | Finds the camera setting for a type of map: it uses entry 5 in a special case of map type 10 with a certain story flag set, otherwise the first entry of that type whose gating flag is unset or not yet set; returns -1 if none. |
| `CharaData::getFloorMapNo` | `0x02038d58` | Looks a floor name up in the floor list and returns the map number for it, or 0 if there is no match. |
| `CharaData::getFloorName` | `0x02038dc0` | Looks up a map number in the floor list and returns that floor's name, or nothing if it is not listed. |
| `CharaData::getFloorMapType` | `0x02038e08` | Looks up a map number in the floor list and returns that floor's map type, or 0 if it is not listed. |
| `CharaData::getCurrentFloorRecord` | `0x02038e50` | Finds where the current map sits in the floor list table and returns that position (0 if the map is not listed). |
| `__sinit_0208bfbc` | `0x0208bfbc` | Start-up code for this file: builds the file's global lookup object (g_charaData) before the game runs and registers it to be torn down at exit. |

### `src/main/data/CharacterInitData.cpp`

| Function | Address | What it does |
|---|---|---|
| `CharacterInitData::load` | `0x02030ca0` | Opens the character start-up data table when the game loads its tables: reads the table's header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/CharacterWidthData.cpp`

| Function | Address | What it does |
|---|---|---|
| `CharacterWidthData::load` | `0x02044cb8` | Opens the table of character (font) widths: reads its header and reserves a buffer for it. |
| `CharacterWidthData::unload` | `0x02044cfc` | Releases the buffer held by the character width table. |

### `src/main/data/ClutCodeData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ClutCodeData::load` | `0x02041794` | Opens the colour code table (used for colour palette lookups): reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/DataObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `DataObject::DataObject` | `0x0206e0f4` | Sets up an empty data object (no flag, no memory attached). |
| `DataObject::DataObject` | `0x0206e110` | Sets up an empty data object (no flag, no memory attached); a second compiled copy of the same constructor. |
| `DataObject::~DataObject` | `0x0206e12c` | Does nothing; the data object has nothing to tear down in its destructor (the memory is freed by cleanup instead). |
| `DataObject::~DataObject` | `0x0206e130` | Does nothing; a second compiled copy of the data object's empty destructor. |
| `DataObject::setup` | `0x0206e134` | Loads a file from the cartridge into memory and remembers where it is and how big it is, counting one more live data object. |
| `DataObject::setup` | `0x0206e188` | A short entry that seems to forward to the full file loading routine for a data object. |
| `DataObject::cleanup` | `0x0206e1a4` | Frees the file's memory if this object loaded one, clears it back to empty and lowers the live data object count. |
| `DataObject::getAddr` | `0x0206e1ec` | Returns the address in memory where the loaded file's data starts. |
| `DataObject::getSize` | `0x0206e1f4` | Returns the size of the loaded file's data. |
| `DataObject::read` | `0x0206e1fc` | Reads a file from the cartridge into the memory this object already holds. |
| `LZDataObject::setup` | `0x0206e218` | Loads a file like the plain data object does, but if it turns out to be compressed it unpacks it into a new block, frees the packed copy and keeps the unpacked size. |
| `LZDataObject::setup` | `0x0206e2a8` | A short entry that seems to forward to the full loading routine for compressed-capable data objects. |
| `DqvDataObject::setup` | `0x0206e2c4` | Loads a file that is always stored compressed, unpacking it as it is read, and remembers its address and size. |

### `src/main/data/DqvBattleTables.cpp`

| Function | Address | What it does |
|---|---|---|
| `func_02030d04` | `0x02030d04` | Looks up the stat record for a party character at a given level: picks the file for that character, opens its table and returns the record for that level (the level growth data). |
| `DqvBattleTables::DqvBattleTables` | `0x02030da8` | Constructor of the object that holds the game's battle and level data tables; it has nothing to set up itself. |
| `DqvBattleTables::~DqvBattleTables` | `0x02030db4` | Destructor of the same table holder; it has nothing to clean up. |
| `func_02030dc0` | `0x02030dc0` | Loads all of the game's data tables at start-up: reads the master index file, then opens each table in turn (floors, encounters, characters, actions, items, shops, slot, poker and stadium text, towns, vehicles, time zones, colours and more). |
| `DqvBattleTables::unkfunc_dqv_02030e5c` | `0x02030e5c` | Reads one entry from the master index file loaded at start-up; the loaders use it to decide how to open each data table. |
| `__sinit_0208bbe4` | `0x0208bbe4` | Start-up code for this file: builds the table holder's global object before the game runs and registers it to be torn down at exit. |

### `src/main/data/EffectColorData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EffectColorData::load` | `0x02036a14` | Opens the effect colour table: reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/EffectMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EffectMessageData::load` | `0x0203ce5c` | Opens the table of battle effect messages: reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/EffectParamData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EffectParamData::load` | `0x02035bb4` | Opens the effect parameter table: reads its header, reserves a buffer from the heap and reads the first page of records. |
| `EffectParamData::unload` | `0x02035c0c` | Releases the buffer held by the effect parameter table. |

### `src/main/data/EncountLayoutData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EncountLayoutData::load` | `0x02036f34` | Opens the table of how enemy groups are laid out in battle: reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/EncountSpecialData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EncountSpecialData::load` | `0x02034958` | Opens the special encounter table: reads its header and points it at a fixed buffer; records are read later as needed. |

### `src/main/data/EncountTableData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EncountTableData::load` | `0x020349a4` | Opens the random encounter table (which monsters appear where): reads its header and points it at a fixed buffer; records are read later as needed. |

### `src/main/data/EventFlagData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EventFlagData::load` | `0x02034a50` | Opens the event flag table: reads its header and reserves a buffer from the heap for it. |
| `EventFlagData::unload` | `0x02034a94` | Releases the buffer held by the event flag table. |

### `src/main/data/EventListData.cpp`

| Function | Address | What it does |
|---|---|---|
| `EventListData::load` | `0x020349f4` | Opens the event list table: reads its header and reserves a buffer from the heap for it. |
| `EventListData::unload` | `0x02034a38` | Releases the buffer held by the event list table. |

### `src/main/data/FieldSymbolData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FieldSymbolData::load` | `0x0203f1c4` | Opens the field symbol table (the markers shown on the map): reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/FloorListData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FloorListData::load` | `0x02030c3c` | Opens the floor list table (the list of maps and floors): reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/FloorParamData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FloorParamData::load` | `0x02035034` | Opens the floor parameter table: reads its header and points it at a fixed buffer; records are read later as needed. |

### `src/main/data/FukuroArmorData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FukuroArmorData::load` | `0x02036e54` | Opens the table for armor kept in the bag (the Fukuro, the item sack): reads its header, reserves a heap buffer and reads the first page of records. |
| `FukuroArmorData::unload` | `0x02036eac` | Releases the buffer held by the bag armor table. |

### `src/main/data/FukuroItemData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FukuroItemData::load` | `0x02036ec4` | Opens the table for items kept in the bag (the Fukuro): reads its header, reserves a heap buffer and reads the first page of records. |
| `FukuroItemData::unload` | `0x02036f1c` | Releases the buffer held by the bag item table. |

### `src/main/data/FukuroWeaponData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FukuroWeaponData::load` | `0x02036de4` | Opens the table for weapons kept in the bag (the Fukuro): reads its header, reserves a heap buffer and reads the first page of records. |
| `FukuroWeaponData::unload` | `0x02036e3c` | Releases the buffer held by the bag weapon table. |

### `src/main/data/FurnitureListData.cpp`

| Function | Address | What it does |
|---|---|---|
| `FurnitureListData::load` | `0x02042b88` | Opens the furniture list table: reads its header, reserves a heap buffer and reads the first page of records. |
| `FurnitureListData::unload` | `0x02042be0` | Releases the buffer held by the furniture list table. |

### `src/main/data/HukubikiPrizeData.cpp`

| Function | Address | What it does |
|---|---|---|
| `HukubikiPrizeData::load` | `0x02036d94` | Opens the lottery prize table (a Hukubiki is a prize draw): reads its header and points it at a fixed buffer; records are read later as needed. |
| `HukubikiPrizeData::unload` | `0x02036de0` | Does nothing; the lottery prize table has nothing to release. |

### `src/main/data/ItemList.cpp`

| Function | Address | What it does |
|---|---|---|
| `ItemList::load` | `0x02035b50` | Opens the item list table: reads its header, points it at a fixed buffer and reads the first page of records. |

### `src/main/data/KeydataArphaData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeydataArphaData::load` | `0x0208adc8` | Opens the Arpha key data table (seems to be input key or button data for a mini game or tool): reads its header, reserves a heap buffer and reads the first page. |
| `KeydataArphaData::unload` | `0x0208ae20` | Releases the buffer held by the Arpha key data table. |

### `src/main/data/KeydataDireData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeydataDireData::load` | `0x0208ac78` | Opens the Dire key data table (seems to be input key or button data): reads its header, reserves a heap buffer and reads the first page. |
| `KeydataDireData::unload` | `0x0208acd0` | Releases the buffer held by the Dire key data table. |

### `src/main/data/KeydataJhData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeydataJhData::load` | `0x020436dc` | Opens the JH key data table (seems to be input key or button data): reads its header, reserves a heap buffer and reads the first page. |
| `KeydataJhData::unload` | `0x02043734` | Releases the buffer held by the JH key data table. |

### `src/main/data/KeydataJkData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeydataJkData::load` | `0x0204358c` | Opens the JK key data table (seems to be input key or button data): reads its header, reserves a heap buffer and reads the first page. |
| `KeydataJkData::unload` | `0x020435e4` | Releases the buffer held by the JK key data table. |

### `src/main/data/KeytableArphaData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeytableArphaData::load` | `0x0208ace8` | Opens the Arpha key table (seems to be a companion to the Arpha key data): reads its header, reserves a heap buffer and reads the first page. |
| `KeytableArphaData::unload` | `0x0208ad40` | Releases the buffer held by the Arpha key table. |

### `src/main/data/KeytableDireData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeytableDireData::load` | `0x0208ad58` | Opens the "keytable dire" data file (purpose of the table not identified) at start-up: picks which copy of the file to read, reads its header, gets a memory buffer for a page of records and loads the first page. |
| `KeytableDireData::unload` | `0x0208adb0` | Gives back the memory the "keytable dire" data file was using. |

### `src/main/data/KeytableJhData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeytableJhData::load` | `0x020435fc` | Opens the "keytable jh" data file (purpose of the table not identified): picks which copy of the file to read, reads its header, gets a memory buffer for a page of records and loads the first page. |
| `KeytableJhData::unload` | `0x02043654` | Gives back the memory the "keytable jh" data file was using. |

### `src/main/data/KeytableJkData.cpp`

| Function | Address | What it does |
|---|---|---|
| `KeytableJkData::load` | `0x0204366c` | Opens the "keytable jk" data file (purpose of the table not identified): picks which copy of the file to read, reads its header, gets a memory buffer for a page of records and loads the first page. |
| `KeytableJkData::unload` | `0x020436c4` | Gives back the memory the "keytable jk" data file was using. |

### `src/main/data/LevelData.cpp`

| Function | Address | What it does |
|---|---|---|
| `LevelDataTable::setBufferSize` | `0x0206e30c` | Limits how many records the table may hold in memory at once to fit a fixed buffer, and forgets which page is currently loaded. |
| `LevelDataTable::allocBuffer` | `0x0206e344` | Reserves memory for one page of records from the game's main heap and marks that no page is loaded yet. |
| `LevelDataTable::freeBuffer` | `0x0206e360` | Gives a table's page buffer back to the heap. |
| `LevelDataTable::get` | `0x0206e36c` | Returns the record with the given number from a paged data table. If the record is not in the page already in memory, it clears the buffer and reads in the page that holds it first. |
| `LevelDataTable::readHeader` | `0x0206e400` | Reads the header at the start of a table's data file and copies its fields into the table object: the number of records, the size of one record, how many fit in a page, and the page position. |
| `LevelDataTable::alloc` | `0x0206e45c` | Reserves heap memory big enough for the given number of records of this table, aligned to 32 bytes. |
| `LevelDataTable::free` | `0x0206e480` | Hands a table's buffer back to the heap. |
| `LevelDataTable::readPage` | `0x0206e494` | Reads one page of records from the table's file into the buffer, starting at the wanted record but pulled back near the end of the file so that a whole page always fits. Remembers where the page starts. |
| `LevelDataTable::clearBuffer` | `0x0206e4f4` | Fills a table's page buffer with zeros. |

### `src/main/data/MapChurchData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MapChurchData::load` | `0x0204172c` | Opens the map church data file (seems to be the per-map church/save-priest information): picks which copy of the file to read, reads its header, uses a fixed built-in buffer and loads the first page. |
| `MapChurchData::unload` | `0x02041790` | Does nothing; the map church data uses a fixed buffer, so there is nothing to free. |

### `src/main/data/MeisanhinData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MeisanhinData::load` | `0x02041c58` | Opens the "meisanhin" data file (the name suggests famous local products, such as specialty goods): picks which copy of the file to read, reads its header, uses a fixed built-in buffer and loads the first page. |
| `MeisanhinData::unload` | `0x02041cbc` | Does nothing; this data uses a fixed buffer, so there is nothing to free. |

### `src/main/data/MonsterAnimData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MonsterAnimData::load` | `0x02037cd8` | Opens the monster animation data file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |
| `MonsterAnimData::unload` | `0x02037d24` | Does nothing; the monster animation data uses a fixed buffer, so there is nothing to free. |

### `src/main/data/MonsterLevelData.cpp`

| Function | Address | What it does |
|---|---|---|
| `MonsterLevelData::load` | `0x02030b88` | Opens the monster data file (the table of monster stats by level): picks which copy of the file to read, reads its header, uses a fixed built-in buffer and loads the first page. |

### `src/main/data/MsgPackCache.cpp`

| Function | Address | What it does |
|---|---|---|
| `MsgPackCache::setup` | `0x0206dc2c` | Short form of the message pack setup: sets up a message pack that is read whole from one file, with no streaming cache. |
| `MsgPackCache::setup` | `0x0206dc3c` | Full setup of a message pack: remembers the name of a file that is loaded whole into memory and the name of a file that is read piece by piece, and if the second exists it also builds the cache for it. |
| `MsgPackCache::get` | `0x0206dc68` | Finds a text message by number. It first looks in the fully loaded pack, then in the cache of recently read messages, and otherwise reads the message from the streamed file into the least recently used cache slot. |
| `MsgPackCache::clearCache` | `0x0206dd28` | Empties the message cache by marking every slot as unused. |
| `MsgPackCache::initCache` | `0x0206dd54` | Builds the cache for the streamed message file: reserves memory for the slots and their bookkeeping, reads the file's index into memory so message positions can be found later, and starts with an empty cache. |
| `MsgPackCache::findCache` | `0x0206dde4` | Looks through the message cache slots for a given message number and returns its text if it is already there, otherwise nothing. |

### `src/main/data/PartyTalkEnding.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkEnding::load` | `0x02039a1c` | Opens the ending party chat data file (what party members say during the ending, as far as the name tells): picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PartyTalkEnding::unload` | `0x02039a60` | Gives back the memory the ending party chat data was using. |

### `src/main/data/PartyTalkEndingIndexData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkEndingIndexData::load` | `0x0204389c` | Opens the index file for the ending party chat: picks which copy of the file to read, reads its header, gets a buffer and loads the first page. |
| `PartyTalkEndingIndexData::unload` | `0x020438f4` | Gives back the memory the ending party chat index was using. |

### `src/main/data/PartyTalkMonsterData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkMonsterData::load` | `0x0203eaa4` | Opens the party chat data file for monster companions: picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PartyTalkMonsterData::unload` | `0x0203eae8` | Gives back the memory the monster party chat data was using. |

### `src/main/data/PartyTalkSeinen.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkSeinen::load` | `0x02039a78` | Opens the party chat data file for the grown-up ("seinen") part of the story: picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PartyTalkSeinen::unload` | `0x02039abc` | Gives back the memory the grown-up party chat data was using. |

### `src/main/data/PartyTalkSeinenIndexData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkSeinenIndexData::load` | `0x0204374c` | Opens the index file for the grown-up party chat: picks which copy of the file to read, reads its header, gets a buffer and loads the first page. |
| `PartyTalkSeinenIndexData::unload` | `0x020437a4` | Gives back the memory the grown-up party chat index was using. |

### `src/main/data/PartyTalkSounen.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkSounen::load` | `0x02039ad4` | Opens the party chat data file for the young-adult ("sounen") part of the story: picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PartyTalkSounen::unload` | `0x02039b18` | Gives back the memory the young-adult party chat data was using. |

### `src/main/data/PartyTalkSounenIndexData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkSounenIndexData::load` | `0x020437bc` | Opens the index file for the young-adult party chat: picks which copy of the file to read, reads its header, gets a buffer and loads the first page. |
| `PartyTalkSounenIndexData::unload` | `0x02043814` | Gives back the memory the young-adult party chat index was using. |

### `src/main/data/PartyTalkYounen.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkYounen::load` | `0x02039b30` | Opens the party chat data file for the childhood ("younen") part of the story: picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PartyTalkYounen::unload` | `0x02039b74` | Gives back the memory the childhood party chat data was using. |

### `src/main/data/PartyTalkYounenIndexData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PartyTalkYounenIndexData::load` | `0x0204382c` | Opens the index file for the childhood party chat: picks which copy of the file to read, reads its header, gets a buffer and loads the first page. |
| `PartyTalkYounenIndexData::unload` | `0x02043884` | Gives back the memory the childhood party chat index was using. |

### `src/main/data/PlayerCarriageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PlayerCarriageData::load` | `0x02046468` | Opens the player carriage (wagon) data file: picks which copy of the file to read, reads its header and gets a buffer from the heap. |
| `PlayerCarriageData::unload` | `0x020464ac` | Gives back the memory the carriage data was using. |

### `src/main/data/PokerMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `PokerMessageData::load` | `0x0203f840` | Opens the poker message data file (the text used by the poker mini game, as far as the name tells): picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopData1Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopData1Data::load` | `0x020368d0` | Opens the first shop data file (what a shop sells, seems to be): picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopData2Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopData2Data::load` | `0x0203691c` | Opens the second shop data file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopData3Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopData3Data::load` | `0x02036968` | Opens the third shop data file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopDataSugorokuData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopDataSugorokuData::load` | `0x020375a8` | Opens the shop data file for the sugoroku (board game) shop: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopIndex1Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopIndex1Data::load` | `0x020369b4` | Opens the first shop index file (seems to list which shops exist or where their goods start): picks which copy of the file to read, reads its header, uses a fixed built-in buffer and loads the first page. |

### `src/main/data/ShopIndex2Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopIndex2Data::load` | `0x02037208` | Opens the second shop index file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopIndex3Data.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopIndex3Data::load` | `0x020371bc` | Opens the third shop index file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/ShopIndexSugorokuData.cpp`

| Function | Address | What it does |
|---|---|---|
| `ShopIndexSugorokuData::load` | `0x0203755c` | Opens the shop index file for the sugoroku (board game) shop: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/SlotDrumData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SlotDrumData::load` | `0x0203e450` | Opens the slot machine reel ("drum") data file used by the casino slots: picks which copy of the file to read, reads its header, uses a fixed built-in buffer and loads the first page. |

### `src/main/data/SlotMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SlotMessageData::load` | `0x0203f88c` | Opens the slot machine message data file: picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/SplitMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SplitMessageData::load` | `0x02030bec` | Opens the split message data file (seems to be message text split into pieces): picks which copy of the file to read, reads its header and sets up a fixed built-in buffer. Pages are loaded later on demand. |

### `src/main/data/StadiumCardData.cpp`

| Function | Address | What it does |
|---|---|---|
| `StadiumCardData::load` | `0x0203f228` | Loads the Stadium card table from the game's data files: picks which of two file variants to use, reads the table's header, and reads its first page into a fixed buffer. |

### `src/main/data/StadiumMessageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `StadiumMessageData::load` | `0x0203f8d8` | Loads the Stadium message table from the game's data files: picks which of two file variants to use, reads the table's header and sets up a fixed buffer. Pages are read later on demand. |

### `src/main/data/SugorokuChanceData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuChanceData::load` | `0x02037324` | Loads the board game (sugoroku) chance square table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `SugorokuChanceData::unload` | `0x02037388` | Nothing to do when the board game chance table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuChangeData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuChangeData::load` | `0x0203738c` | Loads the board game (sugoroku) change square table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `SugorokuChangeData::unload` | `0x020373ec` | Nothing to do when the board game change table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuData::load` | `0x02037254` | Loads the main board game (sugoroku) table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `SugorokuData::unload` | `0x020372b8` | Nothing to do when the main board game table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuDropData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuDropData::load` | `0x02044ba0` | Loads the board game (sugoroku) drop table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `SugorokuDropData::unload` | `0x02044c00` | Nothing to do when the board game drop table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuPanelData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuPanelData::load` | `0x02037464` | Loads the board game (sugoroku) panel table from the data files: picks the file variant, reads the header and sets up a fixed buffer. Pages are read later on demand. |
| `SugorokuPanelData::unload` | `0x020374b0` | Nothing to do when the board game panel table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuSpecialData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuSpecialData::load` | `0x020372bc` | Loads the board game (sugoroku) special square table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `SugorokuSpecialData::unload` | `0x02037320` | Nothing to do when the board game special table is unloaded; it uses a fixed buffer. |

### `src/main/data/SugorokuStageData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SugorokuStageData::load` | `0x020417f4` | Loads the board game (sugoroku) stage table from the data files: picks the file variant, reads the header, then gets a buffer from the table and reads the first page into it. |
| `SugorokuStageData::unload` | `0x0204184c` | Gives the board game stage table's buffer back when the table is unloaded. |

### `src/main/data/SurechigaiData.cpp`

| Function | Address | What it does |
|---|---|---|
| `SurechigaiData::load` | `0x02041cc0` | Loads the table for the wireless passing-by encounters (surechigai) from the data files: picks the file variant, reads the header and sets up a fixed buffer. Pages are read later on demand. |
| `SurechigaiData::unload` | `0x02041d10` | Nothing to do when the passing-by encounter table is unloaded; it uses a fixed buffer. |

### `src/main/data/TimezoneData.cpp`

| Function | Address | What it does |
|---|---|---|
| `TimezoneData::load` | `0x0203f2c4` | Loads the time of day (timezone) table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |

### `src/main/data/TownTruckSwitchData.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownTruckSwitchData::load` | `0x02046388` | Loads the town truck switch table from the data files: picks the file variant, reads the header, then gets a buffer from the table and reads the first page into it. |
| `TownTruckSwitchData::unload` | `0x020463e0` | Gives the town truck switch table's buffer back when the table is unloaded. |

### `src/main/data/TruckGoalData.cpp`

| Function | Address | What it does |
|---|---|---|
| `TruckGoalData::load` | `0x020463f8` | Loads the truck goal table from the data files: picks the file variant, reads the header, then gets a buffer from the table and reads the first page into it. |
| `TruckGoalData::unload` | `0x02046450` | Gives the truck goal table's buffer back when the table is unloaded. |

### `src/main/data/VehiclesData.cpp`

| Function | Address | What it does |
|---|---|---|
| `VehiclesData::load` | `0x02038768` | Loads the vehicles table from the data files: picks the file variant, reads the header and the first page into a fixed buffer. |
| `VehiclesData::unload` | `0x020387cc` | Nothing to do when the vehicles table is unloaded; it uses a fixed buffer. |
