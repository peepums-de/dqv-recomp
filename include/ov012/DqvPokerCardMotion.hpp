#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"

// Dragon Quest V: the poker cards' motions, a state machine DQIV's menus did
// by hand (their hopCard); ov012 0x02129BE0-0x0212A094
// (src/ov012/casino/DqvPokerCardMotion.cpp). The names are ours.
struct DqvPokerCardMotionBase {
    int end_;                                   // 0x04  1 when the motion ended (read once by isEnd)
    dss::Fix32 distance_;                       // 0x08  the cards' height
    int mode_;                                  // 0x0C  1: the double-up's cards (PokerManager's select cards)
    unsigned short angle_[5];                   // 0x10
    signed char gyre_[5];                       // 0x1A  frames into each card's motion
    signed char index_;                         // 0x1F  the card it moves

    virtual void start() = 0;
    virtual void execute() = 0;
    int isEnd();
    void hopCard(int index);
};

// a card turns over from its back (state 0)
struct DqvPokerCardDeal : DqvPokerCardMotionBase {
    int unk_20;                                 // 0x20

    virtual void start();
    virtual void execute();
};

// a card turns over from its face (state 1)
struct DqvPokerCardTurn : DqvPokerCardMotionBase {
    int unk_20;                                 // 0x20

    virtual void start();
    virtual void execute();
};

// the cards fade in or out (state 3)
struct DqvPokerCardFade : DqvPokerCardMotionBase {
    int unk_20;                                 // 0x20
    int fadeIn_;                                // 0x24
    unsigned char alpha_[5];                    // 0x28

    virtual void start();
    virtual void execute();
};

// a card slides to target_ (state 2)
struct DqvPokerCardSlide : DqvPokerCardMotionBase {
    signed char unk_20;                         // 0x20
    signed char direction_;                     // 0x21  3: to the left
    dss::Fix32Vector3 target_;                  // 0x24

    virtual void start();
    virtual void execute();
};

struct DqvPokerCardMotion {
    enum {
        STATE_DEAL = 0,
        STATE_TURN = 1,
        STATE_SLIDE = 2,
        STATE_FADE = 3,
        STATE_NONE = 4
    };

    DqvPokerCardMotionBase* motions_[4];        // 0x00
    int state_;                                 // 0x10
    DqvPokerCardDeal deal_;                     // 0x14
    DqvPokerCardTurn turn_;                     // 0x38
    DqvPokerCardSlide slide_;                   // 0x5C
    DqvPokerCardFade fade_;                     // 0x8C

    static DqvPokerCardMotion* getSingleton();
    void init();
    void execute();                             // a frame of the motion
    int isEnd();                                // 1 once, when the motion ended
    void setState(int state);
    void setIndex(int index);
    void setTarget(dss::Fix32Vector3 pos) { slide_.target_ = pos; }
};
