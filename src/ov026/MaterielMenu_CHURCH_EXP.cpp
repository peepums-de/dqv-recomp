// Dragon Quest V: the church tells each member's experience to the next level
// (DQIV-DECOMP's MaterielMenu_CHURCH_ROOT::selectNextExp, a menu of its own in DQV)
#include "ov026/MaterielMenu_CHURCH.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/data/LevelData.hpp"

void drawChurchScreen(int activeCommand, int firstFlag);

THUMB void MaterielMenu_CHURCH_EXP::menuSetup()
{
    status::g_Party.setBattleMode();
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    expMessageCount_ = 0;
    firstFlag_ = 1;
    MaterielMenu_CHURCH_ROOT::setVoice();
}

THUMB void MaterielMenu_CHURCH_EXP::menuExecute()
{
}

THUMB void MaterielMenu_CHURCH_EXP::menuDraw()
{
    drawChurchScreen(0, 0);
}

THUMB void MaterielMenu_CHURCH_EXP::menuUpdate()
{
    rootUpdate();
}

THUMB bool MaterielMenu_CHURCH_EXP::rootUpdate()
{
    int stat = g_TownMenuMessage.stat_;
    if (stat == 1 || stat == 2) {
        g_TownMenuMessage.restartMessage();
        selectNextExp();
        redraw_ = 1;
        return false;
    }
    if (!g_TownMenuMessage.isOpen()) {
        selectNextExp();
        redraw_ = 1;
        return false;
    }
    return true;
}

THUMB void MaterielMenu_CHURCH_EXP::selectNextExp()
{
    status::g_Party.setPlayerMode();
    if (firstFlag_ != 0) {
        oneMessage(0x10);
        g_TownMenuMessage.setMessageCursor(true);
        firstFlag_ = 0;
        return;
    }
    int count = expMessageCount_;
    if (count >= status::g_Party.getCount()) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(getMessage(0x26));
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_02185f50.open();
        data_ov019_02185f50.menuItem_.active_ = 0;
        data_ov019_02185f50.firstFlag_ = 0;
        return;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(count)->haveStatusInfo_;
    int exp = statusInfo.getLevelupExp();
    if (statusInfo.haveStatus_.isGrowType() == false) {
        expMessageCount_++;
        selectNextExp();
        return;
    }
    int levelMax = CharacterInitData::get(statusInfo.haveStatus_.charaIndex_)->levelMax_;
    if (levelMax == statusInfo.haveStatus_.level_) {
        TextAPI::setMACRO0(6, 0x50000000, statusInfo.haveStatus_.playerIndex_);
        g_TownMenuMessage.addMessage(getMessage(0x11));
        g_TownMenuMessage.setMessageCursor(true);
    } else {
        TextAPI::setMACRO0(6, 0x50000000, statusInfo.haveStatus_.playerIndex_);
        TextAPI::setMACRO0(8, 0xf0000000, exp);
        g_TownMenuMessage.addMessage(getMessage(0x12));
        g_TownMenuMessage.setMessageCursor(true);
    }
    expMessageCount_++;
}

THUMB void MaterielMenu_CHURCH_EXP::oneMessage(int mess)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(mess));
}

THUMB int MaterielMenu_CHURCH_EXP::getMessage(int index)
{
    ChurchMessageRecord* record = ChurchMessageData::get(index);
    if (MaterielMenu_CHURCH_ROOT::s_priest == 1) {
        return record->priest_;
    }
    return record->sister_;
}
