#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQV: a menu that takes queued message ids one at a time and splits each
// into four lines (src/main/menu/DqvMessageQueueMenu.cpp; the object, 0x020A2C3C,
// is built in MenuAPI's static init). Not in DQIV; the name is ours.
struct DqvMessageQueueMenu : menu::MenuBase {
    int queue_[8];                              // 0x1C  message ids waiting (0: none)
    int unk_3c;
    int msgId_;                                 // 0x40  the message shown (0: none)
    char line_[4][0x100];                       // 0x44
    int lineCount_;                             // 0x444
    int unk_448;                                // 0x448
    int unk_44c;                                // 0x44C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void nextMessage();                         // the next queued message, or OK when none is left
};
