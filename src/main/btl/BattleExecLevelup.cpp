// Dragon Quest V: from DQIV-DECOMP's src/main/btl/BattleExecLevelup.cpp, changed to DQV's:
// the level-up's numbers are taken once in initialize and kept in the message tasks,
// learnt spells and skills have their own messages, two at most
#include "main/btl/BattleExecLevelup.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/text/TextAPI.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"

BattleExecLevelup g_BattleExecLevelup;

THUMB void setMessage(int mes0, int mes1, int mes2, int mes3)
{
    if (g_GlobalDQ4.getPartId() == 5) {
        btl::BattleMessage::setMessage(mes0, mes1, mes2, mes3);
        return;
    }
    MenuAPI::openMessageWindowMenu();
    if (mes0 != 0) {
        MenuAPI::addMessageSerial(mes0);
    }
    if (mes1 != 0) {
        MenuAPI::addMessageSerial(mes1);
    }
    if (mes2 != 0) {
        MenuAPI::addMessageSerial(mes2);
    }
    if (mes3 != 0) {
        MenuAPI::addMessageSerial(mes3);
    }
}

THUMB void BattleExecVictory10::setup()
{
    TextAPI::setMACRO0(0x12, 0x50000000, index_);
    TextAPI::setMACRO0(0x50, 0xf0000000, level_);
    setMessage(0xc3c96, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

THUMB void BattleExecVictory11::setup()
{
    if (hpMax_ != 0) {
        TextAPI::setMACRO0(0x4d, 0xf0000000, hpMax_);
        setMessage(0xc3c98, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
    }
}

THUMB void BattleExecVictory12::setup()
{
    if (mpMax_ != 0) {
        TextAPI::setMACRO0(0x51, 0xf0000000, mpMax_);
        setMessage(0xc3c9a, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
    }
}

THUMB void BattleExecVictory12a::setup()
{
    TextAPI::setMACRO0(0x12, 0x50000000, index_);
    setMessage(0xc3c9c, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

THUMB void BattleExecVictory13::setup()
{
    TextAPI::setMACRO1(0x52, 0xf0000000, strength_);
    TextAPI::setMACRO2(0x52, 0xf0000000, agility_);
    TextAPI::setMACRO3(0x52, 0xf0000000, protection_);
    TextAPI::setMACRO4(0x52, 0xf0000000, wisdom_);
    TextAPI::setMACRO5(0x52, 0xf0000000, luck_);
    if (status::HaveAction::isBattleMode()) {
        setMessage(0xc3c9e, 0, 0, 0);
    } else {
        setMessage(0xc3da9, 0, 0, 0);
    }
    BattleAutoFeed::setMessageSend();
}

THUMB void BattleExecVictory15::setup()
{
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
    int word = status::UseAction::getWordDBIndex(actionIndex_[0]);
    TextAPI::setMACRO0(0x11, 0x70000000, word);
    TextAPI::setMACRO0(0, 0x70000000, word);
    switch (status::UseAction::getActionType(actionIndex_[0])) {
    case 1:
    case 3:
        setMessage(0xc3ca0, 0, 0, 0);
        break;
    case 2:
    case 4:
        setMessage(0xc3ca2, 0, 0, 0);
        break;
    }
    BattleAutoFeed::setMessageSend();
    index_ = 1;
}

THUMB void BattleExecVictory15::exec()
{
    if (isEnd()) {
        if (actionIndex_[index_] != 0) {
            int word = status::UseAction::getWordDBIndex(actionIndex_[index_]);
            index_++;
            TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
            TextAPI::setMACRO0(0x11, 0x70000000, word);
            TextAPI::setMACRO0(0, 0x70000000, word);
            setMessage(0xc3ca0, 0, 0, 0);
        } else {
            terminate();
        }
    }
}

THUMB void BattleExecVictory16::setup()
{
    if (status::g_Party.getLevelupPlayer() != -1) {
        counter_ = 1;
        SoundManager::restart_ = 1;
        SoundManager::playBgm(0x2a, 0);
    } else {
        counter_ = 0xb4;
    }
}

THUMB bool BattleExecVictory16::isEnd()
{
    if (counter_ > 0xb4) {
        return true;
    }
    counter_++;
    return false;
}

THUMB void BattleExecLevelup::initialize()
{
    ExecTaskManager::initialize();
    int index = status::g_Party.getLevelupPlayer();
    status::g_Party.getPlayerStatus(index)->haveStatusInfo_.levelup(0);
    status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.getDiffStatus();
    battleExecVictory10.index_ = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_;
    battleExecVictory10.level_ = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.level_;
    int action = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveAction_.getRememberingAction();
    resister(0, &battleExecVictory10);
    resister(1, &battleExecVictory11);
    resister(2, &battleExecVictory12);
    resister(3, &battleExecVictory12a);
    resister(4, &battleExecVictory13);
    resister(5, &battleExecVictory15);
    int playerIndex = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_;
    status::BaseStatus* diff = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.getDiffStatus();
    battleExecVictory11.hpMax_ = diff->hpMax_;
    battleExecVictory12.mpMax_ = diff->mpMax_;
    battleExecVictory12a.index_ = playerIndex;
    battleExecVictory13.setStatus(diff->strength_, diff->agility_, diff->protection_, diff->wisdom_, diff->luck_);
    if (action != 0) {
        resister(5, &battleExecVictory15);
        resister(6, &battleExecVictory16);
        battleExecVictory15.playerIndex_ = playerIndex;
        battleExecVictory15.setActionIndex(0, action);
        battleExecVictory15.setActionIndex(1, status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveAction_.getRememberingAction());
        battleExecVictory15.setActionIndex(4, 0);
    } else {
        resister(5, &battleExecVictory16);
    }
}

THUMB void BattleExecLevelup::terminate()
{
    ExecTaskManager::terminate();
}

THUMB BattleExecLevelup::~BattleExecLevelup()
{
}
