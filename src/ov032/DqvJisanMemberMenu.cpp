// Dragon Quest V: the monster keeper, choosing whom to rename (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/MemberStore.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" MemberStore* getPartyMemberStore(int member);  // DQV: the member's saved record
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" void setPartyGold(unsigned int);    // DQV: sets the party's gold
void drawCommandCursor(int x, int y);  // draws the cursor's member
void unkfunc_dqv_ov019_0217c424(int open, int page, int pageMax, int a, short* members, int count);    // draws the list

THUMB void DqvJisanMemberMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 1;
    for (int i = 0; i < 81; i++) {
        members_[i] = 0;
    }
    members_[0] = -1;
    short count = 1;
    int total = getPartyMemberCount(0);
    for (short i = 0; i < total; i++) {
        int chara = getPartyMemberStore(i)->charaIndex_;
        if (chara != 0x10 && chara != 0x11 && chara != 0x3b && chara != 0x3a && chara != 0x52) {
            members_[count] = i;
            count++;
        }
    }
    count_ = count;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    cursor_.setupBase();
    cursor_.setup(6, 2, count_);
    cursor_.setPageNo(unkfunc_dqv_ov019_0217c5ac()->page_);
    unkfunc_dqv_ov019_0217c5ac()->setMember(members_[cursor_.getIndex(menuItem_.active_)]);
    data_020c3d30.reset();
    mode_ = 0;
}

THUMB void DqvJisanMemberMenu::menuExecute()
{
    int rest = count_ - cursor_.getPageNo() * 12;   // the members on this page and after
    MenuTemplate_materiel::surechigaiSelectObject(&menuItem_, menuItem_.active_, dss::clamp<int>(1, rest, 12));
}

THUMB void DqvJisanMemberMenu::menuDraw()
{
    if (mode_ == 4 || mode_ == 5) {
        return;
    }
    setPartyMode(4);
    int open = g_TownMenuMessage.isOpen();
    if (data_020c3d30.unk_20 == 1) {
        int active = menuItem_.active_;
        drawCommandCursor(active % 6 * 40 + 12, active / 6 * 40 + 60);
    } else if (!open) {
        menuItem_.drawActive();
    }
    int page = cursor_.getPageNo();
    int last = cursor_.getPageMaxCount() - 1;
    unkfunc_dqv_ov019_0217c424(open, page, last, 4, members_, count_);
}

THUMB void DqvJisanMemberMenu::menuUpdate()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    setPartyMode(4);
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
    if (mode_ == 2) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x2d), getMessage(0x2e), getMessage(0x2f));
        g_TownMenuMessage.setYesNo();
        return;
    }
    cursor_.setup(6, 2, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result == 0) {
        return;
    }
    int index = cursor_.getIndex(menuItem_.active_);
    short& member = members_[index];
    unkfunc_dqv_ov019_0217c5ac()->setMember(member);
    unkfunc_dqv_ov019_0217c5ac()->setIndex(menuItem_.active_);
    unkfunc_dqv_ov019_0217c5ac()->setPage(cursor_.getPageNo());
    if (result == 3) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x47));
        mode_ = 4;
    }
    if (result == 2) {
        if (index == 0) {
            if (getSack()->unk_448 == 1) {
                mode_ = 2;
                data_020c3d30.unkfunc_dqv_02030944(1, 0);
            } else {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(getMessage(0x35), getMessage(0x36), getMessage(0x37));
                mode_ = 1;
            }
        } else {
            if (getPartyMemberStore(member)->unk_110 == 1) {
                mode_ = 2;
                data_020c3d30.unkfunc_dqv_02030944(1, 0);
            } else {
                TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(member));
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(getMessage(0x34));
                mode_ = 1;
            }
        }
    }
    redraw_ = 1;
}

THUMB void DqvJisanMemberMenu::selectYes()
{
    switch (mode_) {
    case 0:
    case 3:
        break;
    case 1:
        close();
        data_ov019_0218471c.open();
        break;
    case 2: {
        g_TownMenuMessage.openMessageForTALK();
        if (getPartyGold() < 5000) {
            g_TownMenuMessage.addMessage(getMessage(0x30), getMessage(0x46));
            g_TownMenuMessage.setYesNo();
            mode_ = 5;
            return;
        }
        int index = cursor_.getIndex(menuItem_.active_);
        setPartyGold(getPartyGold() - 5000);
        int leader = g_cmnPartyInfo.unk_c0[0];
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)cmn::g_talkSound.getCharacterVoice(leader));
        cmn::g_talkSound.setMessageSound(2, -1);
        if (index == 0) {
            TextAPI::setMACRO0(0x12, 0x50000000, 0x24e);
            getSack()->unk_448 = 0;
        } else {
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(members_[index]));
            getPartyMemberStore(members_[index])->unk_110 = 0;
        }
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x31), getMessage(0x32));
        mode_ = 1;
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
        break;
    }
    case 4:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_021850c4.command_ = 4;
        data_ov019_021850c4.open();
        break;
    case 5:
        mode_ = 0;
        break;
    }
}

THUMB void DqvJisanMemberMenu::selectNo()
{
    switch (mode_) {
    case 0:
    case 1:
        break;
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x33), getMessage(0x46));
        g_TownMenuMessage.setYesNo();
        mode_ = 0;
        break;
    case 3:
    case 4:
        break;
    case 5:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_021850c4.command_ = 4;
        data_ov019_021850c4.open();
        break;
    }
}

THUMB int DqvJisanMemberMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}
