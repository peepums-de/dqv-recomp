#pragma once
#include <globaldefs.h>
#include "main/data/LevelData.hpp"

// a 0xCC-byte name record: the surechigai envoys (DQIV's EnvoyManager:
// myEnvoy_, then envoy_[24]); src/main/cmn/DqvNameRecord.cpp
struct DqvNameRecord {
    int enable_;                                // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    unsigned char unk_0c;                       // 0x0C
    unsigned char unk_0d;                       // 0x0D
    unsigned char name_[0x1c];                  // 0x0E
    unsigned char heroName_[0x1a];              // 0x2A
    unsigned char comment_[0x88];               // 0x44  (the wireless exchange converts it like the name)

    DqvNameRecord();
    ~DqvNameRecord();
    void clear();
    void setName(const char* str);
    void setTitle(const char* str);
    void setText(const char* str);
};
typedef DqvNameRecord DqvEnvoy;

// DQV: an envoy record as it comes over the wireless exchange (no constructor)
struct DqvEnvoyData {
    int enable_;                                // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    unsigned char unk_0c;                       // 0x0C
    unsigned char unk_0d;                       // 0x0D
    unsigned char name_[0x1c];                  // 0x0E
    unsigned char heroName_[0x1a];              // 0x2A
    unsigned char comment_[0x88];               // 0x44
};

// DQV: the towns' specialties (data_020f2490 is data_020f0ed8's town_, the
// first 26 of them; config/eur/aliases.txt)
struct DqvUnk020f2490 {
    struct Entry {
        unsigned short unk_00;                  // 0x00  the town's map (0x27C: your own envoy's place)
        unsigned short unk_02;                  // 0x02  its map object
        unsigned short unk_04;                  // 0x04  the town's specialty (an item)
        unsigned short unk_06;
        MeisanhinRecord record_;                // 0x08  the specialty's record

        void unkfunc_dqv_02042098(unsigned short item);  // the town's specialty is now this item
        char getUnk2b() { return (record_.flags_ & 0xc) >> 2; } // compared with 1-3 by the place (ov019 TownMenuItemSelectItem)
    };
    Entry entry_[26];

    Entry* getEntry(int i) { return &entry_[i]; }
};
extern DqvUnk020f2490 data_020f2490;

// DQV: the surechigai envoys and the museum (src/main/global/DqvMuseum.cpp,
// main 0x020422E0-0x02042B88); data_020f2dd8 is this + 0x1F00 (aliases.txt)
struct DqvMuseum020f0ed8 {
    DqvEnvoy myEnvoy_;                          // 0x0000
    DqvEnvoy envoy_[24];                        // 0x00CC
    DqvEnvoy savedEnvoy_;                       // 0x13EC  myEnvoy_ kept while it is changed
    int unk_14b8[0x40];                         // 0x14B8  by SurechigaiData record (index - 1): 1 when shown
    DqvUnk020f2490::Entry town_[51];            // 0x15B8
    int level_;                                 // 0x1F48  the museum's level (1-5, 0: not counted yet)
    int score_;                                 // 0x1F4C
    int fe_;                                    // 0x1F50
    int fu_;                                    // 0x1F54
    int be_;                                    // 0x1F58
    int pe_;                                    // 0x1F5C
    int unk_1f60;                               // 0x1F60
    DqvEnvoyData received_;                     // 0x1F64  the envoy last received

    DqvMuseum020f0ed8();
    ~DqvMuseum020f0ed8();
    void initialize();
    int findEnvoy(int id);                      // the envoy with this id, -1: none
    int findSpecialty(int item);                // the first 26 towns' (-1: none)
    void unkfunc_dqv_0204265c();                // the envoys' pictures into town_[26-50]
    MeisanhinRecord* getSpecialty(int item);    // record 0 when none has it
    void unkfunc_dqv_02042774();                // the museum's points and level
    void unkfunc_dqv_02042990(DqvEnvoyData* data, int value);    // an envoy received
    void unkfunc_dqv_02042adc();                // the pictures the level shows

    DqvEnvoy* getEnvoy(int index) { return &envoy_[index]; }
    DqvUnk020f2490::Entry* getTown(int index) { return &town_[index]; }

    int unkfunc_dqv_02042928();                 // 0, 1 or 2: which of Fe, Fu, Be is marked
    int unkfunc_dqv_02042640();                 // the level
    void unkfunc_dqv_020426d4();                // after a save is loaded
    int unkfunc_dqv_020425f0(int mapUid);       // the town's index in data_020f2490
    void unkfunc_dqv_02042568();                // after the envoy's greeting was set
    int unkfunc_dqv_020424b4();                 // 0 when no envoy has come
    int unkfunc_dqv_020424d0();                 // -1 when the envoy is not set up
    void unkfunc_dqv_020424f0();                // before the envoy's object is chosen
    void unkfunc_dqv_020425e0();                // after the envoy was sent out
    void unkfunc_dqv_020423b8(int index);       // sends a visiting envoy away
    int unkfunc_dqv_0204295c(int a, int value); // (the town's commands: 0x381F and an envoy's picture)
    int unkfunc_dqv_02042a38(int a);            // the town's museum checks read these three
    int unkfunc_dqv_02042a64(int a, int b);
    int unkfunc_dqv_02042a90(int a);
    void unkfunc_dqv_020426e4();                // the towns' specialties from the specialty table (0x020426E4)
};
extern DqvMuseum020f0ed8 data_020f0ed8;
