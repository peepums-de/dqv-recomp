#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/CountDown/CountDown.hpp"
#include "main/encount/EncountThinning.hpp"

namespace encount {

    // DQV: 0x198 long; the tile's data, the map lookup and the thinning
    // are member objects (DQIV's EncountParam, FormationIdManager and
    // SpecialParty are not used here)
    struct Encount{
        // DQV: a special group (dq5ds_encount_special.dat; Tile::special_)
        struct Special {
            unsigned short monster_[4];         // 0x00
            unsigned short count_[4];           // 0x08
            Special();                          // 0x02035914
            ~Special();
            void setup(int index);              // 0x0203591C
        };
        // DQV: one of a tile's monster groups
        struct Group {
            int weight_;                        // 0x00
            int monster_;                       // 0x04
            int count_;                         // 0x08
        };
        struct Tile {                           // DQV: the tile's encounter data (0xFC)
            short tileId_;                      // 0x00
            short level_;                       // 0x02  the monsters' level (holy water keeps away those below the hero's level - 5)
            short rate_;                        // 0x04  the count down's tile rate
            short unk_06;
            short unk_08;                       // 0x08  not 0: a monster may join after the battle
            short eventType_;                   // 0x0A  the battle's event type (BattleActorManager2::eventType_)
            short eventEncount_;                // 0x0C  (BattleRoot::eventEncount_)
            short unk_0e;
            int unk_10;                         // 0x10  read by 0x02023D04
            short music_;                       // 0x14  the battle music (DqvGlobal::acceptBattle)
            int group_;                         // 0x18  the group picked (10: the special one)
            Group groups_[15];                  // 0x1C  [10-13] unused, [14] the special one
            int timeZone_;                      // 0xD0
            Special special_;                   // 0xD4
            unsigned short monsterIndex_[4];    // 0xE4  the group brewed
            unsigned short monsterCount_[4];    // 0xEC
            unsigned short slotGroup_[4];       // 0xF4  the group of each slot

            Tile();                             // 0x02035080
            ~Tile();                            // 0x02035090
            void setup(int tileId);             // 0x020353C0: reads the tile's record
            void unkfunc_dqv_02035430();        // DQV: at the battle's start (BattleRoot::setupMonster)
            void unkfunc_dqv_020350a0(int tileId, int a);
            void unkfunc_dqv_020350e0(int tileId, TIME_ZONE timeZone, int a);   // brews a group
            int unkfunc_dqv_020357bc(int level);   // DQV: a monster group for the level (the sugoroku board's battles)
            int unkfunc_dqv_02035854(int lo, int hi);  // DQV: a monster group between the two (the same)
            void clearMonsters();
            void readTable(int counts);         // the record's groups (counts: draw each group's count)
            void pickGroup();
            void brewSpecial();
            void brewGroup();
            void brewMonsters();
            int pickCount();
            int pickSmallGroup();
            int addMonster(int group, int max);
        };
        struct DqvUnk02036bbc {                 // DQV: finds the tile of a map or world map block (8 bytes)
            int unk_00;
            int tileId_;                        // 0x04

            DqvUnk02036bbc();                   // 0x02036BBC
            ~DqvUnk02036bbc();                  // 0x02036BC0
            void unkfunc_dqv_02036bc4(int a, int mapNo);
            void unkfunc_dqv_02036c08(int a, int mode, LandType land, int x, int y);
        };

        int unk_00;                             // 0x00  DQV: passed to the map lookup
        LandType landType_;                     // 0x04
        int tileId_;                            // 0x08
        TIME_ZONE timeZone_;                    // 0x0C
        int enable_;                            // 0x10  DQV: encounters on (the town's step checks it)
        int brewCount_;                         // 0x14  1: a battle is due, 2: brew it
        unsigned short walkCount_;              // 0x18
        unsigned short walkCount16_;            // 0x1A  DQV: walkCount_'s rounds
        int monsterIndex_[4];                   // 0x1C
        int monsterCount_[4];                   // 0x2C
        unsigned char unk_dqv_3c[0x10];
        int encountNumberIndex_;                // 0x4C  the monster named when monsters run away
        int encountCountType_[4];               // 0x50
        CountDown countDown_;                   // 0x60
        Tile tile_;                             // 0x78
        DqvUnk02036bbc lookup_;                 // 0x174
        EncountThinning thinning_;              // 0x17C

        enum {
            MONSTER_NONE = 1000,
            WALK_COUNT = 16,
        };

        Encount();
        ~Encount();
        static Encount* getSingleton();
        void unkfunc_dqv_02023b84(int a, int timeZone, int mapNo);  // DQV: the town's encounters (its part's initialize)
        void unkfunc_dqv_02023bdc(int a, int timeZone);    // DQV: the world map's part 8 starts
        void execDungeon();                     // DQV: the town's step: count, brew, start the battle
        void unkfunc_dqv_02023c38();            // DQV: the world map's (the same)
        void execWalk();
        void exec();
        int unkfunc_dqv_02023d04();             // DQV: tile_.unk_10 (the battle's first attack)
        int isEncounted();                      // DQV: int
        int isEncountedNext();
        void unkfunc_dqv_02023d2c(int mode, LandType land, int x, int y);   // DQV: the world map's block (mode: 0 the world, 1 snow, 3 the dark world)
        void setTimeZone(TIME_ZONE timeZone);   // DQV: empty
        void setTileId(int tile) { tileId_ = tile; tile_.setup(tile); }  // DQV: inline
        void setMonsterIndex(int index, int monster) { monsterIndex_[index] = monster; }
        void setMonsterCount(int index, int count) { monsterCount_[index] = count; }
        bool brew();
        void forceBrew(int tile);
        void forceEventBrew(int tile);
        void forceEncount();
        int getEncountNumberType();             // DQV: how the monsters ran away (0, 1, 2: the victory message)
        void setMonsterCountName();
        bool getMonsterCountName(int monsterIndex);
    };
}  // namespace encount

