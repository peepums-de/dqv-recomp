// Dragon Quest V: from DQIV-DECOMP's src/ov027/MaterielMenu_CHURCH/MaterielMenu_CHURCH_MIRACLE.cpp, changed to DQV's
#include "ov026/MaterielMenu_CHURCH.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
namespace MenuTemplate_materiel {
    void MATERIEL_ICON32_5x2_CHURCH(menu::MenuItem* menuitem, int active, int max);
}
void drawChurchScreen(int activeCommand, int firstFlag);
void drawChurchMiracleScreen(int count);

THUMB void MaterielMenu_CHURCH_MIRACLE::menuSetup()
{
    status::g_Party.setBattleMode();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 2, status::g_Party.getCount());
    miracle_ = -1;
    miracleStatus_ = MIRACLE_NONE;
    listPending_ = 1;
    soundType_ = 1;
    MaterielMenu_CHURCH_ROOT::setVoice();
    for (int i = 0; i < 2; i++) {
        miracleAmount_[i] = 0;
    }
    if (data_020ef2f0.unk_18 == 1) {
        miracleStatus_ = MIRACLE_ISEND;
        MaterielMenu_CHURCH_ROOT::setupChurch();
    }
}

THUMB void MaterielMenu_CHURCH_MIRACLE::menuExecute()
{
    status::g_Party.setBattleMode();
    MenuTemplate_materiel::MATERIEL_ICON32_5x2_CHURCH(&menuItem_, menuItem_.active_, status::g_Party.getCount());
}

THUMB void MaterielMenu_CHURCH_MIRACLE::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG() && miracleStatus_ != MIRACLE_ISEND && miracleStatus_ != MIRACLE_SOUND && miracleStatus_ != MIRACLE_SOUNDEND) {
        status::g_Party.setBattleMode();
        drawChurchMiracleScreen(status::g_Party.getCount());
        menuItem_.drawActive();
        return;
    }
    drawChurchScreen(0, 0);
}

THUMB void MaterielMenu_CHURCH_MIRACLE::menuUpdate()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    status::g_Party.setBattleMode();
    if (messageUpdate() == false) {
        listUpdate();
    }
}

THUMB void MaterielMenu_CHURCH_MIRACLE::applyMiracle()
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_;
    if (miracle_ == 0) {
        statusInfo.rebirth();
        cmn::GameManager::getSingleton()->resetParty();
    } else if (miracle_ == 1) {
        statusInfo.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusPoison);
        statusInfo.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusPoison2);
    } else if (miracle_ == 2) {
        statusInfo.unkfunc_dqv_0200f148();
    }
}

THUMB void MaterielMenu_CHURCH_MIRACLE::checkGold()
{
    if (status::g_Party.gold_ >= miracleAmount_[miracle_]) {
        if (miracle_ == 0) {
            selectRevival();
        } else if (miracle_ == 1) {
            selectAntidote();
        } else if (miracle_ == 2) {
            selectAntiCurse();
        }
    } else {
        g_TownMenuMessage.close();
        selectCheckNG();
    }
}

THUMB bool MaterielMenu_CHURCH_MIRACLE::messageUpdate()
{
    int stat = g_TownMenuMessage.stat_;
    if (g_TownMenuMessage.isOpen() == false && miracleStatus_ != MIRACLE_ISEND) {
        return false;
    }
    switch (miracleStatus_) {
    case MIRACLE_NONE:
        if (stat == 1 || stat == 2) {
            g_TownMenuMessage.close();
            redraw_ = 1;
        }
        break;
    case MIRACLE_CHECK:
        if (stat == 1) {
            checkGold();
            redraw_ = 1;
        } else if (stat == 2) {
            g_TownMenuMessage.close();
            selectNG();
            redraw_ = 1;
        }
        break;
    case MIRACLE_CHECKOK:
    case MIRACLE_CHECKNG:
    case MIRACLE_NG:
        break;
    case MIRACLE_SOUND:
        if (stat == 1 || stat == 2 || g_TownMenuMessage.isMessageWAITPROG()) {
            MaterielMenu_CHURCH_ROOT::setVoice();
            g_TownMenuMessage.close();
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessageNOWAIT(getMessage(0x26));
            g_TownMenuMessage.addMessageWAITKEY();
            openRootMenu();
        }
        return true;
    case MIRACLE_ISEND:
        if (stat == 1 || stat == 2 || g_TownMenuMessage.isMessageWAITPROG()) {
            g_TownMenuMessage.close();
            selectRevivalEnd();
            redraw_ = 1;
        }
        return true;
    case MIRACLE_SOUNDEND:
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            data_020c3d30.unkfunc_dqv_02030b04(10);
            data_020c3d30.unkfunc_dqv_02030944(3, 0);
            if (miracle_ == 0) {
                miracleStatus_ = MIRACLE_ISEND;
            } else {
                miracleStatus_ = MIRACLE_SOUND;
            }
            applyMiracle();
        }
        return true;
    }
    if (g_TownMenuMessage.isMessageWAITPROG() == false) {
        return true;
    }
    return false;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::setAmount()
{
    setPartyMode(1);
    int lv = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_.haveStatus_.level_;
    miracleAmount_[0] = (lv * lv + 10) / 10 * 10;
    miracleAmount_[1] = 5;
    miracleAmount_[2] = lv * 30;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectMember()
{
    redraw_ = 1;
    int active = menuItem_.active_;
    int playerID = status::g_Party.getPlayerStatus(active)->haveStatusInfo_.haveStatus_.playerIndex_;
    switch (isMiracle(active, miracle_)) {
    case 0:
        activeChara_ = active;
        miracleStatus_ = MIRACLE_CHECK;
        setAmount();
        selectGoldCheck();
        break;
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        TextAPI::setMACRO0(0x12, 0x50000000, playerID);
        g_TownMenuMessage.addMessage(getMiracleMessage(2));
        g_TownMenuMessage.setMessageLastCursor(true);
        miracleStatus_ = MIRACLE_SOUND;
        break;
    case 1:
        if (miracle_ == 2) {
            g_TownMenuMessage.openMessageForTALK();
            TextAPI::setMACRO0(0x12, 0x50000000, playerID);
            g_TownMenuMessage.addMessage(getMessage(0x1f), getMessage(0x20));
            g_TownMenuMessage.setMessageLastCursor(true);
            miracleStatus_ = MIRACLE_SOUND;
        }
        break;
    }
}

THUMB bool MaterielMenu_CHURCH_MIRACLE::listUpdate()
{
    if (g_TownMenuMessage.isMessageWAITPROG() == false) {
        return false;
    }
    if (listPending_) {
        listPending_ = 0;
        redraw_ = 1;
        return false;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(5, 2, status::g_Party.getCount());
    if (result != 0) {
        if (result == 2) {
            selectMember();
            return true;
        }
        if (result == 3) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x25));
            miracleStatus_ = MIRACLE_SOUND;
            redraw_ = 1;
            return true;
        }
        activeChara_ = menuItem_.active_;
        int activeChara = activeChara_;
        unkfunc_dqv_ov019_0217c5ac()->member_ = activeChara;
        redraw_ = 1;
        return true;
    }
    return false;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectRevival()
{
    g_TownMenuMessage.close();
    int playerID = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_.haveStatus_.playerIndex_;
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerID);
    g_TownMenuMessage.addMessage(getMessage(0x16));
    g_TownMenuMessage.addMessage(getMessage(0x17));
    g_TownMenuMessage.addMessageWAITKEY();
    data_020ef2f0.unk_18 = 3;
    miracleStatus_ = MIRACLE_SOUNDEND;
    unkfunc_dqv_02034660();
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectRevivalEnd()
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_;
    g_TownMenuMessage.close();
    if (data_020ef2f0.unk_18 == 3) {
        redraw_ = 1;
        payOutMiracle();
        close();
        cmn::GameManager::getSingleton()->playerManager_->setLock(1);
        cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 0;
        BillboardCharacter::setAllCharaAnim(0);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        return;
    }
    cmn::GameManager::getSingleton()->playerManager_->setLock(0);
    cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 1;
    BillboardCharacter::setAllCharaAnim(1);
    int playerID = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_.haveStatus_.playerIndex_;
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(0x12, 0x50000000, playerID);
    g_TownMenuMessage.addMessage(getMessage(0x18));
    data_020ef2f0.unk_18 = 0;
    miracleStatus_ = MIRACLE_SOUND;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectAntidote()
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_;
    g_TownMenuMessage.close();
    int playerID = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_.haveStatus_.playerIndex_;
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerID);
    g_TownMenuMessage.addMessage(getMessage(0x1c));
    g_TownMenuMessage.addMessageWAITKEY();
    payOutMiracle();
    miracleStatus_ = MIRACLE_SOUNDEND;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectAntiCurse()
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_;
    g_TownMenuMessage.close();
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(activeChara_)->haveStatusInfo_.haveStatus_.playerIndex_);
    g_TownMenuMessage.addMessage(getMessage(0x22));
    g_TownMenuMessage.addMessageWAITKEY();
    payOutMiracle();
    miracleStatus_ = MIRACLE_SOUNDEND;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectGoldCheck()
{
    int playerID = status::g_Party.getPlayerIndex(activeChara_);
    g_TownMenuMessage.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerID);
    TextAPI::setMACRO0(0x41, 0xf0000000, miracleAmount_[0]);
    TextAPI::setMACRO0(0x40, 0xf0000000, miracleAmount_[1]);
    TextAPI::setMACRO0(0x28, 0xf0000000, miracleAmount_[2]);
    g_TownMenuMessage.addMessage(getMiracleMessage(0));
    g_TownMenuMessage.setYesNo();
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectCheckNG()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(0x24));
    miracleStatus_ = MIRACLE_SOUND;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::selectNG()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(0x23));
    miracleStatus_ = MIRACLE_SOUND;
}

// 0: the miracle can be done, 1: a cursed item is only carried, 2: not needed
THUMB int MaterielMenu_CHURCH_MIRACLE::isMiracle(int index, int miracle)
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    switch (miracle) {
    case 0:
        if (statusInfo.isDeath()) {
            return 0;
        }
        break;
    case 1:
        if (statusInfo.statusChange_.isEnable(status::StatusChange::StatusPoison) || statusInfo.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            return 0;
        }
        break;
    case 2:
        if (statusInfo.isSpell()) {
            return 0;
        }
        if (statusInfo.haveItem_.isCurseItem()) {
            return 1;
        }
        break;
    }
    return 2;
}

THUMB void MaterielMenu_CHURCH_MIRACLE::payOutMiracle()
{
    int gold = status::g_Party.gold_;
    int setGold = gold - miracleAmount_[miracle_];
    status::g_Party.setGold(setGold);
}

THUMB void MaterielMenu_CHURCH_MIRACLE::openRootMenu()
{
    close();
    data_ov019_02185f50.open();
    data_ov019_02185f50.menuItem_.active_ = 0;
    data_ov019_02185f50.firstFlag_ = 0;
}

// kind 0: the price, 2: not needed
THUMB int MaterielMenu_CHURCH_MIRACLE::getMiracleMessage(int kind)
{
    int index = 0;
    switch (kind) {
    case 0:
        if (miracle_ == 0) {
            index = 0x15;
        }
        if (miracle_ == 1) {
            index = 0x1b;
        }
        if (miracle_ == 2) {
            index = 0x21;
        }
        break;
    case 1:
        if (miracle_ == 0) {
            index = 0x15;
        }
        if (miracle_ == 1) {
            index = 0x1b;
        }
        if (miracle_ == 2) {
            index = 0x21;
        }
        break;
    case 2:
        if (miracle_ == 0) {
            index = 0x14;
        }
        if (miracle_ == 1) {
            index = 0x1a;
        }
        if (miracle_ == 2) {
            index = 0x1e;
        }
        break;
    }
    return getMessage(index);
}

THUMB int MaterielMenu_CHURCH_MIRACLE::getMessage(int index)
{
    ChurchMessageRecord* record = ChurchMessageData::get(index);
    if (MaterielMenu_CHURCH_ROOT::s_priest == 1) {
        return record->priest_;
    }
    return record->sister_;
}
