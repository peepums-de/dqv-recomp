// Dragon Quest V: the sugoroku board's bag-full menu (overlay 28, DQV's own;
// the name is ours): an item found on the board goes to the hero; with a
// full bag (twelve) a YES/NO swaps one of the hero's items for it, or leaves
// it. A mini medal (0xD1) is counted instead, explained the first time.
#include "ov028/DqvSugorokuMenu.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int func_0201cb0c();        // DQV: the party's mini medals
extern "C" void func_0201cb18(unsigned int);    // DQV: sets the party's mini medals
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag

THUMB void DqvSugorokuMenu3::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    int count = getPartyMemberItemCount(0);
    for (int i = 0; i < count; i++) {
        if (isPartyMemberItemEquipped(0, i) == 0) {
            if (i > 5) {
                i -= 6;
                unkfunc_dqv_ov019_0217c5ac()->page_ = 1;
            } else {
                unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            }
            menuItem_.active_ = i;
            break;
        }
    }
    int active = menuItem_.active_;
    unkfunc_dqv_ov019_0217c5ac()->index_ = active;
    navigator_.setupBase();
    navigator_.setup(2, 3, count);
    navigator_.setPageNo(unkfunc_dqv_ov019_0217c5ac()->page_);
    wait_ = 0;
    unkfunc_dqv_ov019_0217c5ac()->member_ = 0;
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(10, 0x40000000, item_);
    if (item_ == 0xa6) {
        g_TownMenuMessage.addMessage(0xca692);
        g_TownMenuMessage.addMessageWAITKEY();
        state_ = 0;
        return;
    }
    g_TownMenuMessage.addMessage(0xca692);
    if (item_ == 0xd1) {
        func_0201cb18(func_0201cb0c() + 1);
        if (!data_020d4718.isMedalExplained()) {
            g_TownMenuMessage.addMessage(0xc45c2, 0xc45c3);
            data_020d4718.setMedalExplained(1);
        }
        state_ = 4;
        return;
    }
    if (count == 12) {
        g_TownMenuMessage.addMessage(0xca693);
        g_TownMenuMessage.setYesNo();
        state_ = 0;
        return;
    }
    addPartyMemberItem(0, item_);
    state_ = 4;
}

THUMB void DqvSugorokuMenu3::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvSugorokuMenu3::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        drawShopSellItemScreen(1);
        menuItem_.drawActive();
    }
}

THUMB void DqvSugorokuMenu3::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (wait_ == 0) {
                SoundManager::playRestart(0x2c, 5);
                wait_++;
                return;
            }
            if (wait_ > 180) {
                g_TownMenuMessage.clearMessageWAITPROG();
                g_TownMenuMessage.restartMessage();
                TextAPI::setMACRO0(10, 0x40000000, item_);
                TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(0));
                if (getPartyMemberItemCount(0) == 12) {
                    g_TownMenuMessage.addMessage(0xca693);
                    g_TownMenuMessage.setYesNo();
                    state_ = 0;
                    return;
                }
                g_TownMenuMessage.addMessage(0xc44c0);
                addPartyMemberItem(0, item_);
                state_ = 4;
                return;
            }
            wait_++;
            return;
        }
        int answer = g_TownMenuMessage.stat_;
        if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        }
        if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    navigator_.setup(2, 3, getPartyMemberItemCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    int active = menuItem_.active_;
    unkfunc_dqv_ov019_0217c5ac()->index_ = active;
    int page = navigator_.getPageNo();
    unkfunc_dqv_ov019_0217c5ac()->page_ = page;
    if (result == 3) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xca696);
        state_ = 1;
    }
    if (result == 2) {
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO1(10, 0x40000000, item_);
        TextAPI::setMACRO2(10, 0x40000000, getPartyMemberItem(0, navigator_.getIndex(menuItem_.active_)));
        g_TownMenuMessage.addMessage(0xca699);
        g_TownMenuMessage.setYesNo();
        state_ = 2;
    }
    redraw_ = 1;
}

// YES: the item into the bag, or swapped for the hero's chosen one
THUMB void DqvSugorokuMenu3::selectYes()
{
    switch (state_) {
    case 0:
        addSackItems(item_, 1);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 2: {
        int slot = navigator_.getIndex(menuItem_.active_);
        addSackItems(getPartyMemberItem(0, slot), 1);
        throwPartyMemberItem(0, slot);
        addPartyMemberItem(0, item_);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
    case 4:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

// NO: leave it
THUMB void DqvSugorokuMenu3::selectNo()
{
    if (state_ == 0 || state_ == 2) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xca696);
        state_ = 1;
    }
}
