#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// DQV: the inn (overlay 23; DQIV's was overlay 24). The price is asked with
// the greeting, the night's healing comes after the fade, and the messages
// are records of the inn_message table (InnMessageData), 0 for none.
struct MaterielMenu_INN_ROOT : menu::MenuBase
{
    int unk_1c;                 /* 0x1C  which of a record's messages */
    int showMoney_;             /* 0x20 */
    short innCharge_;           /* 0x24 */
    signed char mode_;          /* 0x26 */
    signed char fadeMode_;      /* 0x27 */
    signed char extraInnType_;  /* 0x28 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectYes();
    void checkMoney();
    void fadeEffect();
    void showMessage(int message1, int message2);
    void revivalParty();
};

extern MaterielMenu_INN_ROOT gMaterielMenu_INN_ROOT;
