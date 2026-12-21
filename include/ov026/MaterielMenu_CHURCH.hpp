#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// Dragon Quest V: the church (overlay 26). DQIV's two menus
// (ref/dqiv/src/ov027/MaterielMenu_CHURCH), changed: DQV takes the messages
// from the church_message table (a priest's and a sister's), looks up the
// church in MapChurchData, and has no sex type in the menus.

struct MaterielMenu_CHURCH_MIRACLE : menu::MenuBase
{
    enum MIRACLE_STATUS {
        MIRACLE_FIRST = -2,
        MIRACLE_NONE = -1,
        MIRACLE_CHECK = 0,
        MIRACLE_CHECKOK = 1,
        MIRACLE_CHECKNG = 2,
        MIRACLE_NG = 3,
        MIRACLE_ISEND = 4,
        MIRACLE_SOUND = 5,
        MIRACLE_SOUNDEND = 6
    };

    menu::MenuItem menuItem_;           /* 0x1C */
    unsigned char unk_80[0x64];         /* 0x80 */
    CursorMoveGridLoop navigator_;      /* 0xE4 */
    int miracle_;                       /* 0xF0  0 revival, 1 antidote, 2 curse */
    int activeChara_;                   /* 0xF4 */
    int miracleStatus_;                 /* 0xF8 */
    int listPending_;                   /* 0xFC */
    int miracleAmount_[3];              /* 0x100 */
    int soundType_;                     /* 0x10C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void applyMiracle();
    void checkGold();
    bool messageUpdate();
    void setAmount();
    void selectMember();
    bool listUpdate();
    void selectRevival();
    void selectRevivalEnd();
    void selectAntidote();
    void selectAntiCurse();
    void selectGoldCheck();
    void selectCheckNG();
    void selectNG();
    int isMiracle(int index, int miracle);
    void payOutMiracle();
    void openRootMenu();
    int getMiracleMessage(int kind);
    int getMessage(int index);
};

struct MaterielMenu_CHURCH_ROOT : menu::MenuBase
{
    enum {
        MIRACLE_ORDER_REVIVAL = 0,
        MIRACLE_ORDER_ANTIDOTE = 1,
        MIRACLE_ORDER_ANTICURSE = 2
    };

    unsigned char unk_1c[0x64];         /* 0x1C */
    menu::MenuItem menuItem_;           /* 0x80 */
    int activeCommand_;                 /* 0xE4 */
    int unk_e8;                         /* 0xE8 */
    int timeType_;                      /* 0xEC */
    int churchType_;                    /* 0xF0 */
    int commandNum_;                    /* 0xF4 */
    int firstFlag_;                     /* 0xF8 */
    int listPending_;                   /* 0xFC */
    CursorMoveGridLoop navigator_;      /* 0x100 */

    static int s_priest;                // 1: a priest's messages (0: a sister's)
    static int s_sisterVoice;           // 1: the sister's voice (the church at map 0x27C)

    virtual void menuSetup();
    static void setupChurch();          // finds the church in MapChurchData
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool rootUpdate();
    bool commandUpdate();
    void selectEnd();
    void firstMessage();
    void oneMessage(int mess);
    static int getMessage(int index);
    static void setVoice();
};

// the experience each member needs for the next level (DQIV's ROOT::selectNextExp)
struct MaterielMenu_CHURCH_EXP : menu::MenuBase
{
    int expMessageCount_;               /* 0x1C */
    int firstFlag_;                     /* 0x20 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool rootUpdate();
    void selectNextExp();
    void oneMessage(int mess);
    int getMessage(int index);
};

extern MaterielMenu_CHURCH_MIRACLE data_ov019_0218605c;
extern MaterielMenu_CHURCH_ROOT data_ov019_02185f50;
