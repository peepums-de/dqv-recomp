// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_MAGIC/TownMenu_MAGIC_ROOT.cpp, changed to DQV's
// DQV: only the choice of the caster (the spells are DqvMagicSpellMenu's,
// 0x02183490); a member who knows no spell or has fallen gets a message.
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_ROOT.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov019/DqvMagicSpellMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int isPartyMemberInState(int member, int);  // DQV: with 1, DQIV's isDeath
extern "C" int getPartyMemberActionCount(int member, int);  // DQV: how many spells the member knows (1: in town)

THUMB void TownMenu_MAGIC_ROOT::menuSetup()
{
    setPartyMode(2);
    charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    charaItem_.active_ = TownMenuPlayerControl::getSingleton()->member_;
    charaNavigator_.setupBase();
}

THUMB void TownMenu_MAGIC_ROOT::menuExecute()
{
    setPartyMode(2);
    int count = getPartyMemberCount(0);
    int active = charaItem_.active_;
    if (count < 6) {
        MenuTemplate_town::townMenuItemSelectHalfChara(&charaItem_, count, active);
    } else {
        MenuTemplate_town::townMenuItemSelectChara(&charaItem_, count, active);
    }
}

THUMB void TownMenu_MAGIC_ROOT::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawMagicCasterScreen(messageOpen);
    if (!messageOpen) {
        charaItem_.drawActive();
    }
}

THUMB void TownMenu_MAGIC_ROOT::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
        }
        return;
    }
    charaNavigator_.setup(5, 2, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(charaItem_, charaNavigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        close();
        gTownMenu_ROOT.open();
        gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_MAGIC;
        return;
    }
    int chara = charaItem_.active_;
    TownMenuPlayerControl::getSingleton()->setActiveChara(chara);
    if (result == 2) {
        int name = getPartyMemberIndex(chara);
        TextAPI::setMACRO0(1, 0x50000000, name);
        if (getPartyMemberActionCount(chara, 1) == 0) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc40bd);
        } else if (isPartyMemberInState(chara, 1) == 1) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc40bf);
        } else {
            close();
            data_ov019_02183490.open();
            data_020ef2f0.unk_40.unk_10 = name;
        }
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(chara));
    }
    redraw_ = 1;
}
