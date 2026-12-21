#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/PlayerAction.hpp"
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/status/GameFlag.hpp"
#include "ov000/town/TownActionWalk.hpp"
#include "ov000/town/TownDoorAction.hpp"
#include "ov000/town/TownIkadaAction2.hpp"
#include "ov000/town/TownKaidanAction2.hpp"
#include "ov000/town/TownSubeAction.hpp"
#include "ov000/town/TownRopeAction2.hpp"
#include "ov000/town/TownShipAction2.hpp"
#include "ov000/town/TownActionRura.hpp"
#include "ov000/town/TownActionRuraFailed.hpp"

enum TOWN_PLAYER_ACTION_TYPE {
    ACTION_TYPE_WALK = 0,
    ACTION_TYPE_ROPE = 1,
    ACTION_TYPE_SUBE = 2,
    ACTION_TYPE_FALL = 3,
    ACTION_TYPE_BUMP = 4,
    ACTION_TYPE_KAIDAN = 5,
    ACTION_TYPE_FRAME_MOVE = 6,
    ACTION_TYPE_FRAME_ROT = 7,
    ACTION_TYPE_SHIP = 8,
    ACTION_TYPE_IKADA = 9,
    ACTION_TYPE_DOOR = 10,
    ACTION_TYPE_RURA = 11,
    ACTION_TYPE_RURA_FAILED = 12,
    ACTION_TYPE_SORATOBU = 13,
    ACTION_TYPE_HENGE = 14,
    ACTION_TYPE_BALLON_HORN = 15,
    ACTION_TYPE_DQV_16 = 16,                    // DQV: a map link (DqvTownAction16)
    ACTION_TYPE_DQV_18 = 18,
    ACTION_TYPE_DQV_19 = 19,
    ACTION_TYPE_DQV_20 = 20
};

/* vtable 0x02147d78 */
struct TownFallAction : cmn::ActionBase {
    enum {
        FALL_START = 0,
        FALL_COLL = 1
    };

    int sePlay_;                                // 0x04
    int count_;                                 // 0x08
    int fallType_;                              // 0x0C
    int moveMode_;                              // 0x10
    int partyMove_;                             // 0x14
    dss::Fix32Vector3 cameraPos_;               // 0x18
    dss::Fix32Vector3 vecXZ_;                   // 0x24

    static const dss::Fix32 fallStartFix;
    static const dss::Fix32 fallSpeed;

    virtual int setup();
    virtual void execute();
    virtual int update();
    int startCheck();
    static TownFallAction* getSingleton();
    void setCollFall();
    void setFixXZ();
    void exitFall();
};

// DQV: TownPlayerAction's actions 13 to 20 (DQIV had no class for 13; 14
// and 15 were TownActionHenge and TownActionBallonHorn), not laid out yet.
// Their code is ov001's 0x02129E38-0x0212FDCC.
// DQV: Ranaruta in town (screen effect 5): day and night swap when it ends
struct DqvTownAction13 : cmn::ActionBase {       // vtable 0x02150C04
    int unk_04;                                 // 0x04
    int started_;                               // 0x08
    virtual int setup();
    virtual void execute();
    virtual int update();
    void unkfunc_dqv_0212f96c();                // started (TownPlayerManager::checkMenuAction)
    int isEnd();
};

// DQV: Riremito in town (screen effect 6), then out to the world map
struct DqvTownAction14 : cmn::ActionBase {       // vtable 0x02150C1C
    int unk_04;                                 // 0x04
    virtual int setup();
    virtual void execute();
    virtual int update();
    void unkfunc_dqv_0212faa0();                // started (DQIV: TownActionHenge::setChangeAction)
    int isEnd();
};

// DQV: a white fade and a message on a surface of type 4
struct DqvTownAction15 : cmn::ActionBase {       // vtable 0x02150C4C
    int step_;                                  // 0x04
    virtual int setup();
    virtual void execute();
    virtual int update();
    void unkfunc_dqv_0212fd94();                // started on a surface of type 4 (TownActionWalk::update)
};

// DQV: a travel door (screen effect 3) to an exit, or back in the same map (flag 1)
struct DqvTownAction16 : cmn::ActionBase {       // vtable 0x02150C34
    int unk_04;                                 // 0x04
    int exitIndex_;                             // 0x08
    int reverse_;                               // 0x0C
    virtual int setup();
    virtual void execute();
    virtual int update();
    void unkfunc_dqv_0212fcb4(int exitIndex, int flag);  // started (a map link)
    int isEnd();
};

// DQV: sliding on ice (surface type 0xE) in the direction faced, four ways, until the
// player stops against something or leaves the ice; an encounter on the way is kept in
// g_cmnPartyInfo (unk_fc, unk_100, unk_104) and the slide goes on after the battle
struct DqvTownAction18 : cmn::ActionBase {       // vtable 0x02150BEC
    int collActionFlag_;                        // 0x04
    int count_;                                 // 0x08  frames on the ice
    dss::Fix32Vector3 startPos_;                // 0x0C
    int stop_;                                  // 0x18
    virtual int setup();
    virtual void execute();
    virtual int update();
    int unkfunc_dqv_0212f84c();                 // on a surface of type 0xE: the next action or -1
};

// DQV: a rail point of action 19 (the minecart rails; built with no flags)
struct DqvTownAction19Record {
    short uid_;                                 // 0x00  its surface (0x130000 + uid_), or its switch (data_020f0b2c)
    short links_[3];                            // 0x02  the points it joins (999: none)
    short next_;                                // 0x08  the way on from a dead end (999: none)
    short way_;                                 // 0x0A  a switch's way
    short count_;                               // 0x0C  links_ in use
    dss::BitFlag<unsigned short> flag_;         // 0x0E  1 shake, 2 jump, 4 switch, 8 dust, 0x80 sparks, 0x100/0x200 slower, 0x400 rolling sound
    short exit_;                                // 0x10  the map link at the end (with mapNo_)
    short mapNo_;                               // 0x12  0: the cart stays on this map
    void unkfunc_dqv_0212b120();                // empty
    void unkfunc_dqv_0212b148(short uid, short flag, short exit, short mapNo);
    void unkfunc_dqv_0212b164(short link);      // joins a point
    void unkfunc_dqv_0212b194(int prev);        // the switch's way away from prev
    void unkfunc_dqv_0212b1c4();                // throws its switch
};

// DQV: a cart on the rails (data_020f0b40, data_020f0b28 of them)
struct DqvTownRailCart {
    short uid_;                                 // 0x00  its map object
    short mapNo_;                               // 0x02
    dss::Fix32Vector3 pos_;                     // 0x04
    short rotY_;                                // 0x10
    void setPos(dss::Fix32Vector3& pos) { pos_ = pos; }       // our names
    void setRotY(short rot) { rotY_ = rot; }
    void setMapNo(short mapNo) { mapNo_ = mapNo; }
};
extern int data_020f0b28;
extern DqvTownRailCart data_020f0b40[];

// DQV: the rails' switch (main 0x02041D70, 0x02041D80)
struct DqvTownRailSwitch {
    int unk_00;                                 // 0x00
    int uid_;                                   // 0x04
    int state_;                                 // 0x08
    int uids_[2];                               // 0x0C
    void unkfunc_dqv_02041d14();                // resets it
    int unkfunc_dqv_02041d30();                 // 1: thrown
    int isUid(int uid);
    void change(int flag);
};
extern DqvTownRailSwitch data_020f0b2c;

// DQV: action 19's rails (TownSystem::terminate calls unkfunc_dqv_0212bf64)
struct DqvTownUnk0212bf64 {
    int first_;                                 // 0x00  the map's first record in dq5ds_truck_rail.dat
    int count_;                                 // 0x04  records_ in use
    int unk_08;                                 // 0x08  a cart passed by (unkfunc_dqv_0212b6fc)
    DqvTownAction19Record records_[160];        // 0x0C
    DqvTownAction19Record* getRecord(int index) { return &records_[index]; }   // our name
    void unkfunc_dqv_0212b204();                // loads the rail points
    int unkfunc_dqv_0212b614(int uid);          // a point's index (999: none)
    int unkfunc_dqv_0212b640(int index, int prev);                // the next point (999: none)
    int unkfunc_dqv_0212b6fc(dss::Fix32Vector3& pos);             // a cart near pos (0: none)
    void unkfunc_dqv_0212b798(int index, dss::Fix32Vector3& pos, dss::Fix32Vector3& out);  // the point's place
    DqvTownRailCart* unkfunc_dqv_0212b8d8(int uid);               // the cart of a map object
    int unkfunc_dqv_0212b910(dss::Fix32Vector3& pos);             // the point nearest pos
    void unkfunc_dqv_0212b9b8(int uid, int mapNo);                // a cart: kept, put back or hidden
    void unkfunc_dqv_0212bae4();                // the map's carts
    void unkfunc_dqv_0212bbf0(int uid, int prev, int objA, int stateA, int objB, int stateB);  // a switch object pair
    void unkfunc_dqv_0212bcd4(int obj);         // throws the pairs of an object
    void unkfunc_dqv_0212bd20();                // the switches and goals into data_020d4678
    void unkfunc_dqv_0212bf64();
};

// DQV: riding a minecart on rails (vtable 0x02150720)
struct DqvTownAction19 : cmn::ActionBase {
    DqvTownUnk0212bf64 unk_04;                  // 0x004
    dss::Fix32Vector3 dir_;                     // 0xC90
    int state_;                                 // 0xC9C
    int frame_;                                 // 0xCA0
    int index_;                                 // 0xCA4  the rail point
    int prevIndex_;                             // 0xCA8
    int uid_;                                   // 0xCAC  the cart's map object
    int switchState_;                           // 0xCB0
    int jump_;                                  // 0xCB4
    int reverse_;                               // 0xCB8
    int dust_;                                  // 0xCBC
    int frames_;                                // 0xCC0
    cmn::MoveBase unk_cc4;                      // 0xCC4
    int unk_d14[2];                             // 0xD14
    dss::Fix32Vector3 unk_d1c;                  // 0xD1C
    int objUid_;                                // 0xD28  0x1F5
    int moveUid_;                               // 0xD2C  a second cart
    int moveIndex_;                             // 0xD30  its next point
    int movePrev_;                              // 0xD34
    int unk_d38;                                // 0xD38  the second cart moves
    cmn::MoveBase unk_d3c;                      // 0xD3C
    dss::Fix32Vector3 unk_d8c;                  // 0xD8C
    int riseupId_;                              // 0xD98
    int seRoll_;                                // 0xD9C  sound 0x47B on
    int seBrake_;                               // 0xDA0  sound 0x47D on
    int seRun_;                                 // 0xDA4  sound 0x47A on
    int unk_da8;                                // 0xDA8
    int unk_dac;                                // 0xDAC

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual void unkVirtual_0c();
    void unkfunc_dqv_0212a340();                // a rail point's effects
    int unkfunc_dqv_0212a63c();                 // the sparks' sprite
    int unkfunc_dqv_0212a6d0();                 // 1: jumps
    void unkfunc_dqv_0212a7b0(int uid, int index, int prev);   // moves the second cart on
    void unkfunc_dqv_0212a844();
    void unkfunc_dqv_0212a8d8();                // gets on the rails
    void unkfunc_dqv_0212a980(int index, dss::Fix32 speed);    // on to a point
    void unkfunc_dqv_0212aa34();                // the end of the rails
    void unkfunc_dqv_0212af30();                // gets off at the end
    int unkfunc_dqv_0212b050();                 // 1: starts (then unkfunc_dqv_0212b090)
    void unkfunc_dqv_0212b090();
};

// DQV: action 20's four members' base (ov001 0x0212E2E4-0x0212E640, vtable
// 0x02150B0C): a range of map uids (unk_08 to unk_0c, or a surface type's
// hits), what to do with them (flags_) and which were done (flag_)
struct DqvTownUnk0212e2e4 {
    int flags_;                                 // 0x04  1 erase the collision, 2 reset it, 4 animate, 8 kept in data_020d432c,
                                                //       0x10 by surface, 0x20 mark the surface, 0x40 action 20, 0x80 once,
                                                //       0x100 done, 0x200 once per uid, 0x400 hidden at first, 0x800 fall
    int unk_08;                                 // 0x08  the first map uid
    int unk_0c;                                 // 0x0C  the last
    int unk_10;                                 // 0x10  the surface type (flag 0x10)
    status::GameFlag flag_;                     // 0x14  done, by uid % 100

    DqvTownUnk0212e2e4();
    virtual void unkVirtual_00(int uid);        // the object's state once done
    virtual void unkVirtual_04() {}             // each frame
    virtual int unkVirtual_08() { return 1; }   // 1: done
    virtual void unkVirtual_0c(int uid) = 0;    // starts
    bool checkFlag(int flag) { return (flags_ & flag) ? true : false; }
    void unkfunc_dqv_0212e314();                // the uids' states at setup
    int unkfunc_dqv_0212e41c();                 // the uid under the player starts: the next action or -1
    int unkfunc_dqv_0212e4b0(int uid, int surface);
    void unkfunc_dqv_0212e630(int first, int last, int surfaceType, int flags);
};

struct DqvTownUnk02150ac4 : DqvTownUnk0212e2e4 {     // vtable 0x02150AC4
    virtual void unkVirtual_0c(int uid);
};

struct DqvTownUnk02150adc : DqvTownUnk0212e2e4 {     // vtable 0x02150ADC
    virtual void unkVirtual_0c(int uid);
};

struct DqvTownUnk02150aac : DqvTownUnk0212e2e4 {     // vtable 0x02150AAC
    int unk_94;                                 // 0x94  frames since it started
    virtual void unkVirtual_00(int uid);
    virtual int unkVirtual_08();
    virtual void unkVirtual_0c(int uid);
};

struct DqvTownUnk02150a94 : DqvTownUnk0212e2e4 {     // vtable 0x02150A94
    virtual void unkVirtual_00(int uid);
    virtual void unkVirtual_0c(int uid);
};

// DQV: up to five map object handlers; the one the player starts runs until
// it is done, then the action goes on to the action unkfunc_dqv_0212e210 was given
struct DqvTownAction20 : cmn::ActionBase {       // vtable 0x02150AF4
    DqvTownUnk0212e2e4* list_[5];               // 0x04
    int current_;                               // 0x18
    int next_;                                  // 0x1C
    DqvTownUnk02150ac4 unk_20;                  // 0x20
    DqvTownUnk02150adc unk_b4;                  // 0xB4
    DqvTownUnk02150aac unk_148;                 // 0x148
    DqvTownUnk02150a94 unk_1e0;                 // 0x1E0
    virtual int setup();
    virtual void execute();
    virtual int update();
    int unkfunc_dqv_0212e210(int next);         // a handler starts: its result (the action next), or -1
    void add(DqvTownUnk0212e2e4* handler);
};

// DQV: 0x1474 long, TownPlayerManager's +0x26BC; the actions are members
// (DQIV: singletons) and there are 21 (vtable 0x021519E8, code at ov001
// 0x02143AD0-0x021441D0)
struct TownPlayerAction : cmn::PlayerAction {
    TOWN_PLAYER_ACTION_TYPE actionType_;        // 0x0C
    int unk_10;                                 // 0x10  DQV
    cmn::ActionBase* action_[21];               // 0x14  DQV: 21 (DQIV 16)
    int allShadowReset_;                        // 0x68
    char charaShadowStay_[8];                   // 0x6C
    TownActionWalk walkAction_;                 // 0x074  action 0
    TownDoorAction doorAction_;                 // 0x0C4  action 10
    TownFallAction fallAction_;                 // 0x1AC  action 3
    TownIkadaAction2 ikadaAction_;              // 0x1DC  action 9
    TownKaidanAction2 kaidanAction_;            // 0x210  action 5
    TownSubeAction subeAction_;                 // 0x2E8  action 2
    TownRopeAction2 ropeAction_;                // 0x328  action 1
    TownShipAction2 shipAction_;                // 0x344  action 8
    TownActionRura ruraAction_;                 // 0x3B8  action 11
    TownActionRuraFailed ruraFailedAction_;     // 0x3DC  action 12
    DqvTownAction13 action13_;                  // 0x408
    DqvTownAction14 action14_;                  // 0x414
    DqvTownAction16 action16_;                  // 0x41C
    DqvTownAction15 action15_;                  // 0x42C
    DqvTownAction18 action18_;                  // 0x434
    DqvTownAction19 action19_;                  // 0x450
    DqvTownAction20 action20_;                  // 0x1200

    static const dss::Fix32 collR;
    static const dss::Fix32 collRR;
    static const dss::Fix32 coll2RR;
    static const dss::Fix32 walkSpeed;
    static const dss::Fix32 surfaceR;
    static const dss::Fix32 rageSurfaceR;
    static const dss::Fix32 objectR;
    static const dss::Fix32 fixR;
    static const dss::Fix32 ropeSpeed;
    static const dss::Fix32 fallH;
    static const dss::Fix32 bumpH;
    static const dss::Fix32 kaidanR;
    static const dss::Fix32 shipR;
    static const dss::Fix32 shipCollR;
    static const dss::Fix32 getDownL;
    static const dss::Fix32 shipSpeed;
    static const dss::Fix32 ikadaR;
    static const dss::Fix32 getOnOffSpeed;
    static const dss::Fix32 shipCtrLen;
    static const dss::Fix32 walkCtrLen;
    static const dss::Fix32 ruraSpeed;
    static const dss::Fix32 talkR;
    static const dss::Fix32 talkRR;                         // DQV
    static const dss::Fix32 townCharaR;
    static const dss::Fix32 townCharaPreR;
    static const dss::Fix32 changePreR;

    TownPlayerAction();
    ~TownPlayerAction();
    void setup();
    void cleanup();
    void checkAbortPos();
    void execute();                             // DQV: the action's execute (DQIV: execute's first half)
    void update();                              // DQV: the action's update, the next action
    virtual void unkfunc_0213c9b4();
    virtual void unkfunc_0213c9b0();
};
