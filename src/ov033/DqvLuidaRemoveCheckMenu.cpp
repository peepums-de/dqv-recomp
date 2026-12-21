// Dragon Quest V: Luida's place, removing a member (overlay 33, DQV's own; the names are ours)
#include "ov033/DqvLuidaMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"

extern "C" int isPartyMemberType(int member, int);  // DQV: 1 if the member cannot leave (story)
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int checkPartyMemberCarriage(int member, int);
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
extern "C" void removePartyMember(int member);      // DQV: takes the member out of the party


THUMB void DqvLuidaRemoveCheckMenu::menuSetup()
{
    setPartyMode(1);
    mode_ = 3;
    if (data_020ef2f0.unk_18 == 1) {
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_14 = 0;
        afterRemove();
        return;
    }
    slot_ = unkfunc_dqv_ov019_0217c5ac()->member_;
    chara_ = getPartyMemberIndex(slot_);
    TextAPI::setMACRO0(0x12, 0x50000000, chara_);
    g_TownMenuMessage.openMessageForTALK();
    if (chara_ == 1) {
        g_TownMenuMessage.addMessage(getMessage(0xf));
        return;
    }
    if (isPartyMemberType(slot_, 1) == 1) {
        g_TownMenuMessage.addMessage(getMessage(0x10), getMessage(0x11));
        return;
    }
    if (isPartyMemberInState(slot_, 1) == 1) {
        g_TownMenuMessage.addMessage(getMessage(0x12));
        return;
    }
    if (checkPartyMemberCarriage(slot_, 1) == 1) {
        g_TownMenuMessage.addMessage(getMessage(0x13));
    } else {
        g_TownMenuMessage.addMessage(getMessage(0x14), getMessage(0x15));
    }
    data_020ef2f0.unk_40.unk_12 = chara_;
    mode_ = 1;
}

THUMB void DqvLuidaRemoveCheckMenu::menuUpdate()
{
    if (g_TownMenuMessage.isOpen() == 1) {
        setPartyMode(1);
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
    }
}

THUMB int DqvLuidaRemoveCheckMenu::getMessage(int index)
{
    return LuidaMessageData::get(index)->message_;
}

THUMB void DqvLuidaRemoveCheckMenu::selectYes()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        removeMember();
        break;
    case 2:
        unkfunc_dqv_ov019_0217c5ac()->member_ = 0;
        close();
        data_ov019_02184b9c.open();
        break;
    case 3:
        leave();
        break;
    }
}

THUMB void DqvLuidaRemoveCheckMenu::selectNo()
{
    switch (mode_) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        leave();
        break;
    }
}

// the member goes to wait at the bar and leaves their items in the bag
THUMB void DqvLuidaRemoveCheckMenu::removeMember()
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
    setMemberStoreAtLuida(chara_, 1);
    cmn::GameManager::getSingleton()->resetParty();
    data_020ef2f0.unk_18 = 8;
    data_020ef2f0.unk_14 = 5;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
}

// back from the town after a member left
THUMB void DqvLuidaRemoveCheckMenu::afterRemove()
{
    int alone = 0;
    int count = getPartyMemberCount(0);
    if (count > 1) {
        for (int i = 0; i < count; i++) {
            if (getPartyMemberIndex(i) != 1) {
                if (isPartyMemberType(i, 1) == 0) {
                    alone = 1;
                }
                break;
            }
        }
    }
    if (data_020ef2f0.unk_34 == 1) {
        data_020ef2f0.unk_34 = 0;
        if (alone == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x17));
            mode_ = 2;
        } else {
            leave();
        }
    } else {
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, data_020ef2f0.unk_40.unk_12);
        g_TownMenuMessage.addMessage(getMessage(0x16));
        if (alone == 1) {
            g_TownMenuMessage.addMessage(getMessage(0x17));
            mode_ = 2;
        } else {
            mode_ = 3;
        }
    }
    data_020ef2f0.unk_40.unk_12 = 0;
}

THUMB void DqvLuidaRemoveCheckMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x1c));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_02184f9c.command_ = 1;
    data_ov019_02184f9c.open();
}

ARM void DqvLuidaRemoveCheckMenu::menuDraw()
{
}

ARM void DqvLuidaRemoveCheckMenu::menuExecute()
{
}
