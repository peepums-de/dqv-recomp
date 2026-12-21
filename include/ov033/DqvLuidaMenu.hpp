#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 33, DQV's own; the names are ours): Luida's place,
// where members join and leave the party. The root menu (add, remove, view,
// quit) opens one list each; removing asks once more. Messages are records of
// the luida_message table (LuidaMessageData). All five live in ov019.

// the party's members, one by one (view)
struct DqvLuidaViewMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C  1: the member's details
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop navigator_;              // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
    void updateSE();
    void leave();
};

// the members waiting at the bar (add)
struct DqvLuidaAddMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop navigator_;              // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void leave();
    int getMessage(int index);
    void setJoinFlags(int chara);
};

// the party's members (remove)
struct DqvLuidaRemoveMenu : menu::MenuBase {
    signed char mode_;                          // 0x1C
    menu::MenuItem menuItem_;                   // 0x20
    CursorMoveGridLoop navigator_;              // 0x84

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getMessage(int index);
};

// Luida herself
struct DqvLuidaMenu : menu::MenuBase {
    int chosen_;                                // 0x1C  1: open the command's list after the message
    signed char mode_;                          // 0x20
    signed char command_;                       // 0x21  the command to start on
    menu::MenuItem menuItem_;                   // 0x24
    CursorMoveGridLoop navigator_;              // 0x88

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectAdd();
    void selectRemove();
    void selectView();
    void selectQuit();
    int getMessage(int index);
    void showMessage(int message1, int message2);
};

// removing a member: are you sure?
struct DqvLuidaRemoveCheckMenu : menu::MenuBase {
    unsigned char unk_1c[4];
    signed char mode_;                          // 0x20
    signed char slot_;                          // 0x21  the member's place in the party
    signed char chara_;                         // 0x22  the member
    char unk_23;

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

extern DqvLuidaViewMenu data_ov019_021845fc;
extern DqvLuidaAddMenu data_ov019_02184a7c;
extern DqvLuidaRemoveMenu data_ov019_02184b9c;
extern DqvLuidaMenu data_ov019_02184f9c;
extern DqvLuidaRemoveCheckMenu data_ov019_02183ef4;

// the Luida menus' helpers in main and ov019
extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
void drawMemberList(int page, int maxPage, int a, int b);   // draws a member list
