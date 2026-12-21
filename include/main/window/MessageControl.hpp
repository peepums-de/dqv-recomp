#pragma once
#include "main/window/InputControl.hpp"

namespace window {
    struct MessageControl : InputControl {
        enum {
            MESSAGE = 0,
            CLOSE_WAIT = 1,
            CLOSED = 2,                         // DQV
        };

        int back_;                              // 0x08

        MessageControl();
        ~MessageControl();                      // DQV: ARM, after getPhase
        virtual void execute();
        virtual int getPhase();
        virtual void setup();
        void unkfunc_dqv_0201918c();            // DQV: setup()
        // DQV: MenuAPI's message calls
        void openMessage(int message, int count);
        void openCommonMessage();
        void addCommonMessage(int message);
        void waitCommonMessage();
        void clearCommonMessage();
        void addMessageSerial(int message);
    };

    extern MessageControl g_MessageControl;     // DQV: 0x020A2A30
}
