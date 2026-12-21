#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V (overlay 35, DQV's own; the names are ours): the specialty
// goods (meisanhin). A town's keeper gives its specialty (data_020f2490);
// the catalogue lists the 28 goods in pages of 16 and tells what each is
// (MeisanhinData) once it has been collected. Declared in the reverse of
// DQV's vtable order.

// the catalogue's goods
struct DqvMeisanhinListMenu : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int showInfo_;                              // 0x8C  1: choosing tells what the goods are

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    int isCollected(int index);
    void showInfo();
};

// the catalogue's pages
struct DqvMeisanhinPageMenu : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// a town's specialty, given by its keeper
struct DqvMeisanhinMenu : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    short item_;                                // 0x8C  0: the town has none left
    signed char mode_;                          // 0x8E
    signed char town_;                          // 0x8F
    signed char wait_;                          // 0x90  frames before input (-1: none)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    void selectYes();
    void selectNo();
};

// all three live in ov019 with the other materiel menus
extern DqvMeisanhinPageMenu data_ov019_02184190;
extern DqvMeisanhinListMenu data_ov019_02184c2c;
