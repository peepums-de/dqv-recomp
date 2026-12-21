// Dragon Quest V: the lottery's prize, handed to a member or the bag (overlay 31, DQV's own; the names are ours)
#include "ov031/DqvHukubikiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's name (for TextAPI)
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int isPartyMemberInState(int member, int);
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" int partyMemberHasItemRoom(int member);
extern "C" void sortOutSackWithMember(int member);
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
void unkfunc_dqv_ov019_0217be90(int a, int item);       // draws the prize and the party
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

THUMB void DqvHukubikiPrizeMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    count_ = getPartyMemberCount(0) + 1;
    navigator_.setupBase();
    navigator_.setup(5, 2, count_);
    tickets_ = data_ov019_02183fd8.countTickets(1);
    mode_ = 0;
}

THUMB void DqvHukubikiPrizeMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, count_);
}

THUMB void DqvHukubikiPrizeMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() == 0) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217be90(0, item_);
        menuItem_.drawActive();
    }
}

THUMB void DqvHukubikiPrizeMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    navigator_.setup(5, 2, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int member = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->member_ = member;
        if (result == 3) {
            showMessage(0xc, 0, 0, 0);
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
        }
        if (result == 2) {
            giveItem();
        }
        redraw_ = 1;
    }
}

THUMB void DqvHukubikiPrizeMenu::selectYes()
{
    switch (mode_) {
    case 1:
        showMessage(0xd, 0, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    case 2:
        showResult(0xe, 0);
        break;
    case 3:
        close();
        data_ov019_02183fd8.open();
        data_ov019_02183fd8.unk_1c = 1;
        break;
    case 4:
        swapItem();
        break;
    case 5:
        showMessage(0xb, 0, 0, 0);
        mode_ = 0;
        break;
    case 6:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvHukubikiPrizeMenu::selectNo()
{
    switch (mode_) {
    case 1:
    case 2:
        showMessage(0xb, 0, 0, 0);
        mode_ = 0;
        break;
    case 3:
        showMessage(0x1d, 0, 0, 0);
        mode_ = 6;
        break;
    case 4:
        showMessage(0x13, 0, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 5;
        break;
    case 5:
        showMessage(0xc, 0, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        break;
    case 6:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvHukubikiPrizeMenu::giveItem()
{
    int member = menuItem_.active_;
    if (member == getPartyMemberCount(0)) {
        addSackItems(item_, 1);
        showResult(0xf, 0);
    } else if (getPartyMemberItemCount(member) == 12) {
        showMessage(0x10, 0, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 4;
    } else {
        giveToMember(0);
    }
    if (item_ == 0xfd) {
        data_020d4718.unkfunc_dqv_020325dc(1);
    }
}

// the member's hands are full
THUMB void DqvHukubikiPrizeMenu::swapItem()
{
    int member = menuItem_.active_;
    if (partyMemberHasItemRoom(member) == 1) {
        sortOutSackWithMember(member);
        addPartyMemberItem(member, item_);
        showResult(0x11, 0);
    } else {
        showMessage(0x12, 0x13, 0, 0);
        g_TownMenuMessage.setYesNo();
        mode_ = 5;
    }
}

THUMB void DqvHukubikiPrizeMenu::giveToMember(int message)
{
    int member = menuItem_.active_;
    addPartyMemberItem(member, item_);
    int given;
    if (checkPartyMemberCarriage(member, 0) == 1) {
        given = 0x1a;
    } else if (isPartyMemberInState(member, 1) == 1) {
        given = 0x19;
    } else {
        given = 0x18;
    }
    if (message != 0) {
        showResult(message, given);
    } else {
        showResult(given, 0);
    }
}

// the prize's message, then another draw if tickets are left
THUMB void DqvHukubikiPrizeMenu::showResult(int message1, int message2)
{
    int message4 = 0;
    int message3;
    if (tickets_ == 0) {
        message3 = 0x1c;
        message4 = 0x1d;
    } else {
        message3 = 0x1b;
    }
    if (message2 == 0) {
        showMessage(message1, message3, message4, 0);
    } else {
        showMessage(message1, message2, message3, message4);
    }
    if (tickets_ == 0) {
        mode_ = 6;
    } else {
        g_TownMenuMessage.setYesNo();
        mode_ = 3;
    }
}

THUMB void DqvHukubikiPrizeMenu::showMessage(int message1, int message2, int message3, int message4)
{
    g_TownMenuMessage.openMessageForTALK();
    if (menuItem_.getActive() < getPartyMemberCount(0)) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(menuItem_.active_));
    }
    TextAPI::setMACRO0(0x72, 0xf0000000, tickets_);
    g_TownMenuMessage.addMessage(HukubikiMessageData::get(message1)->message_);
    if (message2 != 0) {
        g_TownMenuMessage.addMessage(HukubikiMessageData::get(message2)->message_);
    }
    if (message3 != 0) {
        g_TownMenuMessage.addMessage(HukubikiMessageData::get(message3)->message_);
    }
    if (message4 != 0) {
        g_TownMenuMessage.addMessage(HukubikiMessageData::get(message4)->message_);
    }
}
