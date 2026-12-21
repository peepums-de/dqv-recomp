#pragma once
#include <globaldefs.h>

namespace btl {
    // DQV: where the monsters stand (BattleMonsterDraw2 +0xB948; DQIV had
    // BattleMonsterDraw2::setArrayPos and its array_). Two rows of 256 cells,
    // a monster takes as many cells as it is wide (getMonsterWidthInt), the
    // rows centred; MonsterDataRecord flags28 bit 0 puts a monster in the back row.
    struct BattleMonsterArray {
        struct Row {
            unsigned char count_;               // 0x000
            unsigned char width_;               // 0x001 the cells taken
            unsigned char ctrl_[12];            // 0x002 the monsters' ctrl ids (0xFF: none)
            unsigned char monster_[12];         // 0x00E their monster numbers
            unsigned char group_[12];           // 0x01A their groups
            short pos_[12];                     // 0x026 their centres, from the middle
            signed char cells_[256];            // 0x03E the ctrl id in each cell (-1: none)
        };

        Row front_;                             // 0x000
        Row back_;                              // 0x13E
        Row all_;                               // 0x27C both rows in party order (count_, ctrl_, monster_, group_)

        BattleMonsterArray();
        ~BattleMonsterArray();
        void reset();
        void setup(int* monsterIndex, int* monsterCount);   // the encounter's four groups
        void setArrayPos();
        int getFrontIndex(int ctrl);
        int getBackIndex(int ctrl);
        int getFrontPos(int ctrl);
        int getBackPos(int ctrl);
        void add(int ctrl, int group, int monsterIndex);    // a monster joins (the nearer free place to the middle)
        void remove(int ctrl);
        bool isSpace(int monsterIndex);
        void change(int ctrl, int newCtrl);
        static int searchRight(signed char* cells, int width);  // the first free place from the middle, -1: none
        static int searchLeft(signed char* cells, int width);   // the end of the first free place to the left
        static void fill(signed char* cells, int start, int width, int ctrl);
    };
}
