#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/global/DqvGlobal.hpp"

namespace param {
    extern const ExcelFile<unsigned char, 4020> EffectParam_array;
}

namespace status {
    struct ExcelParamBis {
    
        // DQV: the battle's tables (ov000 0x02139CAC, 0x02139CBC)
        static void setupBattle(DqvBattleTables *setup);
        static void cleanupBattle(DqvBattleTables *clean);
    };
}
    
