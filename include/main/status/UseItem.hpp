#pragma once

#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/BaseHaveItem.hpp"
#include "main/param/Param.hpp"
#include "main/data/LevelData.hpp"

namespace status{
    // DQV: the item last read (and what UseItem works on)
    struct UseitemData {
        int unk_0;
        ItemListRecord* itemData_;              // 0x04  the item last read
        int unk_8;
        int unk_0c;                             // 0x0C  not 0: anyone can equip anything
        int unk_10;                             // 0x10
        int actionIndex_;                       // 0x14
        int itemIndex_;                         // 0x18
        char unk_1c[0x54];
    };
    struct UseItem {
        enum UseArea {
            Zero = 0,
            One = 1,
            Group = 2,
            All = 3,
            Horse = 4,
            UsuallyHorse = 5,
            BattleHorse = 6
        };
        enum UseType {
            Myself = 0,
            Friend = 1,
            Enemy = 2,
            Both = 3,
            None = 4
        };
        enum ThrowType {
            THROW_OK = 0,
            THROW_NG = 1,
            THROW_DIFFICULT = 2,
            THROW_MAX = 3
        };
        enum SellType {
            SELL_OK = 0,
            SELL_NG = 1,
            SELL_DIFFICULT = 2,
            SELL_MAX = 3
        };
        static void func_02022928(int itemIndex);   // DQV: reads the item into UseitemData_
        static void initialize();
        static ItemType unkfunc_dqv_02022960(int itemIndex);   // DQV: as getItemType, from type2
        static ItemType getItemType(int itemIndex);
        static ThrowType getThrowType(int itemIndex);
        static SellType getSellType(int itemIndex);
        static bool isCurse(int itemIndex);
        static int isLost(int itemIndex);
        static bool isOrder(int itemIndex);
        static int getSellPrice(int itemIndex);
        static int getBuyPrice(int itemIndex);
        static int unkfunc_dqv_02022b48(int itemIndex);
        static bool isEquipEnable(int job, int itemIndex, int sex);   // DQV: 25 jobs (sex unused)
        static EquipType getEquipType(int itemIndex);
        static int getEquipValue(int itemIndex);
        static UseType getUseType(int itemIndex);
        static UseArea getUseArea(int itemIndex);
        static int getAction(int itemIndex);
        static int getBattleUseAction(int index);
        static int getMenuMessage(int itemIndex);
        static bool isUsuallyUse(int itemIndex);
        static int getTypeSortIndex(int itemIndex);
        static int getNameSortIndex(int itemIndex);
        static int unkfunc_dqv_02022f90(int itemIndex);
        static int unkfunc_dqv_02022fa4(int itemIndex);
        static int unkfunc_dqv_02022fb8(int itemIndex);
        static int unkfunc_dqv_02022fcc(int itemIndex);
        static int unkfunc_dqv_02022fe0(int itemIndex);
        static void execUse(status::UseActionParam* useActionParam);
        static void give(status::BaseHaveItem* src, int index, status::BaseHaveItem* dst);
        static void give(status::HaveStatusInfo *status, int index,
                           status::BaseHaveItem *sack, int sackIndex);
        static void give2(status::BaseHaveItem *sack, int sackIndex,
                            status::HaveStatusInfo *status, int index);
        static void give2(status::HaveStatusInfo *status, int index,
                            status::HaveStatusInfo *target, int targetIndex);
        static int getJudgeMessage(int itemIndex, int index);   // DQV: 9 messages (AppriseItemData)
    };
}

extern status::UseitemData UseitemData_; // DQV 0x020A3148
