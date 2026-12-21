// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.cpp, changed to DQV's
// DQV: no cancel button (the pad's cancel comes back as 3 from menuSelect),
// no lock or sound, the bag is the member after the party, and the screen
// reads the player control itself.
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectCommand.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_CHECKTARGET.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberItemCount(int chara);        // DQV: DQIV's PlayerItemInfo::getItemMaxCount

THUMB void TownMenuItemSelectTargetChara::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->targetMember_;
    navigator_.setupBase();
    charaCount_ = TownMenuPlayerControl::getSingleton()->getDrawCharaCount(2);
}

THUMB void TownMenuItemSelectTargetChara::menuExecute()
{
    setPartyMode(1);
    if (charaCount_ <= 5) {
        MenuTemplate_town::townMenuItemSelectHalfChara(&menuItem_, charaCount_, menuItem_.active_);
    } else {
        MenuTemplate_town::townMenuItemSelectChara(&menuItem_, charaCount_, menuItem_.active_);
    }
}

THUMB void TownMenuItemSelectTargetChara::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemTargetCharaScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenuItemSelectTargetChara::menuUpdate()
{
    setPartyMode(1);
    navigator_.setup(5, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (menuItem_.getActive() == getPartyMemberCount(0)) {
        TownMenuPlayerControl::getSingleton()->targetFukuro_ = 1;
    } else {
        TownMenuPlayerControl::getSingleton()->targetFukuro_ = 0;
    }
    TownMenuPlayerControl::getSingleton()->setTargetChara(menuItem_.active_);
    if (result == 3) {
        TownMenuPlayerControl::getSingleton()->targetMember_ = 0;
        TownMenuPlayerControl::getSingleton()->targetFukuro_ = 0;
        close();
        gTownMenuItemSelectCommand.open();
        return;
    }
    if (result == 2) {
        if (TownMenuPlayerControl::getSingleton()->targetFukuro_ == 1) {
            close();
            gTownMenu_ITEM_CHECKTARGET.open();
            return;
        }
        int count = getPartyMemberItemCount(menuItem_.active_);
        if (count < 12) {
            if (count == 6) {
                TownMenuPlayerControl::getSingleton()->targetItem_ = 0;
                TownMenuPlayerControl::getSingleton()->targetItemPage_ = 1;
            } else {
                TownMenuPlayerControl::getSingleton()->targetItemPage_ = count / 6;
                if (count > 6) {
                    count -= 6;
                }
                TownMenuPlayerControl::getSingleton()->targetItem_ = (unsigned char)count;
            }
        } else {
            TownMenuPlayerControl::getSingleton()->targetItem_ = 5;
            TownMenuPlayerControl::getSingleton()->targetItemPage_ = 1;
        }
        close();
        gTownMenuItemSelectTargetItem.open();
        return;
    }
    redraw_ = 1;
}
