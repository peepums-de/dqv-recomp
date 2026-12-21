// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenuItemSelectChara.cpp, changed to DQV's
// DQV: no cancel button; a shop or counter can open it too (fromMateriel_,
// passed on to the item list; cancel then closes the materiel window); the
// bag's cursor comes back from data_020ef2f0.unk_40, a member's starts on the
// first item that is not equipped.
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: DQIV's HaveItem::isEquipment
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount

THUMB void TownMenuItemSelectChara::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->member_;
    charaCount_ = TownMenuPlayerControl::getSingleton()->getDrawCharaCount(2);
    navigator_.setupBase();
    navigator_.setup(5, 2, charaCount_);
    closeMenuMessage_ = 0;
}

THUMB void TownMenuItemSelectChara::menuExecute()
{
    setPartyMode(1);
    if (charaCount_ <= 5) {
        MenuTemplate_town::townMenuItemSelectHalfChara(&menuItem_, charaCount_, menuItem_.active_);
    } else {
        MenuTemplate_town::townMenuItemSelectChara(&menuItem_, charaCount_, menuItem_.active_);
    }
}

THUMB void TownMenuItemSelectChara::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemCharaSelectScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenuItemSelectChara::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            if (closeMenuMessage_ == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            }
        }
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(5, 2, charaCount_);
    if (result != 0) {
        if (menuItem_.getActive() == getPartyMemberCount(0)) {
            TownMenuPlayerControl::getSingleton()->activeFukuro_ = 1;
        } else {
            TownMenuPlayerControl::getSingleton()->activeFukuro_ = 0;
        }
        TownMenuPlayerControl::getSingleton()->setMember(menuItem_.active_);
        if (result == 3) {
            close();
            if (fromMateriel_ == 1) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            } else {
                gTownMenu_ROOT.open();
                gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_ITEM;
            }
        }
        if (result == 2) {
            if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
                int count = getSackItemCount();
                if (count > 0) {
                    int item;
                    int page;
                    if (fromMateriel_ == 1) {
                        item = data_020ef2f0.unk_40.unk_1a;
                        page = data_020ef2f0.unk_40.unk_1b;
                    } else {
                        item = data_020ef2f0.unk_40.unk_18;
                        page = data_020ef2f0.unk_40.unk_19;
                    }
                    if (count <= item + page * 6) {
                        item = count % 6 - 1;
                        page = count / 6;
                        if (item < 0) {
                            item = 5;
                            page--;
                        }
                    }
                    TownMenuPlayerControl::getSingleton()->index_ = item;
                    TownMenuPlayerControl::getSingleton()->activeItemPage_ = page;
                    close();
                    gTownMenuItemSelectItem.fromMateriel_ = fromMateriel_;
                    gTownMenuItemSelectItem.open();
                } else {
                    g_TownMenuMessage.openMessageForMENU();
                    g_TownMenuMessage.addMessage(0xc4249);
                }
            } else if (getPartyMemberItemCount(menuItem_.active_) > 0) {
                unkfunc_dqv_ov019_02178480();
                close();
                gTownMenuItemSelectItem.fromMateriel_ = fromMateriel_;
                gTownMenuItemSelectItem.open();
            } else {
                g_TownMenuMessage.openMessageForMENU();
                TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(menuItem_.active_));
                g_TownMenuMessage.addMessage(0xc40da);
            }
        }
        redraw_ = 1;
    }
}

THUMB void TownMenuItemSelectChara::unkfunc_dqv_ov019_02178480()
{
    int max = getPartyMemberItemCount(menuItem_.active_);
    int count = 0;
    int page = 0;
    for (int i = 0; i < max; i++) {
        if (isPartyMemberItemEquipped(menuItem_.active_, i) == 1) {
            count++;
        }
    }
    if (count == max) {
        count = 0;
    }
    if (count >= 6) {
        page = 1;
    }
    count -= page * 6;
    count = dss::clamp<int>(0, count, 5);
    TownMenuPlayerControl::getSingleton()->index_ = count;
    TownMenuPlayerControl::getSingleton()->activeItemPage_ = page;
}
