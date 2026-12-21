#pragma once
#include <globaldefs.h>

// DQV: tables of fixed-size records in data/leveldata/*.dat (a 0x14-byte
// header like this one, then the records), read a page of records at a time
// into a buffer (0x0206e30c-0x0206e514, ARM: src/main/data/LevelData.cpp)
struct LevelDataTable {
    int unk00_;                                 // 0x00
    unsigned int count_;                        // 0x04  records in the file
    unsigned int recordSize_;                   // 0x08
    unsigned int pageCount_;                    // 0x0C  records a page holds
    int pageStart_;                             // 0x10  first record in the buffer, -1: none

    void setBufferSize(unsigned int size);      // fewer records a page if the buffer is smaller
    void* allocBuffer();
    void freeBuffer(void* buffer);
    // the record (in the buffer; the page holding it is read first if needed)
    void* get(int index, void* buffer, const char* file, int arg);
    void readHeader(const char* file, int arg);
    void* alloc(int count);
    void free(void* buffer);
    void readPage(void* buffer, const char* file, int start, int count, int arg);
    void clearBuffer(void* buffer);
};

// data/leveldata/dq5ds_chara_data.dat: one record per character graphic
struct CharaDataRecord {
    unsigned short id;                          // 0x00  the character number scripts use
    unsigned char unk02;                        // 0x02  (with unk03: the billboard's size?)
    unsigned char unk03;                        // 0x03  at least 0x20
    signed char flags;                          // 0x04  bits 0-1 voice, 2-4 type, 5-7 kind

    // TownCharacterBase::TOWN_CHARACTER_*
    signed char getType() { return (flags & 0x1c) >> 2; }
    void setType(int type) { flags &= ~0x1c; flags += type << 2; }
    signed char getKind() { return (flags & 0xe0) >> 5; }
    signed char getVoice() { return flags & 3; }  // 0-3: TalkSoundManager's NONE, HIGH, MIDDLE, LOW
};

struct CharaData {
    CharaData();
    ~CharaData();
    int find(int id);                           // the record with this id (0 if none)
    int getColorCorrectRecord(int mapNo);        // StageStatus::setup keeps these three
    int getShopIndexRecord(int a, int b);
    int getFurnitureRecord(int mapNo);
    int getMapCameraRecord(int mapNo);        // TownImageMap: >= 0 when the player's place is kept for the town map
    int getMapCameraRecordByType(int mapType);      // the map type's record of dq5ds_map_camera.dat (-1: none)
    int getFloorMapNo(const char* name); // the map's number by its name
    char* getFloorName(int mapNo);      // the map's name by its number
    int getFloorMapType(int mapNo);        // DqvGlobal::updateMapType
    int getCurrentFloorRecord();                 // DQV: the current map's floor (FloorParamData)
    int getTownSymbol(int mapNo);        // DQV: the world map's field type at the town (-1: none; with VehiclesData)
    int getRuraTownVehiclesRecord();                 // DQV: Rura's town when it starts in a town (DqvGameStart::setRuraLink)
    int getVehiclesRecordBySymbol(int a);            // DQV: Rura's town (VehiclesData's record)

    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;                  // "data/leveldata/dq5ds_chara_data.dat"
    static unsigned int s_storage[0x200];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0x10

    static CharaDataRecord* get(int index) { return (CharaDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

extern CharaData g_charaData;

// data/leveldata/dq5ds_item_list.dat: one record per item
// DQV: an item (status::UseItem reads it)
struct ItemListRecord {
    int unk_00;                                 // 0x00
    int menuMessage;                            // 0x04
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
    unsigned short unk_10;                      // 0x10
    unsigned short buyPrice;                    // 0x12
    unsigned short unk_14;
    unsigned short unk_16;                      // 0x16  UseItem's sell price and equip value
    unsigned short action;                      // 0x18
    unsigned short battleAction;                // 0x1A
    unsigned short typeSort;                    // 0x1C
    unsigned short unk_1e;
    unsigned char type;                         // 0x20  1-based
    unsigned char unk_21;                       // 0x21
    unsigned char unk_22;                       // 0x22
    unsigned char type2;                        // 0x23  as type
    signed char jobs[3];                        // 0x24  who can equip it (bit per job 1-24)
    signed char flags27;                        // 0x27  bit 0: job 25; 1: lost when used; 2: cursed; bit 3: TownFurnitureItem waits for the message window; 4-5: sell; 6-7: throw
    signed char flags28;                        // 0x28  0-1: order; 2-4: what equipping it raises
};

// DQV: data/leveldata/dq5ds_partytalk_ending.dat, the party's talk in the ending's years
struct PartyTalkEnding {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_seinen.dat, the party's talk in the young man's years
struct PartyTalkSeinen {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_sounen.dat, the party's talk in the boy's years
struct PartyTalkSounen {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_younen.dat, the party's talk in the child's years
struct PartyTalkYounen {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry
    static void unload();
};

// DQV: a record of data/leveldata/dq5ds_event_list.dat
struct EventListRecord {
    unsigned short mapNo_;                      // 0x00  the event's number (0: another member of the one before)
    unsigned short gold_;                       // 0x02
    unsigned short equipment_[5];               // 0x04  the member's
    unsigned char level_;                       // 0x0E
    unsigned char member_;                      // 0x0F
    char unk_10[0x80];
    char mapName_[8];                           // 0x90  the map file's name
    signed char period_;                        // 0x98  low 4 bits: the story's period
};

// DQV: data/leveldata/dq5ds_event_list.dat
struct EventListData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xC
    static void unload();
    static EventListRecord* get(int index) { return (EventListRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a record of data/leveldata/dq5ds_event_flag.dat (Status::setEventFlag)
struct EventFlagRecord {
    unsigned short scenario_[12];               // 0x00  set by every event up to this one
    unsigned short flag_[6];                    // 0x18  set by this one
    unsigned char unk_24[2];
    unsigned char member_;                      // 0x26  joins at this event
    char byte_1;                                // 0x27  bits: flags 20, 1-7
    char byte_2;                                // 0x28  flags 8-15
    char byte_3;                                // 0x29  flags 16-19
};

// DQV: data/leveldata/dq5ds_event_flag.dat
struct EventFlagData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x3
    static void unload();
    static EventFlagRecord* get(int index) { return (EventFlagRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: an effect's settings (DQIV: param::EffectParam, two bytes longer)
struct EffectParamRecord {
    int scale;                                  // 0x00
    unsigned short index;                       // 0x04  the effect (its file number)
    unsigned short frame;                       // 0x06  DQIV's EffectParam frame
    unsigned short homing;                      // 0x08
    unsigned short sound;                       // 0x0A
    unsigned short camera;                      // 0x0C
    unsigned short camera2;                     // 0x0E
    unsigned char interval;                     // 0x10
    unsigned char color;                        // 0x11  0: none
    unsigned char hold;                         // 0x12
    unsigned char wait;                         // 0x13
    signed char byte_14;                        // 0x14  bit 0: not at a target without damage, 1-2: the display type, 3-6: the null type
    signed char byte_15;                        // 0x15  bits 0-3: a random spread
};

// DQV: data/leveldata/dq5ds_effect_param.dat
struct EffectParamData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xA
    static void unload();

    static EffectParamRecord* get(int index) { return (EffectParamRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_fukuro_weapon.dat
// DQV: a record of data/leveldata/dq5ds_fukuro_*.dat: the bag's starting items at an event
struct FukuroRecord {
    unsigned short unk_00;
    unsigned char item_[17];                    // 0x02  (0: no more)
};
struct FukuroWeaponData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x8E
    static void unload();
    static FukuroRecord* get(int index) { return (FukuroRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_fukuro_armor.dat
struct FukuroArmorData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x8D
    static void unload();
    static FukuroRecord* get(int index) { return (FukuroRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_fukuro_item.dat
struct FukuroItemData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x8C
    static void unload();
    static FukuroRecord* get(int index) { return (FukuroRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_partytalk_monster.dat
struct PartyTalkMonsterRecord {
    int unk_00;
    int message_;                               // 0x04
    unsigned char unk_08[0x26 - 8];
    signed char kind_;                          // 0x26  the monster (a member store character)
    signed char sound_;                         // 0x27  0x13-0x15: the talk sound
};
struct PartyTalkMonsterData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xCC
    static void unload();
    static PartyTalkMonsterRecord* get(int index) { return (PartyTalkMonsterRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_sugoroku_stage.dat
struct SugorokuStageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9A
    static void unload();
};

// DQV: data/leveldata/dq5ds_endhanabira.dat, the ending's petals (ov004): its page goes
// into a buffer of the overlay's own
// one record per credits picture: where a petal animation starts as it scrolls
struct EndHanabiraRecord {
    unsigned char y;                            // 0x00  the picture's height that starts the petals (plus 0xC0)
    unsigned char unk01;                        // 0x01
    signed char flags;                          // 0x02  bits 0-3: the petal animation, 1 to 3

    signed char getPetal() { return flags & 0xf; }
};

struct EndHanabiraData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xF9
    static EndHanabiraRecord* get(int index) { return (EndHanabiraRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a record of dq5ds_furniture_list.dat
struct FurnitureListRecord {
    int mapNo;                                  // 0x00
};

// DQV: data/leveldata/dq5ds_furniture_list.dat
struct FurnitureListData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xB4
    static void unload();
    static FurnitureListRecord* get(int index) { return (FurnitureListRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a character of the name entry keyboard (the dq5ds_keydata_*.dat records)
struct KeydataRecord {
    int code_;                                  // 0x00  UTF-8 bytes
    unsigned short id_;                         // 0x04  +100 with a dakuten, +200 with a handakuten
};

// DQV: a key of the name entry keyboard (the dq5ds_keytable_*.dat records)
struct KeytableRecord {
    unsigned char code_;                        // 0x00
    unsigned char right_;                       // 0x01  the neighbour keys' ids
    unsigned char up_;                          // 0x02
    unsigned char down_;                        // 0x03
    unsigned char left_;                        // 0x04
    unsigned char id_;                          // 0x05
    unsigned char type_;                        // 0x06
};

// DQV: data/leveldata/dq5ds_keydata_jk.dat
struct KeydataJkData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xBF
    static void unload();
    static KeydataRecord* get(int index) { return (KeydataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keytable_jh.dat
struct KeytableJhData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xC0
    static void unload();
    static KeytableRecord* get(int index) { return (KeytableRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keytable_jk.dat
struct KeytableJkData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xC1
    static void unload();
    static KeytableRecord* get(int index) { return (KeytableRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keydata_jh.dat
struct KeydataJhData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xBE
    static void unload();
    static KeydataRecord* get(int index) { return (KeydataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_partytalk_seinen_index.dat
struct PartyTalkSeinenIndexData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xCE
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_sounen_index.dat
struct PartyTalkSounenIndexData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xCF
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_younen_index.dat
struct PartyTalkYounenIndexData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xCD
    static void unload();
};

// DQV: data/leveldata/dq5ds_partytalk_ending_index.dat
struct PartyTalkEndingIndexData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xD0
    static void unload();
};

// DQV: data/leveldata/dq5ds_character_width.dat
struct CharacterWidthRecord {
    int unk_00;                                 // 0x00  the world map's third width
    int width0_;                                // 0x04  0: the default
    int width1_;                                // 0x08
    int fieldWidth1_;                           // 0x0C  the world map's
    int fieldWidth0_;                           // 0x10
    int fieldWidth3_;                           // 0x14
    unsigned short charaNo_;                    // 0x18
};

struct CharacterWidthData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xD4
    static void unload();
    static CharacterWidthRecord* get(int index) { return (CharacterWidthRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a switch of the minecart rails
struct TownTruckSwitchRecord {
    unsigned short uidB_;                       // 0x00  the pair's other map object
    unsigned short unk_02;
    unsigned short point_;                      // 0x04  the rail point it throws
    unsigned short unk_06;
    unsigned short uid_;                        // 0x08  its map object
    signed char state_;                         // 0x0A  bits 0-2: the object's state when on, 3-5: the other's
};

// DQV: data/leveldata/dq5ds_town_truck_switch.dat
struct TownTruckSwitchData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xDF
    static void unload();
    static TownTruckSwitchRecord* get(int index) { return (TownTruckSwitchRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a place a cart has to reach
struct TruckGoalRecord {
    int x_;                                     // 0x00
    int y_;                                     // 0x04
    int z_;                                     // 0x08
    unsigned short mapNo_;                      // 0x0C
    unsigned short uid_;                        // 0x0E  the cart
    short rotY_;                                // 0x10
};

// DQV: data/leveldata/dq5ds_truck_goal.dat
struct TruckGoalData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xDE
    static void unload();
    static TruckGoalRecord* get(int index) { return (TruckGoalRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_player_carriage.dat
// DQV: a record of data/leveldata/dq5ds_player_carriage.dat, by map
// (BasePartyStatus's unkfunc_dqv_02034284 lines the party up for the wagon)
struct PlayerCarriageRecord {
    unsigned short mapNo_;                      // 0x00
    unsigned char unk_02;
    signed char flags_;                         // 0x03
    int isEnabled() { return (signed char)(flags_ & 1); }               // bit 0
    int isAlways() { return (signed char)((flags_ & 2) >> 1); }         // bit 1: also when someone can walk
    int isRevival() { return (signed char)((flags_ & 4) >> 2); }        // bit 2: a town trigger revives the hero here after a wipe-out
};

struct PlayerCarriageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xD3
    static void unload();
    static PlayerCarriageRecord* get(int index) { return (PlayerCarriageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keydata_dire.dat
struct KeydataDireData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xBE
    static void unload();
    static KeydataRecord* get(int index) { return (KeydataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keytable_arpha.dat
struct KeytableArphaData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xC0
    static void unload();
    static KeytableRecord* get(int index) { return (KeytableRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keytable_dire.dat
struct KeytableDireData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xC1
    static void unload();
    static KeytableRecord* get(int index) { return (KeytableRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_keydata_arpha.dat
struct KeydataArphaData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xBF
    static void unload();
    static KeydataRecord* get(int index) { return (KeydataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_split_message.dat
// DQV: a record of data/leveldata/dq5ds_split_message.dat: a message (branch)
// and the variants BaseActionMessage picks from by the situation (DQIV's
// param::SplitMsg names where DQV's tests are DQIV's)
struct SplitMessageRecord {
    unsigned int branch;                        // 0x00
    unsigned int unk_04;                        // 0x04  g_Party.unkfunc_dqv_0200c984() at least 2
    unsigned int aliveTwo;                      // 0x08
    unsigned int unk_0c;                        // 0x0C  one target
    unsigned int unk_10;                        // 0x10  two targets or more
    unsigned int monsterOne;                    // 0x14
    unsigned int monsterTwo;                    // 0x18
    unsigned int monsterMore;                   // 0x1C
    unsigned int unk_20;                        // 0x20
    unsigned int unk_24;                        // 0x24
    unsigned int unk_28;                        // 0x28
    unsigned int unk_2c;                        // 0x2C
    unsigned int unk_30;                        // 0x30
    unsigned int unk_34;                        // 0x34
    unsigned int alive;                         // 0x38
    unsigned int dead;                          // 0x3C
    unsigned int astoron;                       // 0x40
    unsigned int mosyasu;                       // 0x44
    unsigned int splitAvoid;                    // 0x48
    unsigned int split;                         // 0x4C
    unsigned int avoid;                         // 0x50
    unsigned int equip;                         // 0x54
    unsigned int notEquip;                      // 0x58
    unsigned int male;                          // 0x5C
    unsigned int female;                        // 0x60
    unsigned int unk_64;                        // 0x64
    unsigned int unk_68;                        // 0x68
    unsigned int unk_6c;                        // 0x6C
    unsigned int unk_70;                        // 0x70
    unsigned int wastePlace;                    // 0x74
    unsigned int rura;                          // 0x78
    unsigned int riremito;                      // 0x7C
    unsigned int unk_80;                        // 0x80
    unsigned int coffer_[8];                    // 0x84  by the coffer the Inpas looks into
    unsigned int unk_a4;                        // 0xA4
    unsigned int random_[11];                   // 0xA8  one of them at random
    unsigned int unk_d4;                        // 0xD4
    unsigned int unk_d8;                        // 0xD8
    unsigned int aliveOne;                      // 0xDC
    unsigned int unk_e0;                        // 0xE0  g_Party.unkfunc_dqv_0200c984() 1
    unsigned int unk_e4;                        // 0xE4
    unsigned int unk_e8;                        // 0xE8
    unsigned int unk_ec;                        // 0xEC
    unsigned int unk_f0;                        // 0xF0
};

struct SplitMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x262];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x12
    static SplitMessageRecord* get(int index) { return (SplitMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a map of dq5ds_floor_list.dat
struct FloorListRecord {
    unsigned short mapNo;                       // 0x00
    unsigned short mapType;                     // 0x02
    char name[1];                               // 0x04  the map's name
};

// DQV: data/leveldata/dq5ds_floor_list.dat
struct FloorListData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x9d4];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x1
    static FloorListRecord* get(int index) { return (FloorListRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a record of dq5ds_encount_special.dat
struct EncountSpecialRecord {
    unsigned char monster;                      // 0x00  TownFurnitureEncount::setupExtend
    unsigned char monster2_[3];                 // 0x01  the group's other monsters
    signed char count_[2];                      // 0x04  how many of each (bits 0-2, 3-5)
};

// DQV: data/leveldata/dq5ds_encount_special.dat
struct EncountSpecialData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xB

    static EncountSpecialRecord* get(int index) { return (EncountSpecialRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a record of dq5ds_encount_data.dat
struct EncountTableRecord {
    unsigned short music_;                      // 0x00  the battle music
    unsigned char monster_[10];                 // 0x02  the groups' monsters
    unsigned char special;                      // 0x0C  a record of dq5ds_encount_special.dat
    unsigned char level_;                       // 0x0D
    signed char flags0e_;                       // 0x0E  bit 0 event type, 1 night special, 2 join, 3 event battle, 6-7 a weight
    signed char flags0f_;                       // 0x0F  bits 0-1, 2-3 weights, 4-6 the count down's rate
    signed char weight_[5];                     // 0x10  two groups' weights each (bits 0-2, 3-5)
    signed char unk_15;                         // 0x15  bits 0-2 the special's weight, 3-6 group 0's count
    signed char count_[5];                      // 0x16  two groups' counts each (bits 0-3, 4-7)
};

// DQV: data/leveldata/dq5ds_encount_data.dat
struct EncountTableData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x46];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9

    static EncountTableRecord* get(int index) { return (EncountTableRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a floor's record
struct FloorParamRecord {
    unsigned char unk_00[9];                    // 0x00
    signed char flags_;                         // 0x09 bits 0-3: the balloon / ship rule (CommonPartyInfo)
};

// DQV: data/leveldata/dq5ds_floor_param.dat
struct FloorParamData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1e];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x1B

    static FloorParamRecord* get(int index) { return (FloorParamRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_apprise_item.dat
// DQV: an item's appraisal messages
struct AppriseItemRecord {
    int message9;                               // 0x00
    int message[8];                             // 0x04
};

struct AppriseItemData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x64];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x4
    static AppriseItemRecord* get(int index) { return (AppriseItemRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a shop list record (dq5ds_shop_data_1-3.dat, the sugoroku one; ShopList.cpp)
struct ShopDataRecord {
    int price;                                  // 0x00  a hotel's price, a church's ChurchType
    unsigned short item;                        // 0x04
};

// DQV: data/leveldata/dq5ds_shop_data_1.dat
struct ShopData1Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x76
    static ShopDataRecord* get(int index) { return (ShopDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_shop_data_2.dat
struct ShopData2Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x77
    static ShopDataRecord* get(int index) { return (ShopDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_shop_data_3.dat
struct ShopData3Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x78
    static ShopDataRecord* get(int index) { return (ShopDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_shop_index_1.dat
struct ShopIndex1Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned char s_storage[0x10];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x0
};

// DQV: data/leveldata/dq5ds_effect_color.dat: colour fades (CommonEffectLocation)
struct EffectColorRecord {
    int rPoint;                                 // 0x00
    int gPoint;                                 // 0x04
    int bPoint;                                 // 0x08
    unsigned short frame;                       // 0x0C  0: the fade's end
    unsigned char id;                           // 0x0E  the fade CommonEffectLocation::start asks for
};

struct EffectColorData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x380];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x72

    static EffectColorRecord* get(int index) { return (EffectColorRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_hukubiki_prize.dat
struct HukubikiPrizeRecord {
    short item_;                                // the prize's item
};

struct HukubikiPrizeData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x8];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x83
    static void unload();

    static HukubikiPrizeRecord* get(int index) { return (HukubikiPrizeRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_encount_layout.dat
// DQV: a record of dq5ds_encount_layout.dat (the encounter tile of a map)
struct EncountLayoutRecord {
    unsigned short mapNo_;                      // 0x00
    unsigned char kind_;                        // 0x02  Encount's unk_00 (1-3)
    unsigned char tileId_;                      // 0x03
};

struct EncountLayoutData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x118];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x16
    static EncountLayoutRecord* get(int index) { return (EncountLayoutRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_shop_index_3.dat
struct ShopIndex3Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xa];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x75
};

// DQV: data/leveldata/dq5ds_shop_Index_2.dat
struct ShopIndex2Data {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xa];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x77
};

// DQV: data/leveldata/dq5ds_sugoroku_data.dat
struct SugorokuData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x2a0];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x96
    static void unload();
};

// DQV: data/leveldata/dq5ds_sugoroku_special.dat
struct SugorokuSpecialData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x40];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x99
    static void unload();
};

// DQV: data/leveldata/dq5ds_sugoroku_chance.dat
struct SugorokuChanceData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x75];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x97
    static void unload();
};

// DQV: data/leveldata/dq5ds_sugoroku_change.dat
struct SugorokuChangeData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xc];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x98
    static void unload();
};

// DQV: data/leveldata/dq5ds_sugoroku_panel.dat
struct SugorokuPanelData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1e];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9B
    static void unload();
};

// DQV: data/leveldata/dq5ds_shop_index_sugoroku.dat
struct ShopIndexSugorokuData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xa];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9D
};

// DQV: data/leveldata/dq5ds_shop_data_sugoroku.dat
struct ShopDataSugorokuData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9C
    static ShopDataRecord* get(int index) { return (ShopDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_battle_map.dat
struct BattleMapData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1c2];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x71
};

// DQV: data/leveldata/dq5ds_map_church.dat
// a church: its map, and when it is there
struct MapChurchRecord {
    int x_;                                     // 0x00  the restart place (DqvGameStart)
    int y_;                                     // 0x04
    int z_;                                     // 0x08
    short dir_;                                 // 0x0C
    unsigned short flag_;                       // 0x0E  set in DqvStageFlags after a wipe-out (ov001)
    unsigned short setFlag_;                    // 0x10  data_020d432c's flag set when a wipe-out restarts here
    unsigned short checkFlag_;                  // 0x12  data_020d432c's flag that makes this the restart church (0: none)
    unsigned short mapNo_;                      // 0x14
    unsigned char vehicle_;                     // 0x16  a VehiclesData record (after a wipe-out)
    unsigned char vehicle2_;                    // 0x17  the same when data_020d4718.unk_04 is 2
    signed char flags_;                         // 0x18  bit 0 a sister, bit 1 a church save only, bits 2-4 a night church follows, bits 5-7 the chapter (0 any)
    int isSaveOnly() { return (signed char)((flags_ & 2) >> 1); }
    int getTime() { return (signed char)((flags_ & 0x1c) >> 2); }
    int getChapter() { return (signed char)((flags_ & 0xe0) >> 5); }
};

struct MapChurchData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xf5];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x13
    static void unload();

    static MapChurchRecord* get(int index) { return (MapChurchRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a monster's action animation (DQIV: param::MonsterAnim)
struct MonsterAnimRecord {
    int scale;                                  // 0x00
    unsigned short monster;                     // 0x04  0: any
    unsigned short action;                      // 0x06
    unsigned short sound;                       // 0x08
    unsigned short hitframe;                    // 0x0A  frames from the effect to the hit
    unsigned short wait;                        // 0x0C  the camera animation's
    unsigned short effect;                      // 0x0E  0xD9: none
    unsigned short camera;                      // 0x10
    unsigned short camera2;                     // 0x12
    unsigned char anim;                         // 0x14
    unsigned char animfile;                     // 0x15
    unsigned char startframe;                   // 0x16  frames before the effect
    signed char display;                        // 0x17  bits 0-3: the monster's null point
};

// DQV: data/leveldata/dq5ds_monster_anim.dat
struct MonsterAnimData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x3c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x14
    static void unload();

    static MonsterAnimRecord* get(int index) { return (MonsterAnimRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a vehicle's place on the world map
struct VehiclesRecord {
    int x_;                                     // 0x00
    int y_;                                     // 0x04
    unsigned short symbol_;                     // 0x08  the world map symbol Rura lands at (DqvGameStart)
    unsigned short mapNo_;                      // 0x0A  the town
    signed char unk_0c;                         // 0x0C
    signed char flags_;                         // 0x0D  bits 0-2: the world maps (chapters) it is on

    signed char isWorld1() { return flags_ & 1; }
    signed char isWorld2() { return (flags_ & 2) >> 1; }
    signed char isWorld3() { return (flags_ & 4) >> 2; }
};

// DQV: data/leveldata/dq5ds_vehicles.dat
struct VehiclesData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x7c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x1A
    static void unload();
    static VehiclesRecord* get(int index) { return (VehiclesRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a status kind's record
struct ActionTypeRecord {
    unsigned char turn;                         // 0x00 the turns it lasts
    unsigned char unk_01;                       // 0x01
    unsigned char pattern;                      // 0x02 how many turns are added (StatusChangeOne::addTurn)
    signed char flags3;                         // 0x03 bit 1: counts at the start of a turn, 2: at its end,
                                                //      3: at the round's end, 6: not under Astoron, 7: not paralysed
    signed char flags4;                         // 0x04 bits 1-4: ends sleep, rest, confusion, the charge
};

// a bit of a record's flags (as UseItem's JOB_BIT)
#define TYPE_BIT(flags, n) ((char)(((flags) & (1 << (n))) >> (n)))

// DQV: data/leveldata/dq5ds_action_type.dat
struct ActionTypeData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x66];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x8

    static ActionTypeRecord* get(int index) { return (ActionTypeRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a status kind's messages, for an action or any
struct EffectMessageRecord {
    int exec;                                   // 0x00
    int result;                                 // 0x04
    int resultPlayer;                           // 0x08
    int resultMonster;                          // 0x0C
    int againEnable;                            // 0x10
    int againDisable;                           // 0x14
    int release;                                // 0x18
    unsigned short actionIndex;                 // 0x1C 0: the kind's own
    unsigned char status;                       // 0x1E the kind
};

// DQV: data/leveldata/dq5ds_effect_message.dat
struct EffectMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1c8];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x18

    static EffectMessageRecord* get(int index) { return (EffectMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_slot_drum.dat
struct SlotDrumData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xa0];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xAB
};

// a slot_drum record: one position of a reel set, the image on each reel
struct SlotDrumRecord {
    unsigned char image4_;                      // 0x00  the fifth reel's
    unsigned char type_;                        // 0x01  the reel set + 1
    unsigned char image0_;                      // 0x02
    unsigned char image1_;                      // 0x03
    unsigned char image2_;                      // 0x04
    unsigned char image3_;                      // 0x05
};

// DQV: data/leveldata/dq5ds_field_symbol.dat: the places on the parchment map
struct FieldSymbolRecord {
    int message;                                // 0x00  a sign's text (FieldSymbolManager)
    unsigned short uid;                         // 0x04  the world map symbol's uid
    unsigned char unk_06[2];
    unsigned char dispY;                        // 0x08
    unsigned char dispX;                        // 0x09
    unsigned char kind;                         // 0x0A  9: a sign (FieldSymbolManager)
    signed char flags;                          // 0x0B  bits 0-1 the world, 2-5 the symbol (0: none)

    signed char getWorld() { return flags & 3; }
    signed char getSymbol() { return (flags & 0x3c) >> 2; }
    int getDispX() { return dispX; }
    int getDispY() { return dispY; }
};

struct FieldSymbolData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x11d];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xD

    static FieldSymbolRecord* get(int index) { return (FieldSymbolRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_stadium_card.dat: the arena's line-ups
struct StadiumCardRecord {
    unsigned short monster_[4];                 // 0x00  0: none
    unsigned char unk_08[2];
    unsigned char result_[4];                   // 0x0A  the odds of monsters 3, 0, 1, 2
    unsigned char level_;                       // 0x0E  the party level the next card needs
};

struct StadiumCardData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xcc];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xAC

    static StadiumCardRecord* get(int index) { return (StadiumCardRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
    static int getOdds(int index, int i) { return get(index)->result_[i]; }
};

// DQV: data/leveldata/dq5ds_timezone.dat: the world day's time zones, in order
struct TimezoneRecord {
    unsigned short end;                         // 0x00  the zone's last world time
    signed char flags;                          // 0x02  bits 0-1 ?, 2-4 the TIME_ZONE
    signed char colors;                         // 0x03  the ClutCodeData records it fades from (0-3) and to (4-7)

    signed char getZone() { return (flags & 0x1c) >> 2; }
    signed char getUnk() { return flags & 3; }
    signed char getPrevColor() { return colors & 0xf; }
    signed char getNextColor() { return (colors & 0xf0) >> 4; }
};

struct TimezoneData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x8];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x17

    static TimezoneRecord* get(int index) { return (TimezoneRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_poker_message.dat
struct PokerMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x20];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x84
};

// DQV: data/leveldata/dq5ds_slot_message.dat
struct SlotMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x85
};

// DQV: data/leveldata/dq5ds_stadium_message.dat
struct StadiumMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x86
};

// DQV: data/leveldata/dq5ds_clut_code.dat: the world map's colours
struct ClutCodeRecord {
    int bPoint;                                 // 0x00
    int rPoint;                                 // 0x04
    int gPoint;                                 // 0x08
};

struct ClutCodeData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x30];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x6

    static ClutCodeRecord* get(int index) { return (ClutCodeRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_meisanhin_data.dat: the specialty goods
struct MeisanhinRecord {
    int unk_00;
    int unk_04;
    int message_;                               // 0x08  not collected yet
    int collectedMessage_;                      // 0x0C
    int message10_;                             // 0x10  the requests' answers (ov019 0x0217D8D8)
    int message14_;                             // 0x14
    int message18_;                             // 0x18
    unsigned short item_;                       // 0x1C  the specialty
    unsigned char unk_1e;
    unsigned char score_;                       // 0x1F  the museum's points (DqvMuseum)
    unsigned char be_;                          // 0x20
    unsigned char fu_;                          // 0x21
    unsigned char fe_;                          // 0x22
    signed char flags_;                         // 0x23  bits 2-3: the place it suits, 4-6: the points of a second one
    signed char flags24_;                       // 0x24  bits 0-3: the points of the first one
    unsigned char unk_25[3];

    char getFlagsBit0() { return flags_ & 1; }         // bit 0, 1: a specialty of list 0 (MaterielMenuDraw)
    char getFlagsBit1() { return (flags_ & 2) >> 1; }  // bit 1: of list 1
};

struct MeisanhinData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x15e];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xE6
    static void unload();

    static MeisanhinRecord* get(int index) { return (MeisanhinRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_surechigai_data.dat
struct SurechigaiRecord {
    unsigned short unk_00;                      // 0x00  the envoy's picture
    unsigned short item_;                       // 0x02  the goods it needs collected (kind 1 or 2)
    unsigned char unk_04;
    signed char flags_;                         // 0x05  bits 0-1: the kind (0 always), 2-4: the museum level
};

struct SurechigaiData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x80];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xE7
    static void unload();

    static SurechigaiRecord* get(int index) { return (SurechigaiRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
    static int getModel(int index) { return get(index)->unk_00; }     // what the menus draw for the object
};

// DQV: data/leveldata/dq5ds_sugoroku_drop.dat
struct SugorokuDropData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x2c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x9E
    static void unload();
};

// DQV: a town map's camera (DQIV: param::MapCamera)
struct MapCameraRecord {
    int distance;                               // 0x00
    int angleX;                                 // 0x04
    int angleY;                                 // 0x08
    int angleZ;                                 // 0x0C
    int targetX;                                // 0x10
    int targetY;                                // 0x14
    int targetZ;                                // 0x18
    unsigned short mapType;                     // 0x1C  DQV: CharaData::getMapCameraRecordByType
    unsigned short flag;                        // 0x1E  the game flag that turns it off (0: none)
    unsigned short mapNo;                       // 0x20
    char file[16];                              // 0x22  data/2d/map/<file>.tex (its length is a guess)
};

// DQV: data/leveldata/dq5ds_map_camera.dat
struct MapCameraData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x104];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x12
    static void unload();

    static MapCameraRecord* get(int index) { return (MapCameraRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_back_color.dat: the background gradient (DQIV's
// FloorBackColor without its first byte)
struct BackColorRecord {
    union {
        struct {
            unsigned char topUpLeftR;
            unsigned char topUpLeftG;
            unsigned char topUpLeftB;
            unsigned char topUpRightR;
            unsigned char topUpRightG;
            unsigned char topUpRightB;
            unsigned char topDownLeftR;
            unsigned char topDownLeftG;
            unsigned char topDownLeftB;
            unsigned char topDownRightR;
            unsigned char topDownRightG;
            unsigned char topDownRightB;
            unsigned char bottomUpLeftR;
            unsigned char bottomUpLeftG;
            unsigned char bottomUpLeftB;
            unsigned char bottomUpRightR;
            unsigned char bottomUpRightG;
            unsigned char bottomUpRightB;
            unsigned char bottomDownLeftR;
            unsigned char bottomDownLeftG;
            unsigned char bottomDownLeftB;
            unsigned char bottomDownRightR;
            unsigned char bottomDownRightG;
            unsigned char bottomDownRightB;
        };
        char color[24];                         // as the scripts blend them
    };
};

struct BackColorData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xb4];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xE
    static void unload();

    static BackColorRecord* get(int index) { return (BackColorRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_fog_data.dat: the town fog (two sides, as DQIV's FloorFog)
struct FogRecord {
    int side01_rate;                            // 0x00
    int side00_rate;                            // 0x04
    unsigned short side00_offset;               // 0x08
    unsigned short side01_offset;               // 0x0A
    unsigned char side00_R;                     // 0x0C
    unsigned char side01_R;                     // 0x0D
    unsigned char side00_G;                     // 0x0E
    unsigned char side01_G;                     // 0x0F
    unsigned char side00_B;                     // 0x10
    unsigned char side01_B;                     // 0x11
};

struct FogData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xf];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xF
    static void unload();

    static FogRecord* get(int index) { return (FogRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_color_correct.dat: a town's colours by time of day
// (g_Stage.unk_dqv_a0 + the time zone)
struct ColorCorrectRecord {
    unsigned short mapNo;                       // 0x00
    unsigned char backcolor;                    // 0x02  BackColorData
    char byte_1;                                // 0x03  bits 2-4: FogData (0: no fog)
    char byte_2;                                // 0x04  bits 0-3: ClutCodeData
};

struct ColorCorrectData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x100];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7
    static void unload();

    static ColorCorrectRecord* get(int index) { return (ColorCorrectRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a rail point of the minecart rails (action 19)
struct TruckRailRecord {
    short mapNo_;                               // 0x00  the map an end leads to
    unsigned short map_;                        // 0x02  the map it is on
    unsigned short link_;                       // 0x04  0: the next record, 999: none at the first
    unsigned short link2_;                      // 0x06
    unsigned short uid_;                        // 0x08
    unsigned short next_;                       // 0x0A  0 with link2_: uid_ - 1
    short exit_;                                // 0x0C
    unsigned char type_;                        // 0x0E  1-8: the point's flag
};

// DQV: data/leveldata/dq5ds_truck_rail.dat
struct TruckRailData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xDD
    static void unload();
    static TruckRailRecord* get(int index) { return (TruckRailRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a searchable map object (DQIV: param::CommonList without monster and uidReplace);
// a map's records follow each other from g_Stage.unk_dqv_a8, the first holds their count
struct FurnitureRecord {
    unsigned int message;                       // 0x00
    unsigned short uid;                         // 0x04
    unsigned short item;                        // 0x06
    unsigned short gold;                        // 0x08
    unsigned short encount;                     // 0x0A  a record of dq5ds_encount_data.dat
    unsigned short openIndex;                   // 0x0C
    unsigned short flagIndex;                   // 0x0E
    unsigned char type;                         // 0x10  a record of dq5ds_furniture_param.dat
    unsigned char furnIndex;                    // 0x11
    unsigned char ListSize;                     // 0x12
    char byte_1;                                // 0x13  bit 0; bits 1-4: the slot machine
};

// DQV: data/leveldata/dq5ds_furniture_data.dat
struct FurnitureData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x32];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xB5
    static void unload();

    static FurnitureRecord* get(int index) { return (FurnitureRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

namespace param {
    struct CommonParam;
}

// DQV: data/leveldata/dq5ds_furniture_param.dat (records are param::CommonParam)
struct FurnitureParamData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1c2];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xB6
    static void unload();

    static param::CommonParam* get(int index) { return (param::CommonParam*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: a message of the mirror (TownFurnitureManager::mirrorTalk)
struct MirrorMessageRecord {
    unsigned int message;                       // 0x00
    unsigned char leader;                       // 0x04  whose (getLeaderIndex)
    char byte_5;                                // 0x05  bits 0-2: the story parts; 3-4, 5-6: its sounds
    char byte_6;                                // 0x06  bits 0-1, 2-3: its sounds
};

// DQV: data/leveldata/dq5ds_mirror_message.dat
struct MirrorMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x14];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x14
    static void unload();

    static MirrorMessageRecord* get(int index) { return (MirrorMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_booby_trap.dat
// DQV: a record of dq5ds_booby_trap.dat (ov001's DqvTownUnk0212d9d8)
struct BoobyTrapRecord {
    unsigned short surface;                     // 0x00  the floor polygon
    unsigned short uidLeft;                     // 0x02  the map object rocks fall from to -x
    unsigned short uidRight;                    // 0x04  to +x
};

struct BoobyTrapData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x3c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0xDC
    static void unload();
    static BoobyTrapRecord* get(int index) { return (BoobyTrapRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_church_message.dat
// DQV: data/leveldata/dq5ds_jisan_message.dat, the monster keeper's messages (ov032)
struct JisanMessageRecord {
    int message_;
};

struct JisanMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x96];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7D
    static void unload();

    static JisanMessageRecord* get(int index) { return (JisanMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// a prize of the medal king (record 0: none)
struct MedalPrizeRecord {
    unsigned short item;                        // 0x00
    unsigned char price;                        // 0x02  medals
};

// DQV: data/leveldata/dq5ds_medal_prize.dat, the medal king's prizes
struct MedalPrizeData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x7];         // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x87
    static void unload();

    static MedalPrizeRecord* get(int index) { return (MedalPrizeRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// a message of the medal king
struct MedalMessageRecord {
    int message;                                // 0x00
    signed char flags;                          // 0x04  bit 0: a talk window (else a menu one)
};

// DQV: data/leveldata/dq5ds_medal_message.dat, the medal king's messages
struct MedalMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x2a];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7A
    static void unload();

    static MedalMessageRecord* get(int index) { return (MedalMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// a shop message, one for each kind of shop
struct ShopMessageRecord {
    int shop4;                                  // 0x00
    int shop2;                                  // 0x04
    int shop3;                                  // 0x08
    int shop33;                                 // 0x0C
};

// DQV: data/leveldata/dq5ds_shop_message.dat, the shops' messages
struct ShopMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0xc3];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x0
    static void unload();

    static ShopMessageRecord* get(int index) { return (ShopMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// a message of the gift exchange
struct GiftMessageRecord {
    int message;                                // 0x00
};

// DQV: data/leveldata/dq5ds_gift_message.dat, the gift exchange's messages
struct GiftMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x2e];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x81
    static void unload();

    static GiftMessageRecord* get(int index) { return (GiftMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// a church message for a priest and for a sister
struct ChurchMessageRecord {
    int priest_;
    int sister_;
    signed char flags_;                         // 0x08  bit 0: it has a voice (ov001's church trigger)
};

struct ChurchMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x84];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7B
    static void unload();

    static ChurchMessageRecord* get(int index) { return (ChurchMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_bank_message.dat
struct BankMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x2e];        // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x82
    static void unload();

    // the record's message (0: none)
    static int getMessage(int index) { return *(int*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_inn_message.dat: a message for each kind of inn
struct InnMessageRecord {
    int message_[3];                            // by the inn menu's unk_1c
};

struct InnMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x20];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7F
    static void unload();

    static InnMessageRecord* get(int index) { return (InnMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};


// DQV: data/leveldata/dq5ds_hukubiki_message.dat
struct HukubikiMessageRecord {
    int message_;
};

struct HukubikiMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x3c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x7C
    static void unload();

    static HukubikiMessageRecord* get(int index) { return (HukubikiMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_luida_message.dat (Luida's place)
struct LuidaMessageRecord {
    int message_;
};

struct LuidaMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x3c];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0
    static void unload();

    static LuidaMessageRecord* get(int index) { return (LuidaMessageRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_coin_message.dat (the casino's coin counter)
struct CoinMessageData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static unsigned int s_storage[0x1a];       // the records (no heap buffer)
    static const char* s_file;

    static void load();                         // which archive: data_020d3d40's entry 0x80
    static void unload();

    // the record's message (0: none)
    static int getMessage(int index) { return *(int*)s_table.get(index, s_buffer, s_file, s_arg); }
};



struct ItemList {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;                  // "data/leveldata/dq5ds_item_list.dat"
    static unsigned int s_storage[0xb58];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0x11

    static ItemListRecord* get(int index) { return (ItemListRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: the monsters' data, one record per monster (BattleResult reads it)
struct MonsterDataRecord {
    unsigned short no;                          // 0x00  (the monster book reads it)
    unsigned short hp;                          // 0x02
    unsigned short mp;                          // 0x04  0xFF: endless (1000)
    unsigned short strength;                    // 0x06
    unsigned short protection;                  // 0x08
    unsigned short gold;                        // 0x0A
    unsigned short exp;                         // 0x0C
    unsigned short action[6];                   // 0x0E  its actions (HaveBattleStatus picks one)
    short item;                                 // 0x1A  the item it drops
    unsigned short animStart;                   // 0x1C  its first record in MonsterAnimData
    unsigned char unk1e;
    unsigned char agility;                      // 0x1F
    unsigned char unk20;                        // 0x20  not 0: it may join the party after the battle
    unsigned char animation;                    // 0x21  the action animation outside the patterns
    unsigned char actionAnimation[6];           // 0x22  each action's animation
    signed char flags28;                        // 0x28  bit 0: in the back row (BattleMonsterArray), 1-6: the groups it acts with, 7: cross-fire
    signed char flags29;                        // 0x29  bits 0-1 brains, 2-3 actions a turn, 6-7 dodging
    signed char resist[8];                      // 0x2A  ActionDefence's values, 2 bits each
    signed char unk32;                          // 0x32  bits 0-3: the drop rate (MonsterStatus::getDropItem)
};

struct MonsterLevelData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;
    static unsigned int s_storage[0xc7e];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0x15

    static MonsterDataRecord* get(int index) { return (MonsterDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: the monster book's entries (record 0: none), their monster numbers
struct BookDataRecord {
    unsigned short monsterNo;                   // 0x00
    unsigned char unk02;                        // 0x02
};

struct BookData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;
    static unsigned int s_storage[0xc];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0xD2

    static BookDataRecord* get(int index) { return (BookDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_action.dat, one record per action (spells, skills)
struct ActionDataRecord {
    unsigned int actionMes;                     // 0x00  BaseActionMessage's (DQIV's ActionParam names)
    unsigned int playerSuccessMes;              // 0x04
    unsigned int monsterSuccessMes;             // 0x08
    unsigned int playerFailedMes;               // 0x0C
    unsigned int monsterFailedMes;              // 0x10
    unsigned int unk_14;                        // 0x14  BaseActionMessage::unkfunc_dqv_0203b9ec
    unsigned int menuMes;                       // 0x18  UseAction's getMenuMessage
    unsigned short unk_1c;                      // 0x1C
    unsigned short unk_1e;                      // 0x1E  0: a player's action has its sound (unk_2c)
    unsigned short unk_20;                      // 0x20  0: a monster's action has its sound (unk_2c)
    unsigned short unk_22;                      // 0x22
    unsigned short playerMin;                   // 0x24  UseAction's effect values
    unsigned short playerMax;                   // 0x26
    unsigned short monsterMin;                  // 0x28
    unsigned short monsterMax;                  // 0x2A
    unsigned short unk_2c;                      // 0x2C  a sound effect at a target (0: none)
    unsigned short unk_2e;                      // 0x2E  a sound effect of the action (0: none)
    unsigned char type;                         // 0x30  UseAction's getActionType
    unsigned char defenceKind;                  // 0x31  ActionDefence's kind
    unsigned char useMP;                        // 0x32  UseAction's getUseMp
    unsigned char fool;                         // 0x33  the target check of a brainless actor (DQIV's ActionParam fool)
    unsigned char human;                        // 0x34  of brains 1 (human)
    unsigned char god;                          // 0x35  of brains 2 (god)
    unsigned char canceltype;                   // 0x36  UseAction's getDamageType
    unsigned char unk37;                        // 0x37  UseAction's func_02021b9c
    signed char unk_38;                         // 0x38  UseAction's flags
    signed char unk_39;                         // 0x39
    signed char unk_3a;                         // 0x3A
    signed char unk_3b;                         // 0x3B  bit 3: usable in the arena
    signed char defence;                        // 0x3C  bits 0-2: a player's value, 3-5: the type
    signed char unk_3d;                         // 0x3D  UseAction's getUseType/getUseArea
    signed char unk_3e;                         // 0x3E  UseAction's getAIType
    // DQV: bit 1 of 0x3B, not on a fallen target (DqvActionCheck.cpp)
    int isNotOnDead() { return (signed char)((unk_3b & 2) >> 1); }
    // DQV: bit 3 of 0x39, a Mahokite on the target takes the action's MP (DqvActionCheck.cpp)
    int isMahokiteTarget() { return (signed char)((unk_39 & 8) >> 3); }
};

struct ActionData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;                  // "data/leveldata/dq5ds_action.dat"
    static unsigned int s_storage[0x1f40];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0x2

    static ActionDataRecord* get(int index) { return (ActionDataRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};

// DQV: data/leveldata/dq5ds_character_init.dat, one record per character
// (HaveBattleStatus: a player who fights as a monster)
struct CharacterInitRecord {
    int exp_;                                   // 0x00  the starting record (MemberStore::setup)
    unsigned short unk_04;                      // 0x04  a monster's name text (copies add to it), 0: the character's own
    unsigned short unk_06;
    unsigned short strength_;                   // 0x08
    unsigned short agility_;                    // 0x0A
    unsigned short protection_;                 // 0x0C
    unsigned short wisdom_;                     // 0x0E
    unsigned short luck_;                       // 0x10
    unsigned short hp_;                         // 0x12
    unsigned short mp_;                         // 0x14
    unsigned short unk_16;
    unsigned short item_[4];                    // 0x18
    unsigned short battleAction_[3];            // 0x20
    unsigned short unk_26;
    unsigned short usuallyAction_[3];           // 0x28
    unsigned short unk_2e;
    unsigned short unk_30;                      // 0x30  HaveStatus 0x04 (MemberStore)
    unsigned short unk_32;                      // 0x32  HaveStatus 0x0E
    unsigned short unk_34;                      // 0x34  HaveStatus 0x10
    unsigned short monsterID;                   // 0x36  the monster this character fights as, 0: none
    unsigned short unk_38;                      // 0x38  0xDE: a slime (the slime race takes it)
    unsigned short battleAction2_[5];           // 0x3A
    unsigned short usuallyAction2_[5];          // 0x44
    unsigned char unk_4e;                       // 0x4E  HaveStatus 0x1C
    unsigned char unk_4f;                       // 0x4F  HaveStatus 0x12
    unsigned char levelMax_;                    // 0x50  the church says so at this level
    unsigned char level_;                       // 0x51  the starting level
    unsigned char unk_52;                       // 0x52  the mirror's messages for this leader (TownFurnitureManager)
    unsigned char unk_53;
    signed char unk_54;                         // 0x54  flags
    // DQV: bits 1-2 of 0x54, how a fallen member gets up after a wipe-out
    // (BasePartyStatus): 0 the hero only (on data_020d4718's unk_04 1), 1 with 1 HP, 2 fully
    int getRevival() { return (signed char)((unk_54 & 6) >> 1); }
    // DQV: bits 3-5 of 0x54, the character's type (1-5; MemberStore)
    int getType() { return (signed char)((unk_54 & 0x38) >> 3); }
};

struct CharacterInitData {
    static void* s_buffer;
    static int s_arg;
    static LevelDataTable s_table;
    static const char* s_file;                  // "data/leveldata/dq5ds_character_init.dat"
    static unsigned int s_storage[0x7d2];       // the records (no heap buffer)
    static void load();                         // which archive: data_020d3d40's entry 0x5

    static CharacterInitRecord* get(int index) { return (CharacterInitRecord*)s_table.get(index, s_buffer, s_file, s_arg); }
};
