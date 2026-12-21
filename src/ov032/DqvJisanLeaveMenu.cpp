// Dragon Quest V: leaving a party member with the monster keeper (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int isPartyMemberType(int member, int);
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
extern "C" void removePartyMember(int member);      // DQV: takes the member out of the party

THUMB void DqvJisanLeaveMenu::menuSetup()
{
    setPartyMode(4);
    mode_ = 4;
    slot_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    chara_ = getPartyMemberIndex(slot_);
    if (data_020ef2f0.unk_14 != 0) {
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_14 = 0;
        afterRemove();
        return;
    }
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, chara_);
    if (chara_ == 1) {
        g_TownMenuMessage.addMessage(getMessage(7));
        return;
    }
    if (isPartyMemberType(slot_, 1) == 1) {
        int othersDown = 1;
        int count = getPartyMemberCount(2);
        for (int i = 0; i < count; i++) {
            if (i != slot_ && isPartyMemberInState(i, 1) == 0) {
                othersDown = 0;
                break;
            }
        }
        if (checkPartyMemberCarriage(slot_, 1) == 1 && getPartyMemberCount(2) == 1) {
            g_TownMenuMessage.addMessage(getMessage(10));
            return;
        }
        if (getPartyMemberCount(0) == 1) {
            g_TownMenuMessage.addMessage(getMessage(10));
            return;
        }
        if (othersDown == 1) {
            g_TownMenuMessage.addMessage(getMessage(10));
            return;
        }
        if (isPartyMemberInState(slot_, 1) == 1) {
            g_TownMenuMessage.addMessage(getMessage(11));
            g_TownMenuMessage.addMessage(getMessage(12));
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
            return;
        }
        g_TownMenuMessage.addMessage(getMessage(15));
        mode_ = 2;
        return;
    }
    g_TownMenuMessage.addMessage(getMessage(8));
    g_TownMenuMessage.addMessage(getMessage(9));
}

THUMB void DqvJisanLeaveMenu::menuUpdate()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        setPartyMode(4);
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
    }
}

THUMB int DqvJisanLeaveMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}

THUMB void DqvJisanLeaveMenu::selectYes()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, chara_);
        g_TownMenuMessage.addMessage(getMessage(13));
        mode_ = 2;
        break;
    case 2:
        removeMember();
        break;
    case 3:
        unkfunc_dqv_ov019_0217c5ac()->member_ = 0;
        close();
        data_ov019_02184b0c.open();
        break;
    case 4:
        leave();
        break;
    }
}

THUMB void DqvJisanLeaveMenu::selectNo()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, chara_);
        g_TownMenuMessage.addMessage(getMessage(14));
        mode_ = 4;
        break;
    case 2:
        close();
        data_ov019_02184b0c.open();
        break;
    case 3:
        break;
    case 4:
        leave();
        break;
    }
}

// the member stays with the keeper and leaves their items in the bag
THUMB void DqvJisanLeaveMenu::removeMember()
{
    int kept = 0;
    int count = getPartyMemberItemCount(slot_);
    for (int i = 0; i < count; i++) {
        if (isPartyMemberItemEquipped(slot_, i) == 1) {
            kept++;
        }
    }
    if (kept == count) {
        data_020ef2f0.unk_34 = 1;
    }
    while (kept < getPartyMemberItemCount(slot_)) {
        addSackItems(getPartyMemberItem(slot_, kept), 1);
        throwPartyMemberItem(slot_, kept);
    }
    removePartyMember(slot_);
    setMemberStoreAtJisan(chara_, 1);
    cmn::GameManager::getSingleton()->resetParty();
    data_020ef2f0.unk_18 = 7;
    data_020ef2f0.unk_14 = 2;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
}

// back from the town after a member was left
THUMB void DqvJisanLeaveMenu::afterRemove()
{
    int more = 0;
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        if (isPartyMemberType(i, 1) == 1) {
            more = 1;
            break;
        }
    }
    if (more == 1) {
        if (countMemberStoreAtJisan() < 80) {
            more = 1;
        } else {
            more = 0;
        }
    }
    if (data_020ef2f0.unk_34 == 1) {
        data_020ef2f0.unk_34 = 0;
        if (more == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(18));
            mode_ = 3;
        } else {
            leave();
        }
        return;
    }
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(16));
    if (data_020d4718.unkfunc_dqv_020325cc() == 0) {
        g_TownMenuMessage.addMessage(getMessage(17));
        data_020d4718.unkfunc_dqv_020325b4(1);
    }
    if (more == 1) {
        g_TownMenuMessage.addMessage(getMessage(18));
        mode_ = 3;
        return;
    }
    mode_ = 4;
}

THUMB void DqvJisanLeaveMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_021850c4.command_ = 0;
    data_ov019_021850c4.open();
}

ARM void DqvJisanLeaveMenu::menuDraw()
{
}

ARM void DqvJisanLeaveMenu::menuExecute()
{
}
