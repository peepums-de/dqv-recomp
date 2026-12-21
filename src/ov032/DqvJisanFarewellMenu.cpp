// Dragon Quest V: parting with a member at the monster keeper's (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/MemberStore.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size (with unk_10 0: the members kept)
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" MemberStore* getPartyMemberStore(int member);  // DQV: the member's saved record
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
void drawMemberList(int page, int pageMax, int a, int b);  // draws the list

THUMB void DqvJisanFarewellMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 1;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(5, 1, getPartyMemberCount(0));
    mode_ = 0;
    member_ = 0;
    message1_ = 0;
    message2_ = 0;
}

THUMB void DqvJisanFarewellMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, cursor_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvJisanFarewellMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        int page = cursor_.getPageNo();
        int last = cursor_.getPageMaxCount() - 1;
        drawMemberList(page, last, 3, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanFarewellMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
    } else {
        cursor_.setup(5, 1, getPartyMemberCount(0));
        int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
        if (result == 0) {
            return;
        }
        member_ = cursor_.getIndex(menuItem_.active_);
        unkfunc_dqv_ov019_0217c5ac()->setMember(member_);
        if (result == 3) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x47));
            mode_ = 4;
        }
        if (result == 2) {
            int chara = getPartyMemberIndex(member_);
            g_TownMenuMessage.openMessageForTALK();
            TextAPI::setMACRO0(0x12, 0x50000000, chara);
            if (getPartyMemberStore(member_)->charaIndex_ == 0x11) {
                g_TownMenuMessage.addMessage(getMessage(0x24));
                mode_ = 4;
            } else if (isPartyMemberInState(member_, 1) == 1) {
                g_TownMenuMessage.addMessage(getMessage(0x26));
                g_TownMenuMessage.addMessage(getMessage(0x27));
                g_TownMenuMessage.setYesNo(1);
                mode_ = 1;
                message1_ = getMessage(0x2a);
                message2_ = getMessage(0x2b);
            } else {
                g_TownMenuMessage.addMessage(getMessage(0x25));
                g_TownMenuMessage.addMessage(getMessage(0x27));
                g_TownMenuMessage.setYesNo(1);
                mode_ = 2;
                message1_ = getMessage(0x28);
                message2_ = getMessage(0x29);
            }
        }
        redraw_ = 1;
    }
}

THUMB void DqvJisanFarewellMenu::selectYes()
{
    switch (mode_) {
    case 1:
    case 2: {
        switch (getPartyMemberStore(member_)->charaIndex_) {
        case 0x3a:
            data_020d432c.remove(0x22a);
            break;
        case 0x3b:
            data_020d432c.set(0x22b);
            break;
        case 0x52:
            data_020d432c.remove(0x190);
            break;
        }
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(2, -1);
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member_));
        g_TownMenuMessage.addMessage(message1_, message2_);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
        int count = getPartyMemberItemCount(member_);
        for (int i = 0; i < count; i++) {
            addSackItems(getPartyMemberItem(member_, 0), 1);
            throwPartyMemberItem(member_, 0);
            if (getPartyMemberItemCount(member_) == 0) {
                break;
            }
        }
        int chara = getMemberStoreAtJisan(member_);
        freeMemberStoreRecord(chara);
        setMemberStoreAtJisan(chara, 0);
        mode_ = 4;
        break;
    }
    case 4:
        leave();
        break;
    }
}

THUMB void DqvJisanFarewellMenu::selectNo()
{
    switch (mode_) {
    case 1:
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x47));
        mode_ = 4;
        break;
    }
}

THUMB void DqvJisanFarewellMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_021850c4.command_ = 0;
    data_ov019_021850c4.open();
}

THUMB int DqvJisanFarewellMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}
