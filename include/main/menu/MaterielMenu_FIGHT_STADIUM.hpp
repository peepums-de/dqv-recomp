#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"

// DQV: the monster arena (overlay 37; DQIV's was in main). DQV adds a step
// between choosing a monster and betting (FIGHT_STADIUM_CHOSEN), bets up to
// 50 coins with two digits, and keeps the bet in g_Global (DqvUnk020efb2c).
struct MaterielMenu_FIGHT_STADIUM : menu::MenuBase
{
    enum {
        FIGHT_STADIUM_START = 0,
        FIGHT_STADIUM_CHOICE = 1,
        FIGHT_STADIUM_CHOSEN = 2,
        FIGHT_STADIUM_BET = 3,
        FIGHT_STADIUM_BATTLE = 4,
        FIGHT_STADIUM_RESULT = 5,
        FIGHT_STADIUM_RETRY = 6,
        FIGHT_STADIUM_END = 7
    };
    enum {
        RESULT_NONE = 0,
        RESULT_WIN = 1,
        RESULT_LOSE = 2,
        RESULT_DRAW = 3,
        RESULT_RETIRE = 4
    };

    menu::MenuItem betItem_;            /* 0x1C */
    menu::MenuItem monsterItem_;        /* 0x80 */
    int status_;                        /* 0xE4 */
    int messageCount_;                  /* 0xE8 */
    int haveCoin_;                      /* 0xEC */
    int result_;                        /* 0xF0 */
    unsigned char unk_f4;               /* 0xF4 */
    unsigned char blinkCount_;          /* 0xF5 */
    int blink_;                         /* 0xF8 */
    int waitProg_;                      /* 0xFC */
    int betting_;                       /* 0x100  the bet digits are shown */
    int choosing_;                      /* 0x104  the monster list is shown */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void statusUpdate();
    void monsterListUpdate();
    void coinUpdate();
    void resultUpdate();
    void battleStart();
    void playBackMenu(int result);
    void playFanfare();
    void showMessage(int messageID);
    void closeMessage();
};

extern MaterielMenu_FIGHT_STADIUM gMaterielMenu_FIGHT_STADIUM;
