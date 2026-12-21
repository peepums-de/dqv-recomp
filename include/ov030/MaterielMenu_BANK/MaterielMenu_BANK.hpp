#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQV: the bank (overlay 30). DQV holds up to 99999000 gold in thousands,
// keeps the bank's money in the menus, and takes its messages from the
// bank_message table (BankMessageData), 0 for none. DQV's file order is
// DRAW, PUTIN, ROOT.

// paying in
struct MaterielMenu_BANK_PUTIN : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */
    unsigned int bankMoney_;            /* 0x8C */
    int money_;                         /* 0x90  the amount chosen */
    signed char mode_;                  /* 0x94  0 ask, 1 choose, 2 fill the bank?, 3 leave */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void bankUpdate();
    void bankPutin();
    void cancelPutin();
    void showMessage(int message1, int message2);
};

struct MaterielMenu_BANK_ROOT : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */
    signed char mode_;                  /* 0x8C  0 greet, 1 choose, 2 leave */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void closeBank();
    int getMessage(int index);
};

// drawing out
struct MaterielMenu_BANK_DRAW : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */
    unsigned int bankMoney_;            /* 0x8C */
    int money_;                         /* 0x90  the amount chosen */
    signed char mode_;                  /* 0x94  0 ask, 1 choose, 2 leave */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void bankUpdate();
    void bankDraw();
    void cancelDrawfrom();
    void showMessage(int message1, int message2);
};

// all three live in ov019 with the other materiel menus
extern MaterielMenu_BANK_PUTIN gMaterielMenu_BANK_PUTIN;
extern MaterielMenu_BANK_DRAW gMaterielMenu_BANK_DRAW;
extern MaterielMenu_BANK_ROOT gMaterielMenu_BANK_ROOT;
