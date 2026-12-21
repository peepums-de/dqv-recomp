#pragma once
#include "main/window/InputControl.hpp"

namespace window {
    struct ShopMenuControl : InputControl {
        enum {
            OPEN_SETUP = 0,
            OPEN_SETUP1 = 1,
            OPEN_SETUP2 = 2,
            OPEN_WAIT = 3,
            OPEN = 4,
            CLOSE_WAIT = 5,
            RELEASE_WAIT = 6,
            CLOSED = 8,                         // DQV: instead of DQIV's goNext
        };

        int menuType_;                          // 0x08

        ~ShopMenuControl();
        virtual void execute();
        virtual int getPhase();
        virtual void setup();
    };
}

extern window::ShopMenuControl data_020d9af0;    // DQV: the town and world map's shop menus (state_ 7 opens menuType_, 8 closed)
