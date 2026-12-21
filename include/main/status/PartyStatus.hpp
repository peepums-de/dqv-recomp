#pragma once
#include "main/dss/DssUtils.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/BasePartyStatus.hpp"

#include "main/encount/Encount.hpp"
#include "main/status/DqvPartyMoney.hpp"
namespace status { struct PlayerStatus; }
namespace status { struct UseActionParam; }
namespace status { struct UseAction; }
namespace status { struct HaveAction; }

namespace status {
    struct PlayerFlag {
        int flag_;
        PlayerFlag();
    };

    // DQV: the party is built on its places (slots_); party_ lists the
    // slots the access mode lets through (src/main/status/PartyStatus.cpp)
    struct PartyStatus : BasePartyStatus {
        dss::Flag accessFlag_;                  // 0x478  the access mode
        int party_[10];                         // 0x47C  the mode's members, as slots (-1: none)
        int count_;                             // 0x4A4  how many party_ holds
        int unk_4a8;                            // 0x4A8  a mode of its own: the first member alive
        DqvPartySlots slots_;                   // 0x4AC  the places (dsd: data_0209dc8c)

        PartyStatus();
        ~PartyStatus();
        void clear();
        void add(int playerIndex, int front);   // DQV: into the walking party if front and there is room
        void unkfunc_dqv_0200bbf0(int icon);   // DQV: adds member 8; its icon 0x3D becomes icon
        void del(int index);                    // DQV: by the member's index
        void unkfunc_dqv_0200bc68();            // DQV: before a save is loaded
        void unkfunc_dqv_0200bc98();            // DQV: before the party is saved
        void reorder(int od0, int od1, int od2, int od3);
        int getPlayerIndex(int index);
        int unkfunc_dqv_0200bce8();             // DQV: the character of the member of type 4, by its icon (8: none)
        PlayerStatus* getPlayerStatus(int index);
        PlayerStatus* getPlayerStatusForPlayerIndex(int playerIndex);   // DQV: not static
        DqvPartySlots* getSlots() { return &slots_; }
        int isInsideCarriage(int index);
        int isOutsideCarriage(int index);
        static int isInsideCarriageForPlayerIndex(int playerIndex);
        static void execOfRoundInCarriage();    // DQV: static (0x02033F4C)
        bool isCarriageEnableOnGame();
        bool getCarriageEnableOnGame();
        int getSortIndex(int playerIndex);
        int getAlivePlayerCountOutsideCarriage();
        static int getAliveCountOutsideCarriagePlayerOnly();   // DQV: static, 1 also when unkfunc_dqv_02033c24
        static int unkfunc_dqv_02034184();      // DQV: the same, without members under status 0x13
        static void forceReorder();             // DQV: static (0x020341FC)
        void setNormalMode();
        int isNormalModeEnabled();
        void setPlayerMode();
        int isPlayerModeEnabled();
        void setBattleMode();
        int isBattleModeEnabled();
        void setBattleModeWithCarriage();
        int isBattleModeWithCarriageEnabled();
        void unkfunc_dqv_0200c004();            // DQV: a mode (0x608)
        int unkfunc_dqv_0200c024();             // DQV: whether it is set
        void setDisplayMode();
        int isDisplayMode();
        void setMemberShiftMode();
        int isMemberShiftMode();
        void setAllPlayerMode();
        int unkfunc_dqv_0200c0e0();             // DQV: whether the all player mode is set
        int unkfunc_dqv_0200c0f8();             // DQV: unk_4a8
        void setAccessMode(unsigned int val);
        int getAccessMode();
        void setParty();
        void setPartyPlayerMode();
        void setPartyBattleMode();
        void setPartyBattleModeWithCarriage();
        void unkfunc_dqv_0200c41c();            // DQV: setParty for mode 0x608
        void setPartyMemberShiftMode();
        void setPartyNormalMode();
        void setPartyDisplayMode();
        void unkfunc_dqv_0200c7e4();            // DQV: setParty for the all player mode (every place)
        void unkfunc_dqv_0200c830();            // DQV: setParty for unk_4a8 (the first member alive)
        int getCount();
        int getCarriageCount();
        int getCarriageOutCount();
        int getCarriageOutAliveCount();
        int unkfunc_dqv_0200c984();             // DQV: ov001's action 15 (its message by the count)
        int isPlayer(int playerIndex);
        int isBattleNpc(int playerIndex);
        int isNormalNpc(int playerIndex);
        int isSpecialNpc(int playerIndex);
        static void allRecovery();              // DQV: static
        static void startBattle();              // DQV: static
        static void reflectBattleExp();         // DQV: static
        void reflectBattleGold();               // DQV: 0x0203311C
        static PlayerStatus* unkfunc_dqv_02033e08();   // DQV: the hero (player 1), else the first
        static int getLevelupPlayer();  // DQV: static (g_Party's members)
        static int isDemolition();              // DQV: static (0x02033AA0)
        static int unkfunc_dqv_02033c24();      // DQV: one member, alive, of type 2
        static int unkfunc_dqv_02033c78();      // DQV: an alive member of type 2
        static int unkfunc_dqv_02033cc4();      // DQV: someone alive (player mode)
        int getBattleExp();                     // DQV: 0x02033114
        int getBattleGold();                    // DQV: 0x02033118
        int unkfunc_dqv_02033008();             // DQV: the wagon is out with the party (basha_ and g_Stage)
        int unkfunc_dqv_02033030();             // DQV: (BattleSelectTarget: the whole party, else those out of the wagon)
        void recoveryDisableDemolition();
        void recoveryDemolition();
        PlayerStatus* getStoryPlayerStatus();
        static int giveItem(int itemIndex);     // DQV: static (0x02033F88)
        static int getLeaderIndex();            // DQV: static (0x02033FFC)
        int isHaveItem(int itemIndex);
        int isEquipItem(int itemIndex);
        void setHostage(int index, bool flag);
        int isHostage(int index);
        // DQV: static, as the rest of BasePartyStatus.cpp's (they ask g_Party);
        // DQV's Mantan spells are 0x7A-0x7E (DQIV's 0xC4-0xCA)
        static int isPoisonForMantan();         // DQV: also the strong poison (0x22)
        static int destroyPoisonForMantan(UseActionParam* param);
        static int isRecoveryForMantan();
        static int recoveryForMantan(status::UseActionParam* param);
        static int calcRecoveryValue(int actionIndex,int *valueBMax,int *valueCMax);
        static void calcRecoveryLocal(int action, int *missingHp, int *healEfficiency, int *efficiencyPerMp);
        static int calcRecoveryLocalMax(int count, int *valid, int *value, int *tiebreak, int *valueMaxOut, int *tiebreakMaxOut);
        static void getBehomalaTargetIndex(int *targetFlags);
        static int isExecMinadein();
        static int isMinadeinEnable(status::PlayerStatus *player);  // DQV: 10 MP, not the path status but rest
        int getAverageLevel();
        static int getMaxLevel();
        static int unkfunc_dqv_02033258();      // DQV: the hero's (player 1's) level, 0 without him
        int isChapter4BGM();
        static int isPartyActionEnable();       // DQV: static (0x0203329C)
        int isMegazaruRingEnable();
        static void setNoDamageEnable(int enable);
        static void setNoDamageEnableForMonster(int enable);
        static void unkfunc_dqv_02033d08();     // DQV: the fallen members, by their CharacterInitRecord's revival_
        static void unkfunc_dqv_0203470c();     // DQV: everyone's HP full (not in the unk_4a8 mode)

        static int noDamageEnable_;               // DQV 0x020D4740
        static int noDamageEnableForMonster_;     // DQV 0x020D4738
        
    };

    extern PartyStatus g_Party; // 0x0209D7E0
}

extern status::PlayerStatus originalPlayer_[26];
extern status::PlayerFlag originalPlayerFlag_[26];

;
