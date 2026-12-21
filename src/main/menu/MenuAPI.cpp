// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuAPI.cpp, changed to DQV's
#pragma ipa file
#include "main/menu/MenuAPI.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/TownMenu_PARTY_TALK.hpp"
#include "main/menu/CommonMenu_YESNO.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov015/btl/BattleMenu.hpp"
#include "ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.hpp"
#include "ov026/MaterielMenu_SURECHIGAI/MaterielMenu_SURECHIGAI.hpp"

static inline int dqvFightStadiumFlag()
{
    return g_Global.fightStadiumFlag_;
}

static int s_menuIndex;
static menu::MenuBase* s_rootmenu;

static char* s_menuName[] = {  // DQV's
    0,
    "gCommonMenu_APITEST",
    "gTownMenu_ROOT",
    "gTownMenu_MESSAGE",
    "gCmmonMenu_YESNO",
    "gTownMenu_TOWN",
    "gMaterielMenu_POKER",
};

extern menu::MenuBase data_ov019_02184de0;     // ov019 (gMaterielMenu_POKER_BETCOIN)

THUMB void MenuAPI::openMenuByIndex()
{
    char* name = 0;
    if (s_menuIndex != 0) {
        name = s_menuName[s_menuIndex];
    }
    if (name != 0) {
        menu::MenuBase* menu = 0;
        // DQV's names ("gTownMenuRoot" never matches the table's "gTownMenu_ROOT")
        if (dss::strcmp(name, "gCommonMenu_APITEST") == 0) {
            menu = &g_CommonMenuApiTest;
        }
        if (dss::strcmp(name, "gTownMenuRoot") == 0) {
            menu = &gTownMenu_ROOT;
        }
        if (dss::strcmp(name, "gTownMenu_MESSAGE") == 0) {
            menu = &g_TownMenuMessage;
        }
        if (dss::strcmp(name, "gCommonMenu_YESNO") == 0) {
            menu = &g_CommonMenuYesNo;
        }
        if (dss::strcmp(name, "gMaterielMenu_POKER_BETCOIN") == 0) {
            menu = &data_ov019_02184de0;
        }
        if (menu != 0) {
            clearMenuAll();
            openMenu(menu);
        }
    }
}

THUMB void MenuAPI::changeMenuModeNormal()
{
    clearMenuAll();
    MenuManager::requestMenuMode(MENUDISPLAY_NORMAL);
}

THUMB void MenuAPI::changeMenuModeExtra()
{
    clearMenuAll();
    MenuManager::requestMenuMode(MENUDISPLAY_EXTRA);
}

THUMB int MenuAPI::isMenuModeNormal()
{
    return MenuManager::isMenuMode(MENUDISPLAY_NORMAL);
}

THUMB int MenuAPI::isMenuModeExtra()
{
    return MenuManager::isMenuMode(MENUDISPLAY_EXTRA);
}

THUMB void MenuAPI::setMenuEnable(int enable)  // DQV
{
    MenuManager::setMenuEnable(enable);
}

THUMB void MenuAPI::openMenu(menu::MenuBase* menu)
{
    clearMenuAll();
    s_rootmenu = menu;
    menu->open();
}

THUMB void MenuAPI::closeMenu()
{
    s_rootmenu->close();
    s_rootmenu = 0;
}

THUMB int MenuAPI::isFinishMenu()
{
    if (s_rootmenu == 0) {
        return true;
    }
    if (s_rootmenu->stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        return true;
    }
    if (s_rootmenu->stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        return true;
    }
    return false;
}

THUMB void MenuAPI::clearMenuAll()
{
    MenuManager::clearMenuAll();
    s_rootmenu = 0;
}

THUMB void MenuAPI::openTownMenu()
{
    if (s_menuIndex != 0) {
        openMenuByIndex();
    } else {
        openMenu(&gTownMenu_ROOT);
    }
}

THUMB int MenuAPI::isTownMenuRoot()
{
    if (s_rootmenu == &gTownMenu_ROOT) {
        return true;
    }
    return false;
}

THUMB void MenuAPI::openBattleMenu()
{
    BattleMonsterMask::getSingleton()->setup();
    BattleMenuJudge::getSingleton()->baseSetup();  // DQV: no fight stadium check
    openMenu(&gBattleMenu_ROOT);
}

THUMB void MenuAPI::openBattleMenuOv018()  // DQV
{
    Ov018Singleton_02173f9c::getSingleton()->setup();
    openMenu(&gBattleMenu_ov018_02177dbc);
}

THUMB void MenuAPI::setBattleBackDrop(unsigned short backDrop)
{
    setBackdropColor(backDrop);
}

THUMB void MenuAPI::openBattleStadiumAbort()
{
    gBattleMenu_StadiumAbort.open();
    gBattleMenu_StadiumAbort.menuSetup();
}

THUMB void MenuAPI::closeBattleStadiumAbort()
{
    gBattleMenu_StadiumAbort.close();
}

THUMB void MenuAPI::openMessage(int message, int count)
{
    openMenu(&g_TownMenuMessage);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageCount(message, count);
}

THUMB void MenuAPI::openCommonMessage()
{
    openMenu(&g_TownMenuMessage);
    g_TownMenuMessage.openMessageForTALK();
}

THUMB void MenuAPI::addCommonMessage(int message)
{
    g_TownMenuMessage.addMessage(message);
}

THUMB void MenuAPI::waitCommonMessage()
{
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void MenuAPI::clearCommonMessage()
{
    g_TownMenuMessage.clearMessageWAITPROG();
}

THUMB bool MenuAPI::isWaitMessage()
{
    return g_TownMenuMessage.isMessageWAITPROG();
}

THUMB int MenuAPI::isMessageWaitTrigger()
{
    return s_draw->isWaitTrigger();
}

THUMB void MenuAPI::clearMessageWaitTriggerSE()
{
    s_draw->clearWaitTriggerSE();
}

THUMB void MenuAPI::clearMessageWaitTriggerNOSE()
{
    s_draw->clearWaitTriggerNoSE();
}

THUMB void MenuAPI::openEncountMessage()
{
    openMenu(&g_TownMenuMessage);
    g_TownMenuMessage.openMessageForENCOUNT();
    if (dqvFightStadiumFlag() == 0) {
        gBattleMenuSub_HISTORY.open();
        gBattleMenuSub_HISTORY.history_ = 0;
    }
}

THUMB void MenuAPI::openBattleMessage()
{
    int abort = gBattleMenu_StadiumAbort.isOpen();
    openMenu(&g_TownMenuMessage);
    g_TownMenuMessage.openMessageForBATTLE();
    if (dqvFightStadiumFlag() == 0) {
        gBattleMenuSub_HISTORY.open();
        gBattleMenuSub_HISTORY.history_ = 1;
        if (abort) {
            gBattleMenu_StadiumAbort.open();
        }
    }
}

THUMB void MenuAPI::addMessage(int message)
{
    g_TownMenuMessage.addMessage(message);
}

THUMB void MenuAPI::addMessageSerial(int message)
{
    g_TownMenuMessage.addMessageSerial(message);
}

THUMB void MenuAPI::catMessage(int message)
{
    g_TownMenuMessage.addMessageNOWAIT(message);
}

THUMB void MenuAPI::shakeMessage()
{
    MessageWindow* window = s_draw;
    window->shake_ = 1;
    window->shakeCount_ = 0;
    window->shakeRepeat_ = 1;  // DQV
}

THUMB void MenuAPI::setMessageCursor(bool flag)
{
    g_TownMenuMessage.setMessageIntervalCursor(flag);
    g_TownMenuMessage.setMessageLastCursor(flag);
}

THUMB void MenuAPI::openMessageWindowMenu()
{
    g_TownMenuMessage.openMessageForMENU();
}

THUMB int MenuAPI::isFinishMessageWindow()
{
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        return true;
    }
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        return true;
    }
    return false;
}

THUMB int MenuAPI::isFinishMessage()
{
    return s_draw->isFinish();
}

THUMB int MenuAPI::isEndMessage()
{
    return s_draw->isEnd();
}

THUMB void MenuAPI::suspendMessageKeyInput(int flag)
{
    g_TownMenuMessage.suspendInput_ = flag;
}

// DQV's file had one more string literal, in a function its linker removed:
// without one the compiler orders s_menuName's strings otherwise. Never
// called; listed in config/eur/dropped.txt.
THUMB void MenuAPI_dqvRemoved()
{
    const char* names[] = {"AA"};
    dss::strlen(names[0]);
}
