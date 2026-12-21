#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov003/btl/BattleEffectGroup.hpp"

namespace btl {
    struct BattleEffectStorage {
        BattleEffectGroup group[12];    // DQV: 0x3F4 bytes each
        int effectCounter_;             // 0x2F70

        BattleEffectStorage();
        ~BattleEffectStorage();
        void initialize();
        void terminate();
        BattleEffectGroup* getContainer();
        void restoreContainer();
        int getContainerStock();
    };
}
