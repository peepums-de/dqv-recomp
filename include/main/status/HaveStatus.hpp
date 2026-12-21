#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/BaseStatus.hpp"
#include "main/status/ExcelParam.hpp" 

struct LevelEntry;

namespace status{
    // DQV's layout (setupPlayer); 0x38 bytes as in DQIV
    struct HaveStatus {
        unsigned short playerIndex_;            // 0x00
        unsigned short charaIndex_;             // 0x02
        unsigned short iconIndex_;              // 0x04
        unsigned short unk_06;                  // 0x06
        int exp_;                               // 0x08
        unsigned short gold_;                   // 0x0C
        unsigned short unk_0e;                  // 0x0E
        unsigned short unk_10;                  // 0x10  0x114, 0x115: unkfunc_dqv_0200d5f8
        unsigned char unk_12;                   // 0x12
        unsigned char level_;                   // 0x13
        unsigned char levelMax_;                // 0x14
        signed char type_;                      // 0x15  1-5 the record's, 6 a monster
        signed char unk_16;                     // 0x16
        signed char unk_17;                     // 0x17
        signed char unk_18;                     // 0x18
        signed char unk_19;                     // 0x19
        signed char unk_1a;                     // 0x1A
        unsigned char unk_1b;                   // 0x1B
        int unk_1c;                             // 0x1C
        unsigned char battleCommand_;           // 0x20 the battle tactics (CommandType)
        unsigned char unk_21;                   // 0x21
        status::BaseStatus baseStatus_;         // 0x24  its exp_: the next level's
        static int unk_flag_;                   // DQV: never set in main; hero: other icon and 0x12
        static status::BaseStatus diffStatus_;
        HaveStatus();
        ~HaveStatus();
        void setup(unsigned short playerIndex, int isPlayer);
        void setupPlayer(unsigned short index);
        void setupMonster(unsigned short index, bool flag);
        void store();                           // DQV: back into the member's record (not a monster)
        void storeRecord();
        void setupMonsterReward();              // DQV: EXP and gold from the monster data
        // DQV: types 1, 2 and 5 grow (a bit test). The name is ours.
        bool isGrowType() {
            int can = 0;
            unsigned char t = (unsigned char)type_ + 0xff;
            if (t <= 4 && (0x13 & (1 << t))) {
                can = 1;
            }
            return can;
        }
        bool isLevelup();
        void debugLevelup(int level);           // DQV: straight to that level's table values
        void levelup(int flag);
        unsigned int levelupAdd(unsigned short value);
        unsigned short levelupAjust(unsigned short value, unsigned short diff, unsigned short normal);
        unsigned short levelupAjust2(unsigned short value, unsigned short diff, unsigned short normal);  // DQV: strength and HP
        void setIconIndex(int icon);
        unsigned short getIconIndex();
        unsigned char getUnk12();
        void addExp(int exp);
        void setExp(int exp);
        int getLevelupExp();
        int unkfunc_dqv_0200d5f8();
        void addStrength(char str);
        unsigned char getAgility();
        void AddAgility(char agi);
        void addProtection(char prot);
        unsigned char getWisdom();
        void addWisdom(char wisd);
        void addLuck(short luck);               // DQV
        unsigned char getLuck();
        void setHp(unsigned short hp);
        unsigned short getHp();
        void setHpMax(unsigned short hp);
        unsigned short getHpMax();
        void addHpMax(char hp);
        void setMp(unsigned short mp);
        unsigned short getMp();
        void setMpMax(unsigned short mp);
        unsigned short getMpMax();
        void addMpMax(char mp);
        unsigned short getProtection();
        void addHp(int hp);
        void addMp(int mp);
        static ::LevelEntry* getLevelupInfo(int chara, int level);  // DQV: by character and level
        static status::BaseStatus* getDiffStatus();
    };
}

#pragma push
#pragma thumb on
inline status::BaseStatus* status::HaveStatus::getDiffStatus() { return &diffStatus_; }
#pragma pop

// DQV: a character's level table entry (0x24 bytes)
struct LevelEntry {
    int exp;                        // 0x00
    unsigned short strength;        // 0x04
    unsigned short agility;         // 0x06
    unsigned short wisdom;          // 0x08
    unsigned short luck;            // 0x0A
    unsigned short hpMax;           // 0x0C
    unsigned short mpMax;           // 0x0E
    unsigned short battleAction[4];  // 0x10  DQV: the actions learned at this level (HaveAction::levelup)
    unsigned short usuallyAction[4]; // 0x18
    unsigned short protection;      // 0x20
    unsigned char unk_22[2];
};
