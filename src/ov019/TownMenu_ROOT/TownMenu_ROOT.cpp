// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ROOT/TownMenu_ROOT.cpp, changed to DQV's
// DQV: no cancel button (the pad's cancel closes the menu), the cursor
// starts on talk, a night at the inn is called off, talking and searching
// go through g_cmnPartyInfo (6, 7), the magic menu opens on the first
// member who knows a spell; the members through main's functions.
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_ROOT.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/TownMenu_STATUS/TownMenu_STATUS.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/TownMenu_PARTY_TALK.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath
extern "C" int getPartyMemberActionCount(int member, int);  // DQV: how many spells the member knows (1: in town)

THUMB void TownMenu_ROOT::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = ROOT_TALK;
    TownMenuPlayerControl::getSingleton()->initialize();
    data_020ef2f0.unk_18 = 0;
}

THUMB void TownMenu_ROOT::menuExecute()
{
    MenuTemplate_town::townMenuRootIcon(&menuItem_, menuItem_.active_);
}

THUMB void TownMenu_ROOT::menuDraw()
{
    int messageOpen = g_TownMenuMessage.isOpen();
    drawRootMenuScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenu_ROOT::menuUpdate()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (menuItem_.active_ == ROOT_SEARCH) {
                close();
                stat_ = MENUBASE_STAT_OK;
            }
        }
        return;
    }
    navigator_.setup(2, 3, 6);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            executeCommand();
        }
        if (result == 3) {
            close();
            stat_ = MENUBASE_STAT_OK;
        }
    }
}

THUMB void TownMenu_ROOT::executeCommand()
{
    switch (menuItem_.active_) {
    case ROOT_TALK:
        if (g_GlobalDQ4.isPartId(4) == 1 && TownPlayerManager::getSingleton()->unkfunc_dqv_0213e9e8() == 1) {
            stat_ = MENUBASE_STAT_CANCEL;
            redraw_ = 1;
            g_cmnPartyInfo.unkfunc_dqv_020154f4(6);
            return;
        }
        close();
        gTownMenu_PARTY_TALK.open();
        break;
    case ROOT_MAGIC:
        openMagicMenu();
        break;
    case ROOT_ITEM:
        close();
        gTownMenuItemSelectChara.fromMateriel_ = 0;
        gTownMenuItemSelectChara.open();
        break;
    case ROOT_SEARCH: {
        int alive = 0;
        int count = getPartyMemberCount(2);
        for (int i = 0; i < count; i++) {
            if (isPartyMemberInState(i, 1) == 0) {
                alive = 1;
            }
        }
        if (alive == 1) {
            stat_ = MENUBASE_STAT_CANCEL;
            redraw_ = 1;
            g_cmnPartyInfo.unkfunc_dqv_020154f4(7);
            return;
        }
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc44a2, 0xc44b1);
        break;
    }
    case ROOT_STATUS:
        close();
        gTownMenu_STATUS.open();
        break;
    case ROOT_OPERATION:
        close();
        gTownMenu_OPERATION_ROOT.open();
        break;
    }
}

THUMB void TownMenu_ROOT::openMagicMenu()
{
    setPartyMode(2);
    int actor = 0;
    for (int i = 0; i < getPartyMemberCount(0); i++) {
        if (getPartyMemberActionCount(i, 1) > 0) {
            close();
            gTownMenu_MAGIC_ROOT.open();
            return;
        }
        if (actor == 0) {
            actor = getPartyMemberIndex(i);
        }
    }
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, actor);
    g_TownMenuMessage.addMessage(0xc40bd);
}
