#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V: the sugoroku (T 'n' T board) materiel menus of overlay 28
// (DQV's own; the names are ours). Their objects are in ov019 (the window
// manager's: the board menu 0x021842A8, the second 0x0218483C, the bag-full
// menu 0x02184F08).

// the board menu: four choices (0 and 1 end the menu and say which in
// data_020de37c, 2 opens the second menu, 3 asks YES/NO)
struct DqvSugorokuMenu : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// the second menu: two choices and a page (0-4) the first one turns
struct DqvSugorokuMenu2 : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;      /* 0x80 */
    signed char page_;                  /* 0x8C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// the bag-full menu: an item found on the board goes to the hero; with a
// full bag of twelve, YES/NO swaps one for it (state_: 0 asking to keep it,
// 1 leaving it, 2 asking to swap, 4 done)
struct DqvSugorokuMenu3 : menu::MenuBase
{
    short item_;                        /* 0x1C  the item found (its riseup type) */
    short wait_;                        /* 0x1E  frames of the fanfare */
    signed char state_;                 /* 0x20 */
    menu::MenuItem menuItem_;           /* 0x24 */
    CursorMoveGridLoop navigator_;      /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();  // YES
    void selectNo();  // NO
};

extern DqvSugorokuMenu data_ov019_021842a8;
extern DqvSugorokuMenu2 data_ov019_0218483c;

// ov019's (MenuTemplate_materiel.cpp, MaterielMenuScreens.cpp)
void unkfunc_dqv_ov019_0217d7c8(menu::MenuItem* menuitem, int active);
void unkfunc_dqv_ov019_0217c518();
void unkfunc_dqv_ov019_0217c520(int mode);
