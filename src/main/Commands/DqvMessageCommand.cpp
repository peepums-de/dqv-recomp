// Dragon Quest V: DQV's message and menu script commands of main: DQIV
// ScriptCommand.cpp's cmd_message1, cmd_message2 and cmd_random_message (the
// first two command classes in DQV), __cmd_menu_yes_no and
// __cmd_message_with_sound, CommonCommand.cpp's cmd_set_message_sound and
// __cmd_message1_self_closing, and DQV's own (text macros, screen messages).
// The commands are named by address (cmd_dqv_<address>) where DQIV has no
// counterpart.
#pragma ipa file
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/Commands/DqvScriptCommand.hpp"
#include "main/Commands/CommonScriptCommand.hpp"
#include "main/dss/Random.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseItem.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/text/TextAPI.hpp"

THUMB void __cmd_message1::initialize(char* scriptParam)
{
    PARAM_MESSAGE1* param = (PARAM_MESSAGE1*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, index);
    if (g_GlobalDQ4.isPartId(6) != 0) {
        FieldWindowSystem::getSingleton()->openMessage(param->message, param->count);
    } else if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        for (unsigned int i = 0; i < param->count; i++) {
            TownWindowSystem::getSingleton()->addCommonMessage(param->message + i);
        }
    } else {
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(param->message, param->count);
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param->message + param->count - 1);
}

THUMB int __cmd_message1::isEnd()
{
    return 1;
}

__cmd_message1 g_cmd_message1;

THUMB void __cmd_message2::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    int message[8];
    message[0] = param[0];
    message[1] = param[1];
    message[2] = param[2];
    message[3] = param[3];
    message[4] = param[4];
    message[5] = param[5];
    message[6] = param[6];
    message[7] = param[7];
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (message[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, index);
    if (g_GlobalDQ4.isPartId(6) != 0) {
        FieldWindowSystem::getSingleton()->openCommonMessage();
        for (int i = 0; i < 8; i++) {
            int mes = message[i];
            if (mes != 0) {
                FieldWindowSystem::getSingleton()->addCommonMessage(mes);
            }
        }
    } else {
        if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
            TownWindowSystem::getSingleton()->unkfunc_dqv_02148d28();
        }
        for (int i = 0; i < 8; i++) {
            int mes = message[i];
            if (mes != 0) {
                TownWindowSystem::getSingleton()->addCommonMessage(mes);
            }
        }
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(message[count - 1]);
}

THUMB int __cmd_message2::isEnd()
{
    return 1;
}

__cmd_message2 g_cmd_message2;

THUMB void __cmd_dqv_0202c354::initialize(char* scriptParam)
{
    g_cmd_message1.initialize(scriptParam);
}

THUMB int __cmd_dqv_0202c354::isEnd()
{
    if (g_GlobalDQ4.isPartId(6) != 0) {
        if (FieldWindowSystem::getSingleton()->message_enable_ == 0) {
            return 1;
        }
    } else {
        if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() && !TownWindowSystem::getSingleton()->isOpen()) {
            return 1;
        }
    }
    return 0;
}

__cmd_dqv_0202c354 g_cmd_dqv_0202c354;

THUMB void __cmd_dqv_0202c3a4::initialize(char* scriptParam)
{
    g_cmd_message2.initialize(scriptParam);
}

THUMB int __cmd_dqv_0202c3a4::isEnd()
{
    if (g_GlobalDQ4.isPartId(6) != 0) {
        if (FieldWindowSystem::getSingleton()->message_enable_ == 0) {
            return 1;
        }
    } else {
        if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() && !TownWindowSystem::getSingleton()->isOpen()) {
            return 1;
        }
    }
    return 0;
}

__cmd_dqv_0202c3a4 g_cmd_dqv_0202c3a4;

THUMB int cmd_dqv_0202c3f4()
{
    TextAPI::setMACRO0(1, 0x50000000, data_020ef2f0.unk_40.unk_10);
    return 1;
}

// DQV: macro 0x12 the member just taken back, else the first living member
// whose bag is not full (or the first living one that can grow)
THUMB int cmd_dqv_0202c410()
{
    int member = data_020ef2f0.unk_40.unk_12;
    if (member != 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, member);
        data_020ef2f0.unk_40.unk_12 = 0;
        return 1;
    }
    status::g_Party.setPlayerMode();
    int i = 0;
    int found = 0;
    int first = 0;
    for (; i < status::g_Party.getCount(); i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (!info->isDeath()) {
            if (info->isGrowType() == 1 && first == 0) {
                first = info->haveStatus_.playerIndex_;
            }
            if (info->haveItem_.getCount() != 0xc) {
                found = info->haveStatus_.playerIndex_;
                TextAPI::setMACRO0(0x12, 0x50000000, found);
                break;
            }
        }
    }
    if (found == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, first);
    }
    return 1;
}

THUMB int cmd_dqv_0202c4dc(int* param)
{
    TextAPI::setMACRO0(0x12, 0x50000000, param[0]);
    return 1;
}

// DQV: macro 0x12 the param[0]th living member
THUMB int cmd_dqv_0202c4f0(int* param)
{
    status::g_Party.setPlayerMode();
    int alive[4] = {-1};
    for (int i = 0; i < 4; i++) {
        alive[i] = -1;
    }
    int count = status::g_Party.getCarriageOutCount();
    int n = 0;
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (!info->isDeath()) {
            alive[n] = info->haveStatus_.playerIndex_;
            n++;
        }
    }
    TextAPI::setMACRO0(0x12, 0x50000000, alive[param[0] - 1]);
    return 1;
}

// DQV: macro 0x12 a member (0x10 and up: a kept member's record)
THUMB int cmd_dqv_0202c56c(int* param)
{
    unsigned int member = param[0];
    if (member > 0xf) {
        member = getMemberStoreBase(member);
    }
    TextAPI::setMACRO0(0x12, 0x50000000, member);
    return 1;
}

// DQV: macro 0x12 the param[0]th member, the living first
THUMB int cmd_dqv_0202c58c(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int alive[4] = {-1};
    for (int i = 0; i < 4; i++) {
        alive[i] = -1;
    }
    int dead[4] = {-1};
    for (int i = 0; i < 4; i++) {
        dead[i] = -1;
    }
    int aliveCount = 0;
    int deadCount = 0;
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 1) {
            dead[deadCount] = i;
            deadCount++;
        } else {
            alive[aliveCount] = i;
            aliveCount++;
        }
    }
    for (int i = 0; i < deadCount; i++) {
        alive[aliveCount + i] = dead[i];
    }
    if (alive[param[0] - 1] == -1) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(alive[0])->haveStatusInfo_.haveStatus_.playerIndex_);
    } else {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(alive[param[0] - 1])->haveStatusInfo_.haveStatus_.playerIndex_);
    }
    return 1;
}

THUMB int cmd_dqv_0202c67c(int* param)
{
    if (g_GlobalDQ4.isPartId(5) != 0) {
        TextAPI::setMACRO0(0xd, 0x60000000, param[0]);
    } else {
        TextAPI::setMACRO0(0xd, 0x60000000, getMemberStoreBase(param[0]));
    }
    return 1;
}

THUMB int cmd_dqv_0202c6b4(int* param)
{
    TextAPI::setMACRO0(0x11, 0x70000000, param[0]);
    return 1;
}

THUMB int cmd_dqv_0202c6c8(int* param)
{
    int value = param[0];
    if (value == 0) {
        TextAPI::setMACRO0(0xa, 0x40000000, data_020ef2f0.unk_40.unk_14);
        data_020ef2f0.unk_40.unk_14 = 0;
    } else {
        TextAPI::setMACRO0(0xa, 0x40000000, value);
    }
    return 1;
}

// DQV: the sugoroku board of this map (by the map type): macro 0x70 its record's unk_09
THUMB int cmd_dqv_0202c6fc()
{
    int board = 0;
    int found = 0;
    switch (data_0209d6cc.mapType_) {
    case 0xd:
        board = 1;
        break;
    case 0x4b:
        board = 2;
        break;
    case 0x4f:
        board = 3;
        break;
    case 0x50:
        board = 4;
        break;
    case 0x51:
        board = 5;
        break;
    }
    SugorokuData::load();
    int count = SugorokuData::s_table.count_;
    for (int i = 0; i < count; i++) {
        if (board == ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(i, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->last_) {
            found = i;
        }
    }
    TextAPI::setMACRO0(0x70, 0xf0000000, ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(found, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_09);
    SugorokuData::unload();
    return 1;
}

THUMB int cmd_dqv_0202c7b4(int* param)
{
    MaterielMenu_WINDOW_MANAGER::getSingleton()->openMoneyWindow(param[0]);
    return 1;
}

THUMB void __cmd_menu_yes_no::initialize(char* scriptParam)
{
    PARAM_MENU_YES_NO* param = (PARAM_MENU_YES_NO*)scriptParam;
    g_TownMenuMessage.setYesNo(param->position);
    type_ = param->type;
    index_ = param->index;
    position_ = param->position;
}

THUMB int __cmd_menu_yes_no::isEnd()
{
    if (g_GlobalDQ4.isPartId(4) != 0) {
        if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() || TownWindowSystem::getSingleton()->isOpen()) {
            return 0;
        }
    } else {
        if (FieldWindowSystem::getSingleton()->message_enable_ != 0) {
            return 0;
        }
    }
    menu::MenuBase::MENUBASE_STAT stat = g_TownMenuMessage.stat_;
    if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
        setFlag(true);
        return true;
    }
    if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        setFlag(false);
        return true;
    }
    return false;
}

THUMB void __cmd_menu_yes_no::setFlag(bool flag)
{
    switch (type_) {
        case 2:
            if (flag) {
                data_020d432c.set(index_);
            } else {
                data_020d432c.remove(index_);
            }
            break;
        case 1:
            if (flag) {
                data_020d42ac.set(index_);
            } else {
                data_020d42ac.remove(index_);
            }
            break;
        case 0:
            if (flag) {
                data_020d43ac.set(index_);
            } else {
                data_020d43ac.remove(index_);
            }
            break;
    }
}

__cmd_menu_yes_no g_cmd_menu_yes_no;

THUMB void __cmd_dqv_0202c8bc::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int type = param[0];
    MaterielMenu_WINDOW_MANAGER::getSingleton()->extraImuruEnd_ = type;
    if (g_GlobalDQ4.isPartId(4) == 1) {
        data_020d9af0.menuType_ = 0x11;
        data_020d9af0.state_ = 7;
    } else {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(0x11);
    }
    g_cmnPartyInfo.unk_c0[0] = ctrl;
    type_ = param[0];
    if (param[0] == 1) {
        status::g_Party.setNormalMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            int give = 1;
            int j;
            int index = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            for (j = 0; j < 9; j++) {
                if (index == data_020d4478.unk_dqv_264[j]) {
                    give = 0;
                }
            }
            if (give != 0) {
                unkfunc_dqv_0202c9d0(i);
            }
            unkfunc_dqv_0202ca2c(i);
        }
        for (int j = 0; j < 9; j++) {
            int member = data_020d4478.unk_dqv_264[j];
            status::g_Party.add(member, 1);
            if (member != 1) {
                int chara = g_MemberStore[member].charaIndex_;
                if (chara > 0xf) {
                    setMemberStoreAtJisan(member, 0);
                } else {
                    setMemberStoreAtLuida(member, 0);
                }
            }
        }
        data_020d4718.unkfunc_dqv_020326dc(3);
        data_020d445c = 2;
    }
}

THUMB void __cmd_dqv_0202c8bc::unkfunc_dqv_0202c9d0(int index)
{
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    status::HaveItem* items = &info->haveItem_;
    int count = items->getCount();
    int equipped = 0;
    for (int i = 0; i < count; i++) {
        if (items->isEquipment(i)) {
            equipped++;
        }
    }
    for (int i = equipped; i < count; i++) {
        status::UseItem::give(info, equipped, status::g_Party.getHaveItemSack(), -1);
    }
}

THUMB void __cmd_dqv_0202c8bc::unkfunc_dqv_0202ca2c(int index)
{
    int player = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_;
    if (status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.type_ == 5) {
        status::g_Party.del(0);
        setMemberStoreAtJisan(player, 1);
        return;
    }
    status::g_Party.del(0);
    if (player != 1) {
        setMemberStoreAtLuida(player, 1);
    }
}

THUMB int __cmd_dqv_0202c8bc::isEnd()
{
    if (g_GlobalDQ4.isPartId(4) == 1) {
        if (data_020d9af0.state_ == 8) {
            return 1;
        }
        return 0;
    }
    if (MaterielMenu_WINDOW_MANAGER::getSingleton()->endWindow_ != 0) {
        if (type_ == 0) {
            char* name = "zaout";
            g_Stage.setMapName(name);
        }
        return 1;
    }
    return 0;
}

__cmd_dqv_0202c8bc g_cmd_dqv_0202c8bc;

// DQIV's cmd_random_message
THUMB int cmd_dqv_0202cac8(int* param)
{
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    int message[7];
    message[0] = param[1];
    message[1] = param[2];
    message[2] = param[3];
    message[3] = param[4];
    message[4] = param[5];
    message[5] = param[6];
    message[6] = param[7];
    int select = dssrand::rand(param[0]);
    cmn::g_talkSound.setMessageSound(param[0], index);
    TownWindowSystem::getSingleton()->unkfunc_dqv_02148d28();
    int mes = message[select];
    TownWindowSystem::getSingleton()->addCommonMessage(mes);
    cmn::PartyTalk::getSingleton()->setPreMessageNo(mes);
    return 1;
}

THUMB void __cmd_message_with_sound::initialize(char* scriptParam)
{
    PARAM_MESSAGE_WITH_SOUND* param = (PARAM_MESSAGE_WITH_SOUND*)scriptParam;
    preMusicNo_ = SoundManager::bgmIndex_;
    musicNo_ = param->sound;
    playTime_ = param->frame + STOP_WAIT_COUNT;
    lastMessage_ = 0;
    flag_ = param->flag;
    wait_ = param->automes;
    soundCount_ = 0;
    stopSound_ = 0;
    playEnd_ = 0;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, index);
    g_TownMenuMessage.openMessageForTALK();
    if (param->count == 1) {
        g_TownMenuMessage.addMessageNOWAIT(param->message);
        cmn::PartyTalk::getSingleton()->setPreMessageNo(param->message);
    } else if (param->count == 2) {
        lastMessage_ = param->message + 1;
        g_TownMenuMessage.addMessageNOWAIT(param->message);
        cmn::PartyTalk::getSingleton()->setPreMessageNo(lastMessage_);
    } else if (param->count >= 3) {
        lastMessage_ = param->message + param->count - 1;
        g_TownMenuMessage.addMessageCount(param->message, param->count - 2);
        g_TownMenuMessage.addMessageNOWAIT(param->message + param->count - 2);
        cmn::PartyTalk::getSingleton()->setPreMessageNo(lastMessage_);
    }
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void __cmd_message_with_sound::execute()
{
    if (g_TownMenuMessage.isMessageWAITPROG()) {
        if (stopSound_ == 0 && lastMessage_ != 0) {
            stopSound_ = 1;
            g_TownMenuMessage.close();
            g_TownMenuMessage.clearMessageWAITPROG();
        } else if (soundCount_ == -1) {
            g_TownMenuMessage.clearMessageWAITPROG();
            if (wait_ == 0) {
                playEnd_ = 1;
            }
        } else if (soundCount_ == STOP_WAIT_COUNT) {
            SoundManager::restart_ = 1;
            SoundManager::play(musicNo_, 5);
            soundCount_++;
        } else if (soundCount_ <= playTime_) {
            soundCount_++;
        } else if (soundCount_ > playTime_) {
            if (flag_ == 0) {
                SoundManager::play(preMusicNo_, 5);
            }
            soundCount_ = -1;
        }
    } else if (stopSound_ == 1) {
        if (!g_TownMenuMessage.isOpen()) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessageNOWAIT(lastMessage_);
            g_TownMenuMessage.addMessageWAITKEY();
        }
    }
}

THUMB int __cmd_message_with_sound::isEnd()
{
    if (wait_ == 1) {
        menu::MenuBase::MENUBASE_STAT stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
            g_TownMenuMessage.close();
            playEnd_ = 1;
            wait_ = 0;
        }
        return false;
    }
    if (playEnd_ == 1 && wait_ == 0) {
        g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        g_TownMenuMessage.close();
        return true;
    }
    return false;
}

__cmd_message_with_sound g_cmd_message_with_sound;

THUMB int cmd_set_message_sound(int* param)
{
    cmn::TalkSoundManager::MESSAGESOUND sound;
    int type[7];
    type[0] = param[1];
    type[1] = param[2];
    type[2] = param[3];
    type[3] = param[4];
    type[4] = param[5];
    type[5] = param[6];
    type[6] = param[7];
    for (unsigned int i = 0; i < (unsigned int)param[0]; i++) {
        switch (type[i]) {
        case 0:
            sound = cmn::TalkSoundManager::MESSAGESOUND_NONE;
            break;
        case 1:
            sound = cmn::TalkSoundManager::MESSAGESOUND_HIGH;
            break;
        case 2:
            sound = cmn::TalkSoundManager::MESSAGESOUND_MIDDLE;
            break;
        case 3:
            sound = cmn::TalkSoundManager::MESSAGESOUND_LOW;
            break;
        case 4:
            sound = cmn::g_talkSound.getPlayerVoice();
            break;
        case 5:
            sound = cmn::g_talkSound.getMostHeroicVoice();
            break;
        }
        cmn::g_talkSound.setOrderMessage(sound);
    }
    return 1;
}

THUMB void __cmd_message1_self_closing::initialize(char* scriptParam)
{
    PARAM_MESSAGE1_SELF_CLOSING* param = (PARAM_MESSAGE1_SELF_CLOSING*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
    cmn::g_talkSound.setMessageSound(1, -1);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(param->message);
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param->message);
    cmn::GameManager::getSingleton()->playerManager_->setLock(1);
}

THUMB void __cmd_message1_self_closing::execute()
{
    count_++;
}

THUMB int __cmd_message1_self_closing::isEnd()
{
    if (count_ >= countFrame_) {
        g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        g_TownMenuMessage.close();
        cmn::GameManager::getSingleton()->playerManager_->setLock(0);
        return true;
    }
    return false;
}

__cmd_message1_self_closing g_cmd_message1_self_closing;

// DQV: a message, the window shaking param[1] times
THUMB void __cmd_dqv_0202ce50::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(1, index);
    s_draw->shakeRequest_ = param[1];
    if (g_GlobalDQ4.isPartId(6) != 0) {
        FieldWindowSystem::getSingleton()->openCommonMessage();
        FieldWindowSystem::getSingleton()->addCommonMessage(param[0]);
    } else {
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d28();
        TownWindowSystem::getSingleton()->addCommonMessage(param[0]);
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param[0]);
}

THUMB int __cmd_dqv_0202ce50::isEnd()
{
    return 1;
}

__cmd_dqv_0202ce50 g_cmd_dqv_0202ce50;

// DQV: a message printed slowly (param[1] frames between steps), then waits for the window
THUMB void __cmd_dqv_0202cef4::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(1, index);
    s_draw->printDelay_ = param[1];
    if (g_GlobalDQ4.isPartId(6) != 0) {
        FieldWindowSystem::getSingleton()->openCommonMessage();
        FieldWindowSystem::getSingleton()->addCommonMessage(param[0]);
    } else {
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d94();
        TownWindowSystem::getSingleton()->addCommonMessage(param[0]);
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param[0]);
}

THUMB int __cmd_dqv_0202cef4::isEnd()
{
    if (g_GlobalDQ4.isPartId(6) != 0) {
        if (FieldWindowSystem::getSingleton()->message_enable_ == 0) {
            return 1;
        }
    } else {
        if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() && !TownWindowSystem::getSingleton()->isOpen()) {
            return 1;
        }
    }
    return 0;
}

__cmd_dqv_0202cef4 g_cmd_dqv_0202cef4;

// DQV: cmd_message1 on the screen window, until a key closes it
THUMB void __cmd_dqv_0202cfd4::initialize(char* scriptParam)
{
    PARAM_MESSAGE1* param = (PARAM_MESSAGE1*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, index);
    g_TownMenuMessage.openMessageForSCREEN();
    g_TownMenuMessage.addMessageCount(param->message, param->count);
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param->message + param->count - 1);
}

THUMB int __cmd_dqv_0202cfd4::isEnd()
{
    menu::MenuBase::MENUBASE_STAT stat = g_TownMenuMessage.stat_;
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        g_TownMenuMessage.close();
        return 1;
    }
    return 0;
}

__cmd_dqv_0202cfd4 g_cmd_dqv_0202cfd4;

// DQV: cmd_message2 on the screen window, until a key closes it
THUMB void __cmd_dqv_0202d06c::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    int message[8];
    message[0] = param[0];
    message[1] = param[1];
    message[2] = param[2];
    message[3] = param[3];
    message[4] = param[4];
    message[5] = param[5];
    message[6] = param[6];
    message[7] = param[7];
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (message[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, index);
    g_TownMenuMessage.openMessageForSCREEN();
    for (int i = 0; i < count; i++) {
        g_TownMenuMessage.addMessage(message[i]);
    }
    // DQV takes the entry after the last one
    cmn::PartyTalk::getSingleton()->setPreMessageNo(message[count]);
}

THUMB int __cmd_dqv_0202d06c::isEnd()
{
    menu::MenuBase::MENUBASE_STAT stat = g_TownMenuMessage.stat_;
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        g_TownMenuMessage.close();
        return 1;
    }
    return 0;
}

__cmd_dqv_0202d06c g_cmd_dqv_0202d06c;
