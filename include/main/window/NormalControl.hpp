#pragma once
#include "main/window/InputControl.hpp"

namespace window {
    struct NormalControl : InputControl {
        enum {
            CONTROL_NORMAL = 0,
            CONTROL_NPC_MESSAGE = 1,
            CONTROL_PARTY_TALK = 2,
        };

        int state_;                             // 0x08

        // DQV: no messages, map, shop list, menu or NPC pulling here any more
        ~NormalControl();                       // DQV: ARM, after getPhase
        virtual void execute();
        virtual int getPhase();
        virtual void setup();
        void executePlayer();
        void checkCamera();
    };

    extern NormalControl g_NormalControl;       // DQV: 0x020A2A48
}
