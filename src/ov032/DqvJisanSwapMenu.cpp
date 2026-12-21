// Dragon Quest V: a newcomer for a full party, who goes to the monster keeper (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/MemberStore.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartySortIndex(int chara);        // DQV: the character's member
extern "C" int isPartyMemberType(int member, int);
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
extern "C" void removePartyMember(int member);      // DQV: takes the member out of the party
extern "C" void addPartyMember(int chara);       // DQV: puts the character in the party
extern "C" void reorderParty(int a, int b, int c, int d);  // DQV: the party's order
void drawMemberList(int page, int pageMax, int a, int b);  // draws the list

THUMB void DqvJisanSwapMenu::menuSetup()
{
    setPartyMode(4);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    for (int i = 0; i < 8; i++) {
        members_[i] = -1;
    }
    newcomer_ = data_020ef2f0.unk_40.unk_1d;
    if (newcomer_ < 18) {
        newcomer_ = 0;
    } else {
        members_[0] = 999;
        count_ = 1;
    }
    int total = getPartyMemberCount(0);
    for (int i = 0; i < total; i++) {
        if (isPartyMemberType(i, 1) == 1) {
            members_[count_] = i;
            count_++;
        }
    }
    cursor_.setupBase();
    cursor_.setup(5, 1, count_);
    cursor_.setPageNo(0);
    unkfunc_dqv_ov019_0217c5ac()->setMember(members_[0]);
    mode_ = 0;
}

THUMB void DqvJisanSwapMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, cursor_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvJisanSwapMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        int page = cursor_.getPageNo();
        int last = cursor_.getPageMaxCount() - 1;
        drawMemberList(page, last, 10, newcomer_);
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanSwapMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            if (mode_ == 1) {
                int index = cursor_.getIndex(menuItem_.active_);
                if (index == 0 && newcomer_ != 0) {
                    // the newcomer itself goes to the keeper
                    int message = 0xc3cc9;
                    switch (newcomer_) {
                    case 0x52:
                        message = 0x5b33;
                        break;
                    case 0x3b:
                        message = 0x5f87;
                        break;
                    case 0x3a:
                        message = 0x75b8;
                        break;
                    }
                    TextAPI::setMACRO0(0x81, 0x50000000, getNewcomerName());
                    g_TownMenuMessage.openMessageForMENU();
                    g_TownMenuMessage.addMessage(message);
                    int chara = getMemberStoreBase(newcomer_);
                    setMemberStoreAtJisan(chara, 1);
                    setMemberStoreInUse(chara, 1);
                    if (message == 0x5f87) {
                        cmn::PartyTalk::getSingleton()->setPreMessageNo(message);
                    }
                    mode_ = 3;
                    return;
                }
                int member = members_[index];
                int kept = 0;
                int partySize = getPartyMemberCount(2);
                int chara = getPartyMemberIndex(member);
                int count = getPartyMemberItemCount(member);
                for (int i = 0; i < count; i++) {
                    if (isPartyMemberItemEquipped(member, i) == 1) {
                        kept++;
                    }
                }
                while (kept < getPartyMemberItemCount(member)) {
                    addSackItems(getPartyMemberItem(member, kept), 1);
                    throwPartyMemberItem(member, kept);
                }
                removePartyMember(member);
                setMemberStoreAtJisan(chara, 1);
                if (data_020ef2f0.unk_40.unk_1d >= 16) {
                    int newcomer = getMemberStoreBase(data_020ef2f0.unk_40.unk_1d);
                    setMemberStoreInUse(newcomer, 1);
                    addPartyMember(newcomer);
                    if (member < partySize) {
                        // the newcomer takes the member's place in the order
                        int order[4] = {-1};
                        for (int i = 0; i < 4; i++) {
                            order[i] = -1;
                        }
                        for (int i = 0; i < partySize; i++) {
                            if (i == member) {
                                order[i] = getPartySortIndex(newcomer);
                            } else {
                                order[i] = i;
                            }
                        }
                        for (int i = 0; i < partySize - 1; i++) {
                            if (order[i] > order[i + 1]) {
                                int swap = order[i];
                                order[i] = order[i + 1];
                                order[i + 1] = swap;
                            }
                        }
                        reorderParty(order[0], order[1], order[2], order[3]);
                    }
                }
                int message = 0xc3ccc;
                switch (newcomer_) {
                case 0x52:
                    message = 0x5b36;
                    break;
                case 0x3b:
                    message = 0x5f8a;
                    break;
                case 0x3a:
                    message = 0x75bb;
                    break;
                }
                TextAPI::setMACRO0(0x12, 0x50000000, chara);
                TextAPI::setMACRO0(0x81, 0x50000000, getNewcomerName());
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(message);
                if (message == 0x5f8a) {
                    cmn::PartyTalk::getSingleton()->setPreMessageNo(message);
                }
                mode_ = 3;
                return;
            }
            if (mode_ == 3) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                cmn::GameManager::getSingleton()->resetParty();
            }
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            int message = 0xc3cc0;
            switch (newcomer_) {
            case 0x52:
                message = 0x5b2a;
                break;
            case 0x3b:
                message = 0x5f7e;
                break;
            case 0x3a:
                message = 0x75af;
                break;
            }
            g_TownMenuMessage.close();
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(message);
            mode_ = 2;
        }
        return;
    }
    cursor_.setup(5, 1, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result == 0) {
        return;
    }
    int index = cursor_.getIndex(menuItem_.active_);
    int page = cursor_.getPageNo();
    unkfunc_dqv_ov019_0217c5ac()->setMember(members_[index]);
    unkfunc_dqv_ov019_0217c5ac()->page2_ = page;
    if (result == 2) {
        int message = 0xc3cc6;
        switch (newcomer_) {
        case 0x52:
            message = 0x5b30;
            break;
        case 0x3b:
            message = 0x5f84;
            break;
        case 0x3a:
            message = 0x75b5;
            break;
        }
        if (index == 0 && newcomer_ != 0) {
            TextAPI::setMACRO0(0x12, 0x50000000, getNewcomerName());
        } else {
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(members_[index]));
        }
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(message);
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
    }
    redraw_ = 1;
}

// the newcomer's name for the messages (the three story ones have fixed names)
THUMB int DqvJisanSwapMenu::getNewcomerName()
{
    int name = data_020ef2f0.unk_40.unk_1d;
    if (name >= 16) {
        name = getMemberStoreBase(name);
    }
    if (newcomer_ == 0x3a) {
        return 0x22e;
    }
    if (newcomer_ == 0x3b) {
        return 0x22f;
    }
    if (newcomer_ == 0x52) {
        return 0x246;
    }
    return name;
}
