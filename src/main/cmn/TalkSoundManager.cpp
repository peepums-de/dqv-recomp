// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/TalkSoundManager.cpp, changed to DQV's
#include "main/cmn/TalkSoundManager.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/menu/UiMsg.hpp"

cmn::TalkSoundManager cmn::g_talkSound;


THUMB void cmn::TalkSoundManager::setup()
{
    this->index_ = 0;
    this->orderDataCount_ = 0;
    this->charaNo_ = 0;  // DQV: the voice and the order are cleared too
    for (int i = 0; i < 33; i++) {
        this->orderSound_[i] = MESSAGESOUND_STOP;
    }
}

THUMB void cmn::TalkSoundManager::setVoice(int charaNo)
{
  this->charaNo_ = charaNo;
  return;
}

THUMB void cmn::TalkSoundManager::setMessageSound(int count, int index)
{
    int order[33];

    ui_MsgSndSet(getDefaultMessageSound());

    if (orderDataCount_ > 0) {
        int sound;
        int i = 0;
        if (count > 0) {
            do {
                sound = getOrderMessageSound();
                if (sound != MESSAGESOUND_STOP) {
                    order[i] = sound;
                } else {
                    order[i] = MESSAGESOUND_STOP;
                    ui_MsgSndSet(order);
                    return;
                }
                i++;
            } while (i < count);
        }
        order[count] = MESSAGESOUND_STOP;
        ui_MsgSndSet(order);
        return;
    }

    if (index == -1) {
        return;
    }
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    if (manager->character_[index]->checkVoice() != 1) {
        return;
    }
    ui_MsgSndSet(TownCharacterManager::getSingleton()->character_[index]->getVoice());
}

THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getOrderMessageSound()
{
    MESSAGESOUND sound = MESSAGESOUND_STOP;
    if (index_ < orderDataCount_) {
        sound = orderSound_[index_];
        index_++;
        if (index_ >= orderDataCount_) {
            index_ = 0;
            orderDataCount_ = 0;
        }
    }
    return sound;
}


// DQV: the talking character's record in dq5ds_chara_data.dat gives its voice
THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getDefaultMessageSound()
{
    MESSAGESOUND sound = MESSAGESOUND_NONE;
    for (unsigned int i = 0; i < CharaData::s_table.count_; i++) {
        if (charaNo_ == CharaData::get(i)->id) {
            switch (CharaData::get(i)->getVoice()) {
            case 1: sound = MESSAGESOUND_HIGH;   break;
            case 2: sound = MESSAGESOUND_MIDDLE; break;
            case 3: sound = MESSAGESOUND_LOW;    break;
            }
            break;
        }
    }
    return sound;
}

THUMB void cmn::TalkSoundManager::setOrderMessage(MESSAGESOUND sound)
{
    orderSound_[orderDataCount_] = sound;
    orderDataCount_++;
}

THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getCharacterVoice(int charaNo)
{
    int saved = charaNo_;
    charaNo_ = TownCharacterManager::getSingleton()->getCharaIndex(charaNo);
    MESSAGESOUND sound = getDefaultMessageSound();
    charaNo_ = saved;
    return sound;
}

THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getPlayerVoice()
{
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();

    for (int i = 0; i < count; i++)
    {
        bool alive = !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath();
        if (alive == 1)
        {
            // DQV: the character's number from its icon
            int no = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.getIconIndex();
            int charaNo = charaNo_;
            charaNo_ = no;
            MESSAGESOUND sound = getDefaultMessageSound();
            charaNo_ = charaNo;
            return sound;
        }
    }
    return MESSAGESOUND_MIDDLE;
}


THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getPlayerVoice(int charaNo)
{
    status::g_Party.setDisplayMode();
    int saved = charaNo_;
    charaNo_ = charaNo;
    MESSAGESOUND sound = getDefaultMessageSound();
    charaNo_ = saved;
    return sound;
}

THUMB cmn::TalkSoundManager::MESSAGESOUND cmn::TalkSoundManager::getMostHeroicVoice()
{
    status::g_Party.setDisplayMode();
    int CarriageOutCount = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < CarriageOutCount; i++)
    {
        bool alive = !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath();
        if (alive == true)
        {
            int type = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            if (type == 1)  // DQV: the hero only
            {
                int no = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.getIconIndex();
                int charaNo = charaNo_;
                charaNo_ = no;
                MESSAGESOUND sound = getDefaultMessageSound();
                charaNo_ = charaNo;
                return sound;
            }
        }
    }

    status::g_Party.setPlayerMode();
    CarriageOutCount = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < CarriageOutCount; i++)
    {
        bool alive = !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath();
        if (alive == true)
        {
            int no = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.getIconIndex();
            int charaNo = charaNo_;
            charaNo_ = no;
            MESSAGESOUND sound = getDefaultMessageSound();
            charaNo_ = charaNo;
            return sound;
        }
    }

    return getPlayerVoice();
}