#pragma once
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/Sprite2D.hpp"
#include "ov005/fld/FieldPartyDraw.hpp"
#include "ov005/fld/FieldAction.hpp"
#include "main/cmn/DqvPartyActionBase.hpp"
#include "main/cmn/PlayerAction.hpp"

// DQV (ov005): the world map's carriers
#include "ov001/fld/FieldCarrierDraw.hpp"

// DQV (ov005): the world map's player (the player manager's +0xAC; DQIV's FieldPlayer)
struct DqvFieldPlayer : cmn::PlayerAction {
    int moveType_;                              // 0x0C  5, 6, 7: carried (FieldStage::drawPlayer)
    DqvFieldAction* actions_[8];                // 0x10  one per move type
    DqvFieldAction0212cc50 walk_;               // 0x30  move type 0
    DqvFieldAction0212c354 ship_;               // 0x44  move type 1
    DqvFieldAction0212be64 unk_60;              // 0x60  move type 2
    DqvFieldAction02129324 carrier2_;           // 0x88  move type 6
    DqvFieldAction0212999c castle_;             // 0xA8  move type 5
    DqvFieldAction02129e60 carrier4_;           // 0xC8  move type 7
    DqvFieldAction02128370 ranaruta_;           // 0xF8  move type 3
    DqvFieldAction02128440 door_;               // 0x114 move type 4

    DqvFieldPlayer();
    ~DqvFieldPlayer();
    virtual void unkfunc_0213c9b4();
    virtual void unkfunc_0213c9b0();
    void setup();                               // the actions' setup: the move type one of them asks for
    void cleanup();
    void execute();                             // the move type's action
    void setMoveType(int type);                 // ov005 0x0212FFB0
    int getMoveType();                          // ov005 0x0212FFB4
    int updateMoveType();                 // the move type's update: 1 when it changed
};

// DQV (ov005): the world map's party, the player manager's +0x1DC (DQIV's
// FieldParty; vtable 0x021367D8, its base main's at 0x020367F8)
struct DqvFieldParty : cmn::DqvPartyActionBase {
    enum { COUNT_MAX = 20 };

    int flagBashaArray_;                        // 0x2C  the carriage is out (DQIV's)
    int flagMoveToFirst_;                       // 0x30  (DQIV's)
    int unk_34;                                 // 0x34  1 while a carrier takes the party (the sides close up)

    DqvFieldParty();
    ~DqvFieldParty();
    virtual int unkVirtual_00();                // ov005 0x02130308: the members shown
    virtual void unkVirtual_04();               // ov005 0x021300C4 (DQIV's execute)
    virtual void setMemberPosition(int index, dss::Fix32Vector3& pos);   // the base's
    virtual dss::Fix32Vector3& getMemberPosition(int index);
    virtual void setMemberDirIdx(int index, short dirIdx);
    virtual short getMemberDirIdx(int index);
    void setup();
    void cleanup();
    void bashaArray();
    void setBashaArray(int flag);        // DQIV's setBashaArray
    void getSidePos(int side, dss::Fix32Vector3& nowPos, dss::Fix32Vector3* nextPos, short* retIdx);
    void fixSidePos(int side, int fix);
    void collisionSide(int side, dss::Fix32Vector3* nextPos, short dirIdx);
    void unkfunc_dqv_0213064c();                // s_moveType 2
    void setAllPlayerAtFirst();                // DQIV's setAllPlayerAtFirst: all at the leader's place
    void resetBashaCount();
    void setHistoryBehind(dss::Fix32Vector3& dir, short dirIdx);   // the trail laid out behind the leader
    void setStepLength(dss::Fix32 length) { s_stepLength = length; }
};

// DQV (ov005): the world map's player manager, not laid out yet
struct DqvFieldUnk02130e54 : cmn::PlayerManager {
    int walkCounter_;                           // 0xA4  (the debug page's WK on the world map)
    int scriptMoveFlag_;                        // 0xA8  (DQIV's: a script move under way)
    DqvFieldPlayer player_;                     // 0xAC
    DqvFieldParty party_;                       // 0x1DC
    FieldPartyDraw partyDraw_;                  // 0x214  (the hero, the party, the carriage)
    FieldShipDraw ship_[2];                     // 0x934
    DqvFieldCarrier02128174 carrier2_;          // 0xB1C
    DqvFieldCarrier02128d9c castle_;            // 0xCEC  the sky castle
    DqvFieldCarrier021290a4 carrier4_;          // 0xDFC
    dss::Fix32Vector3 unk_fd0;                  // 0xFD0
    dss::Fix32 unk_fdc;                         // 0xFDC
    dss::Fix32Vector3* position_;               // 0xFE0  g_cmnPartyInfo's (DQIV: the manager's own)
    short* dirIdx_;                             // 0xFE4  g_cmnPartyInfo's
    dss::Fix32Vector3 unk_fe8;                  // 0xFE8
    dss::Fix32Vector3 unk_ff4;                  // 0xFF4  where move type 2 started
    int unk_1000;                               // 0x1000
    unsigned char unk_1004[0x1014 - 0x1004];
    int unk_1014;                               // 0x1014
    int unk_1018;                               // 0x1018
    int unk_101c;                               // 0x101C
    int unk_1020;                               // 0x1020  carrier 2's height (DqvFieldAction02129324)

    static const unsigned short colorDoku;      // the poison tint (DQIV: FieldPartyDraw's)
    static const unsigned short colorBarrier;   // the barrier tint

    DqvFieldUnk02130e54();
    ~DqvFieldUnk02130e54();
    void unkfunc_dqv_021314f8();
    void unkfunc_dqv_021314fc();                // the player's move (a script move while locked)
    void unkfunc_dqv_02132004();
    FieldCarrirerDraw* getCarrier(int type);      // ov005 0x02131C20 (0-4, at 0x934, 0xA28, 0xB1C, 0xCEC, 0xDFC)

    int getDamageColor(int type);               // ov005 0x02131C90

    void inputPad(int padDir);                  // ov005 0x02131AB0
    void inputClear();                          // ov005 0x02131ABC
    void resetLockByEventEncount();             // ov005 0x02131D98
    DqvFieldAction* getAction() { return player_.actions_[player_.moveType_]; }
    void setShipPos(int index, dss::Fix32Vector3& pos) { ship_[index].setPosition(pos); }   // DQIV's, with DQV's second ship
    dss::Fix32Vector3* getShipPos(int index) { return ship_[index].getPosition(); }
    void setShipRide(int index, int ride) { ship_[index].ride_ = ride; }
    void setShipRotate(int index, int rot) { ship_[index].setRotate(rot); }
    void setUnkFf4(dss::Fix32Vector3& pos) { unk_ff4 = pos; }
    void setUnk1020(int high) { unk_1020 = high; }
    void initialize();                          // ov005 0x02130EF4 (part 7's initialize, then setup)
    void setup();                               // ov005 0x02131394
    void terminate();                           // ov005 0x021314E0 (part 7's terminate, then cleanup)
    void cleanup();                             // ov005 0x02131020
    void execute();                             // ov005 0x021310C8
    void draw();                                // ov005 0x02131148
    int wasNearCastle();                 // the sky castle reached on foot (1)
    void execMapLink();                // DQIV's execMapLink
    LandType getLandType();                     // ov005 0x02131B9C (DQIV's)
    int getAttr();                              // DQIV's FieldPlayer::getAttr: the tile under the player
    void unkfunc_dqv_02131c70();                // a battle starts
    void setRanarutaEffect(int flag);        // 1 while the Ranaruta effect runs
    void setSimpleMove(dss::Fix32Vector3 target, dss::Fix32 rate, int flag);   // ov005 0x02131CC0
    void setDirectionMove(dss::Fix32 target, int dir);                          // ov005 0x02131D3C
    void setScriptGetDownShip(int dir);         // ov005 0x02131D80
    int isEndScriptGetDownShip();               // ov005 0x02131D84
    void unkfunc_dqv_02131e24(int flag);
    int isNearCastle();                 // 1: the player may not get off
    void unkfunc_dqv_02131e94(int a);           // g_cmnPartyInfo's unk_a0 set
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual dss::Fix32Vector3& getPosition();  // main 0x02014034 (return *position_; DQV keeps it in main)
    virtual short getDirection();
    virtual void setDirection(short dirIdx);
    virtual void resetParty();
    virtual void unkVirtual_14();
    virtual void unkVirtual_1c();
    virtual int unkVirtual_20();
    virtual void unkVirtual_24();
    virtual void unkVirtual_28();
    virtual int getPartyCount();
    virtual int unkVirtual_30(int index);
    virtual int unkVirtual_34(int index);
    virtual void unkVirtual_38(int index, char add);
    virtual void unkVirtual_3c();
    virtual int unkVirtual_40();
};
DqvFieldUnk02130e54* unkfunc_dqv_ov005_02130e54();   // ov005, a singleton
