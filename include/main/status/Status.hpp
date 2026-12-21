#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/data/ExcelBinaryData.hpp"

namespace status{
    struct Status {
        static int flagShopIndex_;          // DQV 0x02093EA4 (DQIV data_020bc80c)
        // DQV: DQIV's initialize is initializeStatus (main/global/DqvGlobal.hpp)
        static void initialize_character();
        static void setEventParty(unsigned int index);
        static void setEventFlag(unsigned int index);
        static void setFlagShopIndex(int index);
        static void setFlagShopExec();
        static void unkfunc_dqv_0200ab8c(int index);    // DQV: the bag's starting weapons
        static void unkfunc_dqv_0200abe8(int index);    // DQV: armour
        static void unkfunc_dqv_0200acc0(int index);    // DQV: items
        static int unkfunc_dqv_0200b11c(int period, int member);    // DQV: the member at the period (3, 6, 0x10 grow up)
    };
}

