#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 25, DQV's own; the names are ours): the tag mode
// (surechigai) envoy's menus. They live in ov019.

// entering the envoy's name and greeting
struct DqvEnvoyEditMenu : menu::MenuBase {
    int fromMenu_;                              // 0x1C  1: opened from the menu, not by talking
    int talking_;                               // 0x20  1 while the greeting is shown
    short envoy_;                               // 0x24  the envoy's surechigai record
    char text_[0x88];                           // 0x26  the greeting before editing
    signed char mode_;                          // 0xAE
    signed char kind_;                          // 0xAF  0 the name, 1 the greeting, 2 done
    menu::MenuItem menuItem_;                   // 0xB0  (none of the functions reads it)
    CursorMoveGridLoop navigator_;              // 0x114 (the object is 0x120 bytes)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
};

// choosing the envoy's look (pages of eight) and a six-digit number
struct DqvEnvoyLookMenu : menu::MenuBase {
    short envoy_;                               // 0x1C  the envoy's surechigai record
    signed char mode_;                          // 0x1E  0 the look, 1 the number, 2-4 asking
    int number_;                                // 0x20  0 to 999999
    int byTalk_;                                // 0x24  1: opened by talking
    int shifted_;                               // 0x28  1: the capture offset is to be shifted
    menu::MenuItem menuItem_;                   // 0x2C
    CursorMoveGridLoop cursor_;                 // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void select();
};

// the tag mode counter: five choices
struct DqvSurechigaiRootMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C  the choice, 5 none
    int again_;                                 // 0x20  1: ask the counter's question again
    menu::MenuItem menuItem_;                   // 0x24
    CursorMoveGridLoop cursor_;                 // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void select();
};

// choosing the object the envoy carries (data_020f0ed8.unk_14b8: 1 when owned)
struct DqvEnvoyObjectMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C  1 chosen, 2 leaving
    int again_;                                 // 0x20  1: say the question again
    int byTalk_;                                // 0x24  1: opened by talking
    menu::MenuItem menuItem_;                   // 0x28
    CursorMoveGridLoop cursor_;                 // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// the envoys who came (pages of eight), and sending one away
struct DqvEnvoyListMenu : menu::MenuBase {
    int asking_;                                // 0x1C  1 while asking about one
    unsigned char count_;                       // 0x20  how many came
    menu::MenuItem menuItem_;                   // 0x24
    CursorMoveGridLoop cursor_;                 // 0x88
    int removing_;                              // 0x94  1: opened to send one away
    int step_;                                  // 0x98  0 choosing, 1 asking, 2 none left

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
};

// an envoy's greeting where it stands in town
struct DqvEnvoyGreetingMenu : menu::MenuBase {
    int town_;                                  // 0x1C  the town's index in data_020f2490
    int place_;                                 // 0x20  the town's unk_00 (0x27C: your own envoy)
    int item_;                                  // 0x24  the town's specialty, 0 none
    menu::MenuItem menuItem_;                   // 0x28
    CursorMoveGridLoop cursor_;                 // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setGreeting(int envoy);
};

extern DqvEnvoyEditMenu data_ov019_0218616c;
extern DqvEnvoyLookMenu data_ov019_02185900;
extern DqvSurechigaiRootMenu data_ov019_02184d4c;
extern DqvEnvoyObjectMenu data_ov019_021854d4;
extern DqvEnvoyListMenu data_ov019_02185864;
