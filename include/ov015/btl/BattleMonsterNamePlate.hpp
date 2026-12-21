#pragma once
#include "globaldefs.h"

// name plates of the monster groups shown above the battle menu (DQV: 0x70 bytes)
struct BattleMonsterNamePlate {
    static const short BASE_LINE = 74;
    static const short PLATE_SIZE = 20;
    static const short BLANK_SIZE = 8;
    static const short MAX_STRING_SIZE = 256;
    static const short MAX_DISPLAY_SIZE_X = 256;
    static const short MAX_DISPLAY_SIZE_Y = 128;
    static const short PLATE_LENG = 4;
    static const short CURSOR_BLANK = 8;
    static const int MonsterGroupMax = 4;

    // DQV's layout (0x18 bytes; DQIV's was 0x10)
    struct Monster_DATA {
        signed char monster;                    // 0x00 DQV: the monster's index in g_monster
        int name;                               // 0x04
        short num;                              // 0x08
        short drawID;                           // 0x0A
        short group;                            // 0x0C
        short center;                           // 0x0E
        short leng;                             // 0x10
        short height;                           // 0x12
        int upper;                              // 0x14 DQV: the monster record's flag (0x28 bit 0): the plate goes at rect[4]
    };

    int addCount_;                              // 0x00
    Monster_DATA monsterData_[MonsterGroupMax]; // 0x04
    short sortList_[MonsterGroupMax];           // 0x64
    int mixed_;                                 // 0x6C DQV: plates with and without upper both shown

    static BattleMonsterNamePlate& getSingleton();
    void init();
    void setMonster();
    int seekMonster(int group);
    Monster_DATA* getMonsterData(int no);       // DQV: not called
    void setMonsterParameter(int group, int monsterCount);
    short getGroupCenter(int group);
    void maxPriority(int group);
    void alignHeight();                         // DQV (the name is ours)
    void sortPosition();
    void makeSortList();
    bool changeHeight(Monster_DATA& m_from, Monster_DATA& m_to);
    void raisePlate(Monster_DATA& monster);     // DQV (the name is ours)
    void adjustPlateCenter(Monster_DATA& monster, bool pumpUp);
    short adjustPosition(short height, int upper);  // DQV: takes the height, rounds up for upper
};

extern BattleMonsterNamePlate gBattleMonsterNamePlate;
