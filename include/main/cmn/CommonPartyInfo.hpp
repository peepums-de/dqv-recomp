#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "GameInfo.hpp"
#include "ov001/fld/FieldPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"

namespace cmn {
    struct CommonRuraData;
}

namespace cmn
{
    enum PARTY_RIDE_ON_TYPE
    {
        RIDE_ON_NONE = 0,
        RIDE_ON_TOWN_BALLOON = 1,
        RIDE_ON_SHIP_IKADA = 2
    };

    enum MENU_ACTION
    {
        MENU_ACTION_NONE = 0,
        MENU_RURA_SUCCESS = 1,
        MENU_RURA_FAILED = 2,
        MENU_RIREMIT = 3,
        MENU_TALK = 4,
        MENU_SEARCH = 5,
        MENU_HENGE_NO_TSUE = 6,
        BALLON_HORN = 7
    };
    // DQV's (g_cmnPartyInfo at 0x020A1444, 0x134 bytes; its constructor 0x0201530c)
    struct CommonPartyInfo {
        dss::Fix32Vector3 prev_position_;           // 0x00
        dss::Fix32Vector3 startPos_;                // 0x0C
        dss::Fix32Vector3 unk_18[5];                // 0x18  DQV: where members 1-5 were left (TownPartyDraw)
        short unk_54[6];                            // 0x54  DQV: and their directions
        dss::Fix32Vector3 position_;                // 0x60
        short dirIdx_;                              // 0x6C  (ActionBase::dirIdx_ refers to it)
        short unk_6e;                               // 0x6E
        PARTY_RIDE_ON_TYPE rideOnType_;             // 0x70
        dss::Fix32Vector3 shipPos_;                 // 0x74  where the ship is docked
        short shipDir_;                             // 0x80
        short shipMapNo_;                           // 0x82  its map's number (DQIV kept the map's name)
        dss::Fix32Vector3 ikadaPos_;                // 0x84  (DQIV: townIkadaPos_)
        int ikadaMapNo_;                            // 0x90  (DQIV: mapNameAtIkada_)
        int unk_94[2];                              // 0x94
        int unk_dqv_9c;                             // 0x9C  0 lets TownShipAction2::setup move the player off the shore
        int unk_a0;                                 // 0xA0
        int unk_a4;                                 // 0xA4
        int barron_;                                // 0xA8  (callCarriage)
        int unk_ac;                                 // 0xAC
        dss::Fix32Vector3 collVec_;                 // 0xB0
        int collFlag_;                              // 0xBC
        int unk_c0[2];                              // 0xC0
        dss::Fix32Vector3 unk_c8;                   // 0xC8
        int unk_d4;                                 // 0xD4
        dss::Fix32Vector3 unk_d8;                   // 0xD8
        int unk_e4[2];                              // 0xE4
        dss::Fix32Vector3 unk_ec;                   // 0xEC
        short unk_f8;                               // 0xF8  DQV: with unk_ec, a place and direction (a town trigger takes the player back there)
        short unk_fa;
        int unk_fc;                                 // 0xFC
        int unk_100;                                // 0x100
        dss::Fix32Vector3 unk_104;                  // 0x104
        int unk_110;                                // 0x110
        int unk_114;                                // 0x114
        int unk_118;                                // 0x118
        int unk_11c;                                // 0x11C  (1 at first)
        int unk_120;                                // 0x120
        int unk_124;                                // 0x124
        int unk_128;                                // 0x128
        int unk_12c;                                // 0x12C  kept once by unkfunc_dqv_02015470
        int unk_130;                                // 0x130

        CommonPartyInfo();
        void getPartyInfo(dss::Fix32Vector3* partyPos, short* partyDirIdx);
        void setDirIdx(short dirIdx);
        short& getDirIdx2() { return dirIdx_; }
        void setStartPosition();
        void setShipInfo(int mapNo, dss::Fix32Vector3* pos, short idx);   // DQV (DQIV: the map's name)
        short getShipMapNo();
        void getShipInfo(dss::Fix32Vector3* pos, short* idx);
        void unkfunc_dqv_02015430(int mapNo, dss::Fix32Vector3* pos);    // DQV: the raft's (DQIV's setIkadaInfo)
        int unkfunc_dqv_02015444();                 // DQV: the raft's map
        dss::Fix32Vector3 unkfunc_dqv_0201544c();   // DQV: the raft's place
        void unkfunc_dqv_02015470();                // after a wipeout (DqvGlobal::endBattle; DQIV's resetShipIkadaMapName)
        void callCarriage();
        void unkfunc_dqv_020154f4(int v);           // DQV: 0xA0
        void unkfunc_dqv_020154fc(int flag, int a, int b);
        int isBalloonEnable();
        int isShipEnable();
    };
}
extern cmn::CommonPartyInfo g_cmnPartyInfo; // DQV: 0x020A1444

struct TownPlayerManager;

extern char s_srout_map[8];                                        // map baron (rodata)
