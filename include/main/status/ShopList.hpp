#pragma once
#include <globaldefs.h>
namespace status{
    // DQV: no members (DQIV's side job flags, pay and Nene's sack are gone); the
    // records come from the shop data tables (dq5ds_shop_data_1-3.dat, the
    // sugoroku one), the shop's base index from g_Stage.unk_dqv_a4 (src/main/status/ShopList.cpp)
    struct ShopList {
        enum ChurchType{
            NoExist = 0,
            Exist   = 1,
            NoPray  = 2,
        };
        ShopList();
        ~ShopList();
        void initialize();
        int getDataIndex(int shop);
        int getHotelPrice(int second);
        ChurchType getChurchType(int first);
        int unkfunc_dqv_02031570(int kind);                 // DQV: the list's item count
        int unkfunc_dqv_020316cc(int kind, int index);      // DQV: the list's item

    };
    extern ShopList g_Shop;                    // data_020d4458
}
