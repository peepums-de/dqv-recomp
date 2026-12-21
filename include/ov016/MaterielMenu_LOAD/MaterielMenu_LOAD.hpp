#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "main/menu/CatalogView.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"

// DQV: the load menu (overlay 36; DQIV's was in overlay 16). DQV asks before
// resuming the quick save (resumeItem_ instead of DQIV's sex choice), waits a
// moment after deleting a diary, and keeps the quick save's slot too.
struct MaterielMenu_LOAD : menu::MenuBase
{
    enum LOAD_STATUS {
        LOAD_MODESELECT = 0,
        LOAD_RESUMECHECK = 1,
        LOAD_RESUME = 2,
        LOAD_DATACHECK = 3,
        LOAD_DATASELECT = 4,
        LOAD_ISOVERLOAD = 5,
        LOAD_NAMEEDIT = 6,
        LOAD_WRITECHECK = 7,
        LOAD_DELETECHECK = 8,
        LOAD_DELETE = 9,
        LOAD_LOADCHECK = 10,
        LOAD_BLANK = 11,
        LOAD_END = 12
    };
    static const int ROOT_RESUME_COUNT;
    static const int ROOT_COUNT;
    static int activeDiaryNo_;

    menu::MenuItem rootItem_;           /* 0x1C */
    menu::MenuItem dataItem_;           /* 0x80 */
    menu::MenuItem resumeItem_;         /* 0xE4 */
    CursorMoveGridLoop navigator_;      /* 0x148 */
    LOAD_STATUS status_;                /* 0x154 */
    int menuMode_;                      /* 0x158  0 load, 1 new, 2 delete, 3 resume */
    int messageCounter_;                /* 0x15C */
    int recent_;                        /* 0x160  the diary written last */
    int empty_;                         /* 0x164  the first empty diary (3: none) */
    int country_;                       /* 0x168 */
    DiaryInfo diary_[3];                /* 0x16C */
    DiaryInfo resumeDiary_;             /* 0x1B4  the quick save */
    profile::CatalogView* catalogview_; /* 0x1CC */
    int killResult_;                    /* 0x1D0 */
    int makeResult_;                    /* 0x1D4 */
    int wait_;                          /* 0x1D8  frames before the next step */
    int resume_;                        /* 0x1DC */
    int frame_;                         /* 0x1E0 */
    int deleteWait_;                    /* 0x1E4 */
    int deleteCount_;                   /* 0x1E8 */
    int deleted_;                       /* 0x1EC */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void rootUpdate();
    void resumeUpdate();
    void dataSelectUpdate();
    bool updateActiveDiary();
    bool deleteDiary();
    bool makeDiary();
    void changeStatus(LOAD_STATUS status);
    void closeMessage();
};

extern MaterielMenu_LOAD gMaterielMenu_LOAD;
