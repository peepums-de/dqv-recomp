#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MaterielMenuPlayerControl.hpp"
#include "main/param/Param.hpp"

// DQV: the monster book's menus are in overlay 9 (the book), their
// objects in ov019 (gMaterielMenu_PICTUREBOOK_ROOT 0x0218468C,
// gMaterielMenu_PICTUREBOOK_DETAIL 0x02185280)
struct MaterielMenu_PICTUREBOOK_DETAIL : menu::MenuBase
{
    static const int MAX_MONSTER_NO = 209;      // DQIV's; DQV's checkPage still wraps at it
    static const int BOOK_COUNT = 202;          // DQV: the book's entries
    static const int MONSTER_COUNT_IN_PAGE = 16;

    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */
    short activeMonster_;               /* 0x8C  the book entry */
    short monsterNo_;                   /* 0x8E  its monster */
    int isOpen_;                        /* 0x90 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void checkPage(bool next);
};

struct MaterielMenu_PICTUREBOOK_ROOT : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    CursorMoveGridLoop navigator_;     /* 0x80 */
    signed char count_;                 /* 0x8C */
    signed char m_activeMonster;        /* 0x8D */
    signed char m_nowPage;              /* 0x8E */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool checkPage();
};

extern MaterielMenu_PICTUREBOOK_DETAIL gMaterielMenu_PICTUREBOOK_DETAIL;
extern MaterielMenu_PICTUREBOOK_ROOT gMaterielMenu_PICTUREBOOK_ROOT;
