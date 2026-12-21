// Dragon Quest V: Luida's place, adding a member (overlay 33, DQV's own; the names are ours)
#include "ov033/DqvLuidaMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"
extern "C" void addPartyMember(int chara);       // DQV: adds the member to the party

THUMB void DqvLuidaAddMenu::menuSetup()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    int partySize = getPartyMemberCount(0);
    data_020ef2f0.unk_10 = 2;
    int count = countMemberStoreAtLuida();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, count);
    mode_ = 0;
    if (data_020ef2f0.unk_18 == 1) {
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_14 = 0;
        if (partySize < 8 && count > 0) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0xc));
            mode_ = 0;
        } else {
            mode_ = 4;
            leave();
        }
    }
}

THUMB void DqvLuidaAddMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvLuidaAddMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1 && mode_ == 0) {
        setPartyMode(1);
        int page = navigator_.getPageNo();
        int maxPage = navigator_.getPageMaxCount() - 1;
        drawMemberList(page, maxPage, 6, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvLuidaAddMenu::menuUpdate()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            selectYes();
        }
        return;
    }
    if (mode_ != 0) {
        return;
    }
    navigator_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int member = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->member_ = member;
        if (result == 3) {
            leave();
        }
        if (result == 2) {
            int index = navigator_.getIndex(menuItem_.active_);
            g_TownMenuMessage.openMessageForTALK();
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(index));
            g_TownMenuMessage.addMessage(getMessage(8), getMessage(9));
            mode_ = 1;
        }
        redraw_ = 1;
    }
}

THUMB void DqvLuidaAddMenu::selectYes()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 1: {
        int chara = getPartyMemberIndex(navigator_.getIndex(menuItem_.active_));
        setJoinFlags(chara);
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(0x12, 0x50000000, chara);
        g_TownMenuMessage.addMessage(getMessage(0xa));
        data_020ef2f0.unk_10 = 0;
        if (getPartyMemberCount(2) == 4) {
            g_TownMenuMessage.addMessage(getMessage(0xb));
        }
        if (countMemberStoreAtLuida() > 0) {
            data_020ef2f0.unk_10 = 2;
        }
        int flag = 0;
        switch (chara) {
        case 13:
            flag = 0x3c;
            break;
        case 14:
            flag = 0x3d;
            break;
        case 11:
            flag = 0x3e;
            break;
        case 12:
            flag = 0x3f;
            break;
        case 4:
            flag = 0x40;
            break;
        case 9:
            flag = 0x41;
            break;
        case 10:
            flag = 0x42;
            break;
        }
        data_020d43ac.set(flag);
        mode_ = 3;
        break;
    }
    case 3: {
        int chara = getMemberStoreAtLuida(navigator_.getIndex(menuItem_.active_));
        addPartyMember(chara);
        setMemberStoreAtLuida(chara, 0);
        cmn::GameManager::getSingleton()->resetParty();
        data_020ef2f0.unk_18 = 8;
        data_020ef2f0.unk_14 = 4;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
    case 4:
        leave();
        break;
    }
}

THUMB void DqvLuidaAddMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x1c));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_02184f9c.command_ = 0;
    data_ov019_02184f9c.open();
}

THUMB int DqvLuidaAddMenu::getMessage(int index)
{
    return LuidaMessageData::get(index)->message_;
}

// the story flags of a member's first time in the party
THUMB void DqvLuidaAddMenu::setJoinFlags(int chara)
{
    switch (chara) {
    case 11:
        if (data_020d432c.check(0x1c3) == 1) {
            if (data_020d432c.check(0x1ce) == 0) {
                data_020d432c.set(0x1ce);
            }
        } else if (data_020d432c.check(0x164) == 0) {
            data_020d432c.set(0x164);
        }
        break;
    case 12:
        if (data_020d432c.check(0x165) == 0) {
            data_020d432c.set(0x165);
        }
        break;
    case 13:
        if (data_020d432c.check(0x1c3) == 1 && data_020d432c.check(0x1cc) == 0) {
            data_020d432c.set(0x1cc);
        }
        break;
    case 14:
        if (data_020d432c.check(0x1c3) == 1 && data_020d432c.check(0x1cd) == 0) {
            data_020d432c.set(0x1cd);
        }
        break;
    case 4:
        if (data_020d432c.check(0x1ca) == 0) {
            data_020d432c.set(0x1ca);
        }
        break;
    case 9:
        if (data_020d432c.check(0x1cb) == 0) {
            data_020d432c.set(0x1cb);
        }
        break;
    case 10:
        if (data_020d432c.check(0x25b) == 0) {
            data_020d432c.set(0x25b);
        }
        break;
    }
}
