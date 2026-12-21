#pragma once
#include "globaldefs.h"
#include "main/cmn/ActionBase.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"

// Dragon Quest V (ov005): the base of the world map player's eight move types
// (DqvFieldPlayer::actions_; vtable 0x02136390). update returns the next move
// type, -1 to stay. DQIV's FieldPlayer kept the walk, the ship and the balloon
// in one class; DQV split them into actions and kept FieldPlayer's members as
// this class's statics (src/ov005/fld/DqvFieldAction.cpp).
struct DqvFieldAction : cmn::ActionBase {
    int dir_;                                   // 0x04  the direction moved this frame, -1 none
    int prevDir_;                               // 0x08  last frame's
    char collFlag_[4];                          // 0x0C  up, right, down, left: the side's line is collLength's

    virtual int unkvirt_10();                   // 0x10  0x0212BC90: the player may get off here
    virtual int unkvirt_14() = 0;               // 0x14

    void move(dss::Fix32 speed, dss::Fix32 xSpeed, dss::Fix32 ySpeed);                 // DQIV's FieldPlayer::move
    bool searchObject(dss::Fix32Vector3& searchPos, dss::Fix32 dr);                     // DQIV's
    void unkfunc_dqv_0212b0c8(int blkX, int blkY);                                      // signboards, the lines, playerFixMove
    void unkfunc_dqv_0212b2e4(int blkX, int blkY);                                      // the same with the bridges' lines
    void setCollLines(int blkX, int blkY, int collLength, int fixLength);       // DQIV's FieldPlayer::coll's lines
    void setBridgeCollLines(int blkX, int blkY, int collLength, int fixLength);       // ... on or by a bridge
    int getBridgeSide(int side, int worldNo);                                    // a bridge's side (the tile's texture)
    void balloonMove(dss::Fix32 speed, dss::Fix32 diagSpeed, int dirIdx);      // DQIV's FieldPlayer::balloonMove
    int checkGetOffButton();                                                         // A, B or Y: get off if unkvirt_10 lets it

    static const dss::Fix32 unk_02136360;       // 16.0
    static const dss::Fix32 unk_02136364;       // 3.0
    static const dss::Fix32 ySpeed;             // 1.0
    static const dss::Fix32 xSpeed;             // 1.0
    static const dss::Fix32 shipSearchR;        // 20.0
    static const dss::Fix32 Speed;              // 1.5
    static const dss::Fix32 balYSpeed;          // 1.5
    static const dss::Fix32 balXSpeed;          // 1.5
    static const dss::Fix32 balSpeed;           // 2.0
    static const dss::Fix32 unk_02136388;       // 2.0
    static const dss::Fix32 unk_0213638c;       // 2.0

    static int collSE_;                         // 0x02136DA0  (DQIV's FieldPlayer members)
    static int move_;                           // 0x02136DA4
    static dss::Fix32Vector3 speed_;            // 0x02136DA8
    static dss::Fix32Vector3 positionN_;        // 0x02136DB4
    static int blockType_[9];                   // 0x02136DC0
    static FieldCollInfo fieldCollInfo_;        // 0x02136DE4
};

// (declared in reverse: DQV's vtables of the three are in this order backwards)
// move type 0 (FieldPlayer + 0x30): the walk
struct DqvFieldAction0212cc50 : DqvFieldAction {
    int unk_10;                                 // 0x10

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_14();

    void walkCollision();                       // DQIV's FieldPlayer::walkCollision
    int checkShip();                            // DQIV's FieldPlayer::checkShip
};

// move type 1 (FieldPlayer + 0x44): the ship (state_ 1 boarding, 2 leaving, 3 sailing)
struct DqvFieldAction0212c354 : DqvFieldAction {
    int state_;                                 // 0x10
    int unk_14;                                 // 0x14  moved this frame
    int unk_18;                                 // 0x18  frames pushed against a shore

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_14();

    void boardShip();                // board the ship found
    void rideShip();                // aboard at once
    void sail();                // sail
    int checkGetDownShip(int blkX, int blkY, int dirIdx);   // DQIV's FieldPlayer::checkGetDownShip
    dss::Fix32Vector3* getShipPosition(int carrier);       // a ship's place
};

// move type 2 (FieldPlayer + 0x60): gMoveToTarget carries the player
// (unkfunc_dqv_0212c0c4 starts it), with an effect every 24 pixels while unk_14
struct DqvFieldAction0212be64 : DqvFieldAction {
    int unk_10;                                 // 0x10
    int unk_14;                                 // 0x14
    int unk_18;                                 // 0x18
    dss::Fix32Vector3 unk_1c;                   // 0x1C

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_14();

    int unkfunc_dqv_0212c0c4(int kind);
};

// FieldPlayer + 0x88, move type 6: riding carrier 2 (the manager's getCarrier(2));
// it rises over 8 frames (state_ 1), flies (3) and lands (4, 5)
struct DqvFieldAction02129324 : DqvFieldAction {
    int count_;                                 // 0x10  frames in the state
    int step_;                                  // 0x14
    int state_;                                 // 0x18
    dss::Fix32 speedRate_;                      // 0x1C  1.0

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_10();
    virtual int unkvirt_14();

    int canGetOff();                 // the player may get off here
    void start();
    void execMove();                // the move
};

// FieldPlayer + 0xA8, move type 5: carried by the sky castle (getCarrier(3)),
// the view zoomed out over 40 frames (FieldStage::setOffset)
struct DqvFieldAction0212999c : DqvFieldAction {
    int count_;                                 // 0x10
    int step_;                                  // 0x14
    int state_;                                 // 0x18
    dss::Fix32 speedRate_;                      // 0x1C  1.0

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_10();
    virtual int unkvirt_14() { return 0; }      // DQV's copy is ARM (0x02129E58)

    void start();
    void execMove();                // the move
};

// FieldPlayer + 0xC8, move type 7: carrier 4 (getCarrier(4))
struct DqvFieldAction02129e60 : DqvFieldAction {
    int centerX_;                               // 0x10  the landing circle's centre (fx32)
    int centerY_;                               // 0x14
    int angle_;                                 // 0x18  where on it the landing starts (0x2000 a direction)
    int unk_1c;                                 // 0x1C  the slide off: x, y
    int unk_20;                                 // 0x20
    int step_;                                  // 0x24
    int state_;                                 // 0x28
    dss::Fix32 speedRate_;                      // 0x2C  1.0

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_10();
    virtual int unkvirt_14();

    void start();
    void start2();
    void execMove(int dirIdx);      // the move (dirIdx -1: by the pad)

    static const dss::Fix32 s_cos45;            // 0.7071
};

// move type 3 (FieldPlayer + 0xF8): the Ranaruta spell, day and night swapped
// behind ScreenEffectManager's effect 5; update returns next_ when it ends
struct DqvFieldAction02128370 : DqvFieldAction {
    int next_;                                  // 0x10  the move type after it
    int unk_14;                                 // 0x14
    int unk_18;                                 // 0x18

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_14() { return 0; }

    void start(int next);
    int isEnd();
};

// FieldPlayer + 0x114: ScreenEffectManager's effect 3 (the travel door's), run
// backwards when reverse_; update returns move type 0 when it ends
struct DqvFieldAction02128440 : DqvFieldAction {
    int unk_10;                                 // 0x10
    int next_;                                  // 0x14
    int reverse_;                               // 0x18

    virtual int setup();
    virtual void execute();
    virtual int update();
    virtual int unkvirt_14();

    void start(int next, int reverse);
    int isEnd();
};
