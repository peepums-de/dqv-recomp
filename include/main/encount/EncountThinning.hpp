#pragma once
#include <globaldefs.h>

namespace encount {

    // DQV: DQIV's Encount::execThinning and its helpers as a member of Encount (at 0x17C);
    // it reads the encounter's monster arrays through pointers
    struct EncountThinning {
        int* monsterIndex_;                     // 0x00  Encount::monsterIndex_
        int* monsterCount_;                     // 0x04  Encount::monsterCount_
        int monsterGroupWidth_[4];              // 0x08
        int thinCount_;                         // 0x18  monsters taken out

        EncountThinning();
        ~EncountThinning();
        void setup(int* monsterIndex, int* monsterCount);
        void execThinning();
        bool checkScreenOver();
        void setThinning(int index);
    };
}  // namespace encount
