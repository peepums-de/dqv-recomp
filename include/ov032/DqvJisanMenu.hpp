#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 32, DQV's own; the names are ours): the monster
// keeper's menus ("jisan", his messages in JisanMessageData). They live in ov019.

// DQV: not named yet (getSack: 0x0209D80C)
struct DqvUnk0209d80c {
    unsigned char unk_00[0x448];
    int unk_448;                                // 0x448  1: the hero's name was changed
};
extern "C" DqvUnk0209d80c* getSack();

#include "main/global/DqvUnk020ef330.hpp"

// the keeper's main menu: leave, take back, view, part with, rename, quit
struct DqvJisanMenu : menu::MenuBase {
    int chosen_;                                // 0x1C  1: open the command's menu when the message closes
    signed char mode_;                          // 0x20  0 greeting, 1 choosing
    signed char command_;                       // 0x21  the cursor's command on opening
    menu::MenuItem menuItem_;                   // 0x24
    CursorMoveGridLoop cursor_;                 // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
    void showMessages(int count, int message1, int message2, int message3);
    void selectLeave();
    void selectTake();
    void selectView();
    void selectFarewell();
    void selectRename(int rename);
};
extern DqvJisanMenu data_ov019_021850c4;

// renaming a party member (the hero: -1)
struct DqvJisanRenameMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    short chara_;                               // 0x1E  the member's character, 0 the hero
    menu::MenuItem menuItem_;                   // 0x20  (none of the functions reads it)
    CursorMoveGridLoop navigator_;              // 0x84  (the object is 0x90 bytes)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void setCharaMacro();
    int getMessage(int index);
    void showMessage(int message1, int message2, int message3, int yesNo);
};

// choosing the member to rename (5000 gold; the hero first, then the stored
// members other than characters 0x10, 0x11, 0x3A, 0x3B and 0x52)
struct DqvJisanMemberMenu : menu::MenuBase {
    short count_;                               // 0x1C  the list's length
    signed char mode_;                          // 0x1E
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop cursor_;                 // 0x84
    short members_[81];                         // 0x90  -1 the hero, else the stored member

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    int getMessage(int index);
};

// leaving a party member with the keeper
struct DqvJisanLeaveMenu : menu::MenuBase {
    short chara_;                               // 0x1C  the member
    signed char mode_;                          // 0x1E
    signed char slot_;                          // 0x1F  the member's place in the party

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
    void selectYes();
    void selectNo();
    void removeMember();
    void afterRemove();
    void leave();
};

// taking a member back from the keeper
struct DqvJisanTakeMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop cursor_;                 // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void select();
    void leave();
    int getMessage(int index);
};

// parting with a kept member for good (their items go to the bag)
struct DqvJisanFarewellMenu : menu::MenuBase {
    int message1_;                              // 0x1C  the farewell's two messages
    int message2_;                              // 0x20
    short member_;                              // 0x24
    signed char mode_;                          // 0x26
    menu::MenuItem menuItem_;                   // 0x28
    CursorMoveGridLoop cursor_;                 // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void selectNo();
    void leave();
    int getMessage(int index);
};

// choosing the party member to leave with the keeper
struct DqvJisanLeaveListMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop cursor_;                 // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
};

// viewing the members the keeper has (mode 1: one member's details)
struct DqvJisanViewMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop cursor_;                 // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
    void updateSE();
};

// a newcomer joins a full party: choosing who goes to the keeper (the
// newcomer itself first when it is one of the keeper's own, 18 and up)
struct DqvJisanSwapMenu : menu::MenuBase {
    int members_[8];                            // 0x1C  999: the newcomer
    short newcomer_;                            // 0x3C  0 none
    signed char mode_;                          // 0x3E
    signed char count_;                         // 0x3F
    menu::MenuItem menuItem_;                   // 0x40
    CursorMoveGridLoop cursor_;                 // 0xA4

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getNewcomerName();
};

extern DqvJisanRenameMenu data_ov019_0218471c;
extern DqvJisanMemberMenu data_ov019_0218628c;
extern DqvJisanLeaveMenu data_ov019_02183e54;
extern DqvJisanLeaveListMenu data_ov019_02184b0c;
extern DqvJisanTakeMenu data_ov019_02184cbc;
extern DqvJisanFarewellMenu data_ov019_0218543c;
extern DqvJisanViewMenu data_ov019_021844dc;
