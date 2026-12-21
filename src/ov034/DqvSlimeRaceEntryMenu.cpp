// Dragon Quest V: racing your own slime (overlay 34, DQV's own; the names are ours)
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
void unkfunc_dqv_ov019_0217d574(menu::MenuItem* item, int count);  // the party's members
void unkfunc_dqv_ov019_0217c15c(int member);    // draws the chosen member
void unkfunc_dqv_ov019_0217c0e8(int coins, int gold);   // draws the money window

THUMB void DqvSlimeRaceEntryMenu::menuSetup()
{
    mode_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    yesNo_ = 0;
    member_ = 0;
}

THUMB void DqvSlimeRaceEntryMenu::menuExecute()
{
    if (mode_ == 2) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217d574(&menuItem_, getPartyMemberCount(2));
    }
}

THUMB void DqvSlimeRaceEntryMenu::menuDraw()
{
    if (mode_ == 2) {
        menuItem_.drawActive();
        unkfunc_dqv_ov019_0217c15c(member_);
    }
    unkfunc_dqv_ov019_0217c0e8(status::g_Party.unk_24, status::g_Party.gold_);
}

THUMB void DqvSlimeRaceEntryMenu::menuUpdate()
{
    if (messageUpdate()) {
        commandUpdate();
    }
}

// 1 when commandUpdate takes over
THUMB int DqvSlimeRaceEntryMenu::messageUpdate()
{
    setPartyMode(2);
    int stat = g_TownMenuMessage.stat_;
    int chara = data_020f2f24.unk_50;
    int open = g_TownMenuMessage.isOpen();
    if (open && !g_TownMenuMessage.isMessageWAITPROG() && yesNo_ == 0) {
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return 0;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, chara);
    switch (mode_) {
    case 0:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xc9aba);
        g_TownMenuMessage.addMessageWAITKEY();
        mode_ = 2;
        break;
    case 3:
        showMessage(0xc9abd, -1);
        mode_ = 0;
        break;
    case 4:
        showMessage(0xc9ac0, 0xc9ac1);
        mode_ = 1;
        break;
    case 5:
        showMessage(0xc9ac4, 0xc9ac5);
        mode_ = 1;
        break;
    case 6:
        if (!open) {
            askMessage(0xc9ac8, -1);
        } else if (stat == 1) {
            yesNo_ = 0;
            g_TownMenuMessage.close();
            return 1;
        } else if (stat == 2) {
            yesNo_ = 0;
            g_TownMenuMessage.close();
            mode_ = 1;
        }
        break;
    case 7:
        if (!open) {
            askMessage(0xc9ace, 0xc9acf);
        } else if (stat == 1) {
            yesNo_ = 0;
            g_TownMenuMessage.close();
            return 1;
        } else if (stat == 2) {
            yesNo_ = 0;
            g_TownMenuMessage.close();
            mode_ = 10;
        }
        break;
    case 8:
        showMessage(0xc9acb, -1);
        mode_ = 1;
        break;
    case 9:
        showMessage(0xc9ad2, -1);
        mode_ = 10;
        break;
    case 10:
        if (!open) {
            askMessage(0xc9ad3, -1);
        } else {
            if (stat == 1) {
                yesNo_ = 0;
                g_TownMenuMessage.close();
                data_020f2f24.resetMode6Flag();
                mode_ = 11;
            }
            if (stat == 2) {
                yesNo_ = 0;
                g_TownMenuMessage.close();
                mode_ = 1;
            }
        }
        break;
    case 1:
    case 13:
        return 1;
    case 11:
        showMessage(0xc9ad6, -1);
        mode_ = 12;
        break;
    case 12:
        return 1;
    case 2:
        return 1;
    case 14:
        return 1;
    }
    return 0;
}

THUMB void DqvSlimeRaceEntryMenu::commandUpdate()
{
    switch (mode_) {
    case 2:
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            selectMember();
        }
        break;
    case 6:
        if (status::g_Party.gold_ >= 50) {
            mode_ = 7;
        } else {
            mode_ = 8;
        }
        break;
    case 7:
        if (status::g_Party.unk_24 != 0) {
            close();
            data_020f2f24.resetMode6();
            data_ov019_02184088.open();
            data_ov019_02184088.mode_ = 7;
        } else {
            mode_ = 9;
        }
        break;
    case 1:
    case 13:
        close();
        data_ov019_02184088.open();
        data_ov019_02184088.mode_ = 1;
        break;
    case 12:
        startRace();
        break;
    case 14:
        close();
        break;
    }
}

THUMB void DqvSlimeRaceEntryMenu::selectMember()
{
    status::g_Party.setPlayerMode();
    int result = menuItem_.execInput();
    int count = status::g_Party.getCarriageOutCount();
    switch (result) {
    case 2:
        g_TownMenuMessage.clearMessageWAITPROG();
        g_TownMenuMessage.close();
        checkMember();
        break;
    case 3:
        g_TownMenuMessage.clearMessageWAITPROG();
        g_TownMenuMessage.close();
        mode_ = 13;
        break;
    case 7:
        if (menuItem_.active_ == 0) {
            menuItem_.active_ = count - 1;
        }
        break;
    case 8:
        if (count - 1 == menuItem_.active_) {
            menuItem_.active_ = 0;
        }
        break;
    }
    if (result != 0) {
        redraw_ = 1;
    }
    menuItem_.result_ = 0;
    menuItem_.lastresult_ = 0;
    member_ = menuItem_.active_;
}

// a slime of level 20 or more, unhurt
THUMB void DqvSlimeRaceEntryMenu::checkMember()
{
    status::g_Party.setPlayerMode();
    status::g_Party.getCarriageOutCount();
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(member_)->haveStatusInfo_;
    mode_ = 6;
    if (CharacterInitData::get(info->haveStatus_.charaIndex_)->unk_38 != 0xde) {
        mode_ = 3;
    } else if ((int)info->haveStatus_.level_ < 20) {
        mode_ = 4;
    } else if (info->getHp() != info->getHpMax() || info->getMp() != info->getMpMax()) {
        mode_ = 5;
    }
    data_020f2f24.unk_50 = getPartyMemberIndex(member_);
}

THUMB void DqvSlimeRaceEntryMenu::startRace()
{
    data_020f2f24.unk_44 = data_0209d6cc.mapNo_;
    data_0209d6cc.unkfunc_dqv_02009c70();
    close();
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
}

THUMB void DqvSlimeRaceEntryMenu::showMessage(int message1, int message2)
{
    g_TownMenuMessage.openMessageForTALK();
    if (message2 == -1) {
        g_TownMenuMessage.addMessage(message1);
    } else {
        g_TownMenuMessage.addMessage(message1, message2);
    }
}

THUMB void DqvSlimeRaceEntryMenu::askMessage(int message1, int message2)
{
    g_TownMenuMessage.openMessageForTALK();
    if (message2 == -1) {
        g_TownMenuMessage.addMessage(message1);
    } else {
        g_TownMenuMessage.addMessage(message1, message2);
    }
    g_TownMenuMessage.setYesNo();
    yesNo_ = 1;
}
