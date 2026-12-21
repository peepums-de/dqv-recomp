#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 24, DQV's own): the tag mode menus. The names are
// ours; ov019's window manager builds one of each (the same overlay slot
// holds ov023's inn menu). Declared in the reverse of DQV's vtable order.

// what tag mode brought back: the people met, then each item received
struct DqvTagModeResultMenu : menu::MenuBase {
    int mode_;                                  // 0x1C
    int unk_20;                                 // 0x20
    int hasItems_;                              // 0x24
    int index_;                                 // 0x28

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    int checkMessage();
    void execMode();
};

// the tag mode menu: four commands (start, the report, the explanation, quit)
struct DqvTagModeMenu : menu::MenuBase {
    menu::MenuItem item_;                       // 0x1C
    int mode_;                                  // 0x80

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    int checkMessage();
    void execMode();
    void execInput();
    void selectCommand();
};
