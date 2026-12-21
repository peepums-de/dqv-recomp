// Dragon Quest V: taking a member back from the monster keeper (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size (with unk_10 0: the members kept)
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartySortIndex(int chara);        // DQV: the character's member
extern "C" int isPartyMemberInState(int member, int);  // DQV: 1 if the member is alive
extern "C" void addPartyMember(int chara);       // DQV: puts the character in the party
void drawMemberList(int page, int pageMax, int a, int b);  // draws the list

THUMB void DqvJisanTakeMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 1;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(5, 1, getPartyMemberCount(0));
    mode_ = 0;
    if (data_020ef2f0.unk_14 != 0) {
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_14 = 0;
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(0x12, 0x50000000, data_020ef2f0.unk_40.unk_12);
        g_TownMenuMessage.addMessage(getMessage(0x18));
        data_020ef2f0.unk_10 = 0;
        if (data_020ef2f0.unk_38 == 1) {
            if (isPartyMemberInState(getPartySortIndex(data_020ef2f0.unk_40.unk_12), 1) == 1) {
                g_TownMenuMessage.addMessage(getMessage(0x4a));
            } else {
                g_TownMenuMessage.addMessage(getMessage(0x19));
            }
        }
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
        data_020ef2f0.unk_40.unk_12 = 0;
        data_020ef2f0.unk_38 = 0;
        mode_ = 3;
    }
    data_020ef2f0.unk_10 = 1;
}

THUMB void DqvJisanTakeMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, cursor_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvJisanTakeMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        int page = cursor_.getPageNo();
        int last = cursor_.getPageMaxCount() - 1;
        drawMemberList(page, last, 1, 0);
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanTakeMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            select();
        }
        return;
    }
    cursor_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result == 0) {
        return;
    }
    unkfunc_dqv_ov019_0217c5ac()->setMember(cursor_.getIndex(menuItem_.active_));
    if (result == 3) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x47));
        mode_ = 4;
    }
    if (result == 2) {
        int index = cursor_.getIndex(menuItem_.active_);
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(index));
        g_TownMenuMessage.addMessage(getMessage(0x17));
        mode_ = 1;
    }
    redraw_ = 1;
}

THUMB void DqvJisanTakeMenu::select()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 1: {
        int index = cursor_.getIndex(menuItem_.active_);
        int chara = getMemberStoreAtJisan(index);
        data_020ef2f0.unk_10 = 0;
        if (getPartyMemberCount(2) == 4) {
            data_020ef2f0.unk_38 = 1;
        }
        data_020ef2f0.unk_10 = 1;
        data_020ef2f0.unk_40.unk_12 = getPartyMemberIndex(index);
        data_020ef2f0.unk_18 = 7;
        data_020ef2f0.unk_14 = 1;
        addPartyMember(chara);
        setMemberStoreAtJisan(chara, 0);
        cmn::GameManager::getSingleton()->resetParty();
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
    case 3: {
        data_020ef2f0.unk_10 = 0;
        int kept = getPartyMemberCount(0);
        data_020ef2f0.unk_10 = 1;
        getPartyMemberCount(0);
        if (kept < 8 && getPartyMemberCount(0) > 0) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x1a));
            mode_ = 0;
            return;
        }
        leave();
        break;
    }
    case 4:
        leave();
        break;
    }
}

THUMB void DqvJisanTakeMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_021850c4.command_ = 0;
    data_ov019_021850c4.open();
}

THUMB int DqvJisanTakeMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}
