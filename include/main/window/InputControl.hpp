#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace window {
    enum {
        PHASE_NORMAL = 1,
        PHASE_SHOPMENU = 2,
        PHASE_MENU = 4,
        PHASE_MESSAGE = 8,
        PHASE_MAP = 16,
        PHASE_SHOPLIST = 32,
        PHASE_EVENT = 64,
        PHASE_GLOBALMAP = 128,
        PHASE_PARTY_TALK = 256,
    };

    struct InputControl {
        virtual void execute() = 0;
        virtual int getPhase() = 0;
        virtual void setup() = 0;

        int state_;                             // 0x04

        // DQV: of the phase statics only prev_ and next_ are left (DQIV's
        // initialize, setNextPhase, goNext and isNext are gone; the shop
        // list reads prev_) and no icons (setupIcon is empty)
        static int prev_;
        static int next_;

        InputControl();
        ~InputControl();
        void playerLock(bool flag);
        bool isPlayerLock();
        void setupIcon();
    };
}

