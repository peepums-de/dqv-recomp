// Dragon Quest V: sorting the bag or the members' items from the operation
// menu (overlay 19, DQV's own; the name is ours). DQIV asked from
// TownMenu_OPERATION_ROOT (askSortCharaItems, askSortSack, sortItems).
#include "ov019/DqvItemSortMenu.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/status/OptionStatus.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state (2: cannot sort)
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount
extern "C" void sortOutSackWithMember(int member);      // DQV: sorts the member's items
extern "C" void sortOutSack();                // DQV: sorts the bag

THUMB void DqvItemSortMenu::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    count_ = 0;
    int partyCount = getPartyMemberCount(0);
    for (int i = 0; i < 8; i++) {
        list_[i] = -1;
    }
    for (short i = 0; i < partyCount; i++) {
        if (isPartyMemberType(i, 2) == 0) {
            list_[count_] = i;
            count_++;
        }
    }
    list_[count_] = partyCount;
    count_++;
    TownMenuPlayerControl::getSingleton()->setActiveChara(list_[0]);
}

THUMB void DqvItemSortMenu::menuExecute()
{
    setPartyMode(2);
    int active = menuItem_.active_;
    if (mode_ == 0) {
        MenuTemplate_town::townMenuTacticsBoxUp(&menuItem_, active);
        return;
    }
    if (count_ - 1 < 5) {
        MenuTemplate_town::townMenuItemSelectHalfChara(&menuItem_, count_, active);
    } else {
        MenuTemplate_town::townMenuTacticsSelectChara(&menuItem_, count_, active, -1, -1);
    }
}

THUMB void DqvItemSortMenu::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemSortScreen(messageOpen, mode_);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void DqvItemSortMenu::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (stat == MENUBASE_STAT_OK) {
                if (mode_ == 2) {
                    close();
                    gTownMenu_OPERATION_ROOT.open();
                }
                if (mode_ == 0) {
                    sortSack();
                }
                if (mode_ == 1) {
                    sortCharaItems();
                }
            }
        }
        return;
    }
    if (mode_ == 0) {
        navigator_.setup(2, 1, 2);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            if (result == 3) {
                close();
                gTownMenu_OPERATION_ROOT.open();
                return;
            }
            if (result == 2) {
                g_TownMenuMessage.openMessageForMENU();
                if (getSackItemCount() == 0) {
                    g_TownMenuMessage.addMessage(0xc4249);
                } else {
                    if (menuItem_.active_ == 0) {
                        g_Option.setSackSort(0);
                        g_TownMenuMessage.addMessage(0xc4241);
                    } else {
                        g_Option.setSackSort(1);
                        g_TownMenuMessage.addMessage(0xc4246);
                    }
                    g_TownMenuMessage.setYesNo();
                }
            }
            TownMenuPlayerControl::getSingleton()->setActiveChara(menuItem_.active_);
            redraw_ = 1;
        }
    }
    if (mode_ == 1) {
        navigator_.setup(5, 2, count_);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            if (result == 3) {
                close();
                gTownMenu_OPERATION_ROOT.open();
                return;
            }
            if (result == 2) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xc423c);
                g_TownMenuMessage.setYesNo();
            }
            TownMenuPlayerControl::getSingleton()->setActiveChara(list_[menuItem_.active_]);
            redraw_ = 1;
        }
    }
}

THUMB void DqvItemSortMenu::sortSack()
{
    if (getSackItemCount() != 0) {
        sortOutSack();
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc4244);
        data_020ef2f0.unk_40.unk_18 = 0;
        data_020ef2f0.unk_40.unk_19 = 0;
        mode_ = 2;
    }
}

THUMB void DqvItemSortMenu::sortCharaItems()
{
    int last = count_ - 1;
    if (last == menuItem_.active_) {
        for (int i = 0; i < last; i++) {
            sortOutSackWithMember(list_[i]);
        }
    } else {
        sortOutSackWithMember(list_[menuItem_.active_]);
    }
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(0xc423f);
    data_020ef2f0.unk_40.unk_18 = 0;
    data_020ef2f0.unk_40.unk_19 = 0;
    mode_ = 2;
}
