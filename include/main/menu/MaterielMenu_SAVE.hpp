#pragma once
#include "main/menu/MenuBase.hpp"
#include "main/menu/CatalogView.hpp"

struct MaterielMenu_SAVE : menu::MenuBase
{
    enum SAVE_TYPE {
        TYPE_CHURCH = 0,
        TYPE_CHAPTER = 1,
        TYPE_LASTDUNGEON = 2,
        TYPE_CLEAR = 3,
        TYPE_SURECHIGAI = 4
    };
    enum SAVEMENU_MODE {
        MENU_IS_SAVE = 0,
        MENU_READING = 1,
        MENU_SELECT = 2,
        MENU_IS_OVERWRITE = 3,
        MENU_WRITING = 4,
        MENU_WRITINGEXEC = 5,
        MENU_WRITINGWAIT = 6,
        MENU_SOUNDWAIT = 7,
        MENU_FAILED = 8,
        MENU_SUCCESS = 9,
        MENU_IS_END = 10,
        MENU_GAME_END = 11,
        MENU_END = 12,
        MENU_BLANK = 13,
        MENU_SURECHIGAI_START = 14
    };

    // DQV's layout (ov026, 0x02187808-0x021886E4)
    DiaryInfo diary_[3];                /* 0x1C */
    SAVE_TYPE saveType_;                /* 0x64 */
    SAVEMENU_MODE status_;              /* 0x68 */
    short m_focusDiary;                 /* 0x6C */
    int isSave_;                        /* 0x70 */
    int mother_;                        /* 0x74  DQV: not used */
    int startSurechigai_;               /* 0x78 */
    int extraWait_;                     /* 0x7C  DQV: 1 while the German tag mode save waits longer */
    int extraWaitCount_;                /* 0x80  DQV */
    int sexType_;                       /* 0x84  DQV: never set */
    menu::MenuItem menuItem_;           /* 0x88 */
    int messageCounter_;                /* 0xEC */
    int saveResult_;                    /* 0xF0 */
    int waitFrame_;                     /* 0xF4 */
    profile::CatalogView* catalogview_;          /* 0xF8 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void commandUpdate();
    bool getSaveData();
    void setMode(SAVEMENU_MODE mode);
    void dataSelectUpdate();
    void setMessage(int messageID);
    void setWaitMessage(int messageID);
    void setYesNoMessage(int messageID, bool yes);
    void setTalkMessage(int messageID);
    void setTalkWaitMessage(int messageID);
    void setTalkYesNoMessage(int messageID, bool yes);
    void setTalkYesNoMessage2(int messageID1, int messageID2, bool yes);
    void firstCancelMessage();
};

extern MaterielMenu_SAVE gMaterielMenu_SAVE;

