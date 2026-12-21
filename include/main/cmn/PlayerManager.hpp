#pragma once
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"


namespace cmn {
    struct PlayerManager{
        virtual void setPosition(dss::Fix32Vector3& pos) = 0;
        virtual dss::Fix32Vector3& getPosition() = 0;
        virtual short getDirection() = 0;
        // DQV: more virtuals (main's vtable 0x020940EC, TownPlayerManager's
        // 0x021517DC); DQIV's resetParty (inline, empty) is one slot later
        virtual void setDirection(short dirIdx) = 0;
        virtual void resetParty() {}                // DQV: kept in main at 0x0201414C (ARM)
        virtual void unkVirtual_14() = 0;
        virtual void unkVirtual_18();               // DQV: empty here
        virtual void unkVirtual_1c() = 0;           // DQV: the party starts following (DQIV: party_.moveFirstFlag_ = 1)
        virtual int unkVirtual_20() = 0;            // DQV: still starting (DQIV: party_.moveFirstFlag_)
        virtual void unkVirtual_24() = 0;
        virtual void unkVirtual_28() = 0;
        virtual int getPartyCount() = 0;            // DQV: the party members shown
        virtual int unkVirtual_30(int index) = 0;   // DQV: the member stands where it goes (DQIV: party_.isEqalNextPos)
        virtual int unkVirtual_34(int index) = 0;   // DQV: the member's alpha (DQIV: partyDraw_.partyDispAlpha_)
        virtual void unkVirtual_38(int index, char add) = 0; // DQV: adds to it (DQIV: partyDraw_.addAlpha)
        virtual void unkVirtual_3c() = 0;
        virtual int unkVirtual_40() = 0;
        int flagMapLink_;                           // 0x04
        int charaColl_;                             // 0x08
        // DQV: 0xA4 long (DQIV 0x0C), set up by main's 0x0201417C
        MoveBase scriptMove_;                       // 0x0C  (DQIV: the town's and world map's managers')
        int unk_5c;                                 // 0x5C
        int unk_60[16];                             // 0x60  DQV (town): map uids that can be searched
        int unk_a0;                                 // 0xA0  DQV (town): frames walked since the party last talked (0xF0)

        static int locked_;

        PlayerManager();
        ~PlayerManager();
        static void setLock(int flag);
        static bool isLock();
        void unkfunc_dqv_0201420c(int uid);         // DQV: adds a map object to unk_60
        void unkfunc_dqv_02014244(int uid);         // DQV: takes it off
    };
}

