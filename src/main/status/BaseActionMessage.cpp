// Dragon Quest V: from DQIV-DECOMP's src/main/status/BaseActionMessage.cpp, changed to
// DQV's (main 0x0203B854-0x0203CDF8). DQV's functions are static and take the
// action index; the action and split message tables are LevelData files
// (ActionData, SplitMessageData), their last records kept in data_020de710 and
// messageData_. DQV has more split message cases (the party's and the
// targets' counts, more statuses, the Inpas's coffers and pots, a random one).
#include "main/status/BaseActionMessage.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/GameFlag.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/dss/Random.hpp"
#include "ov003/status/MonsterParty.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"


status::BaseActionMessageData status::messageData_;

THUMB void status::BaseActionMessage::setExecMessage(int actionIndex, status::UseActionMessage* message)
{
    message->execMessage_[0] = getExecMessage(actionIndex, 0);
    message->execMessage_[1] = getExecMessage(actionIndex, 1);
    message->execMessage_[2] = getExecMessage(actionIndex, 2);
    message->execMessage_[3] = getExecMessage(actionIndex, 3);
}

// defined after the first function: it follows messageData_ (DqvActionExecute.cpp
// addresses it by its own symbol)
status::UseActionParam* status::messageParam_;

THUMB void status::BaseActionMessage::setResultMessage(int actionIndex, status::CharacterStatus* target, status::UseActionMessage* message, int success)
{
    message->resultMessage_[0] = getResultMessage(actionIndex, target->characterType_, success);
    if (message->resultMessage_[0] == 0xC41ED) {
        message->execMessage_[0] = 0xC41ED;
        message->resultMessage_[0] = 0;
        return;
    }
    if (target->characterType_ == MONSTER && target->haveStatusInfo_.isDeath() && g_GlobalDQ4.isPartId(5)) {
        int count = g_monster.getCount();
        int index = 0;
        for (int i = 0; i < count; i++) {
            if (g_monster.getMonsterStatus(i) == target) {
                index = i;
            }
        }
        if (g_Global.fightStadiumFlag_) {
            if (index == g_Global.betOnIndex_) {
                g_Global.unk_08 = 1;
            }
        } else {
            g_monster.unkfunc_dqv_0212a5c8(index);
        }
    }
    if (data_020de710.unk_04) {
        int result = 0;
        if (target->haveStatusInfo_.isDeath()) {
            if (target->characterType_ == PLAYER) {
                result = 0xC3926;
                if (data_020d4718.unk_04 == 1) {
                    result -= 2;
                }
            }
            if (target->characterType_ == MONSTER) {
                result = 0xC391F;
                if (target->isDeathDisable()) {
                    result = 0;
                }
            }
        }
        if (result) {
            message->resultMessage_[0] = result;
        }
    }
}

THUMB int status::BaseActionMessage::getExecMessage(int actionIndex, int index)
{
    loadActionMessageData(actionIndex);
    if (index == 0) {
        return data_020de710.action_->actionMes;
    } else if (index == 1) {
        return 0;
    } else if (index == 2) {
        return 0;
    } else if (index == 2) {
        return 0;
    }
    return 0;
}

THUMB int status::BaseActionMessage::getResultMessage(int actionIndex, int type, int success)
{
    if (success) {
        return getResultSuccessMessage(actionIndex, type);
    }
    return getResultFailedMessage(actionIndex, type);
}

THUMB int status::BaseActionMessage::getResultSuccessMessage(int actionIndex, int type)
{
    loadActionMessageData(actionIndex);
    if (type == PLAYER) {
        return data_020de710.action_->playerSuccessMes;
    }
    return data_020de710.action_->monsterSuccessMes;
}

THUMB int status::BaseActionMessage::getResultFailedMessage(int actionIndex, int type)
{
    loadActionMessageData(actionIndex);
    if (type == PLAYER) {
        return data_020de710.action_->playerFailedMes;
    }
    return data_020de710.action_->monsterFailedMes;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203b9ec(int actionIndex)
{
    loadActionMessageData(actionIndex);
    return data_020de710.action_->unk_14;
}

THUMB void status::BaseActionMessage::setExecMessage(UseActionMessage* useActionMessage, int mes0, int mes1, int mes2, int mes3)
{
    if (mes0 != 0) {
        useActionMessage->execMessage_[0] = mes0;
    }
    if (mes1 != 0) {
        useActionMessage->execMessage_[1] = mes1;
    }
    if (mes2 != 0) {
        useActionMessage->execMessage_[2] = mes2;
    }
    if (mes3 != 0) {
        useActionMessage->execMessage_[3] = mes3;
    }
}

THUMB void status::BaseActionMessage::setResultMessage(status::UseActionMessage* message, int result0, int result1)
{
    message->resultMessage_[0] = result0;
    message->resultMessage_[1] = result1;
}

THUMB void status::BaseActionMessage::setAddMessage(status::UseActionMessage* message, int msg0, int msg1)
{
    message->addMessage_[0] = msg0;
    if (msg1 != 0) {
        message->addMessage_[1] = msg1;
    }
}

THUMB void status::BaseActionMessage::setMessageNotEnoughMp(int actionIndex, status::UseActionMessage* message)
{
    message->execMessage_[0] = getExecMessage(actionIndex, 0);
    message->execMessage_[1] = getExecMessage(actionIndex, 1);
    message->execMessage_[2] = getExecMessage(actionIndex, 2);
    message->execMessage_[3] = getExecMessage(actionIndex, 3);
    message->resultMessage_[0] = 0xC393E;
    message->resultMessage_[1] = 0;
}

THUMB void status::BaseActionMessage::setExecMessageAdd(int actionIndex, status::UseActionMessage* message)
{
    if (actionIndex == 0x229) {
        message->execMessage_[1] = 0xC3AC4;
    }
}

THUMB void status::BaseActionMessage::unkfunc_dqv_0203ba80(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (data_020d43ac.check(0x190) && actor->haveStatusInfo_.haveStatus_.playerIndex_ != 1
        && actor->haveBattleStatus_.getSelectCommand() == 3 && actor->haveBattleStatus_.selectItem_ == 0x9A) {
        param->message_[0].execMessage_[0] = 0x20DF;
    }
}

THUMB void status::BaseActionMessage::unkfunc_dqv_0203bacc(int splitIndex)
{
    messageData_.split_ = SplitMessageData::get(splitIndex);
}

THUMB int status::BaseActionMessage::setSplitMessage(status::CharacterStatus* actor, status::CharacterStatus* target, status::UseActionMessage* message, int actionIndex)
{
    int execMes = message->execMessage_[0];
    messageData_.actionIndex_ = actionIndex;
    if (execMes == 0xAAE62) {
        message->execMessage_[0] = 0xC39C0;
        return 1;
    }
    messageData_.splitFlag_ = 0;
    message->execMessage_[0] = setSplitMessage(actor, target, message->execMessage_[0]);
    message->execMessage_[1] = setSplitMessage(actor, target, message->execMessage_[1]);
    message->resultMessage_[0] = setSplitMessage(actor, target, message->resultMessage_[0]);
    message->addMessage_[0] = setSplitMessage(actor, target, message->addMessage_[0]);
    return messageData_.splitFlag_;
}

THUMB int status::BaseActionMessage::setSplitMessage(status::CharacterStatus* actor, status::CharacterStatus* target, int message)
{
    int index = -1;
    if (message == 0) {
        return 0;
    }
    if (message == 0xAAE62) {
        return 0xC39C0;
    }
    if (message == 0xAAE6C) {
        return 0xC392A;
    }
    if (message > 0xC3500) {
        return message;
    }
    unsigned int count = SplitMessageData::s_table.count_;
    for (unsigned int i = 0; i < count; i++) {
        unkfunc_dqv_0203bacc(i);
        if (message == messageData_.split_->branch) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return message;
    }
    int result = getMessagePlayerOne(target, index);
    if (result == 0) result = getMessagePlayerMany(target, index);
    if (result == 0) result = unkfunc_dqv_0203bec4(index);
    if (result == 0) result = unkfunc_dqv_0203bf04(index);
    if (result == 0) result = unkfunc_dqv_0203bf40(messageParam_, index);
    if (result == 0) result = unkfunc_dqv_0203bf70(messageParam_, index);
    if (result == 0) result = getMessageMonster1G(target, index);
    if (result == 0) result = getMessageMonster2G(target, index);
    if (result == 0) result = getMessageMonsterD(target, index);
    if (result == 0) result = unkfunc_dqv_0203c048(target, index);
    if (result == 0) result = unkfunc_dqv_0203c090(target, index);
    if (result == 0) result = unkfunc_dqv_0203c0d4(target, index);
    if (result == 0) result = unkfunc_dqv_0203c114(target, index);
    if (result == 0) result = unkfunc_dqv_0203c158(target, index);
    if (result == 0) result = unkfunc_dqv_0203c188(target, index);
    if (result == 0) result = getMessageTargetAlive(target, index);
    if (result == 0) result = getMessageTargetDead(target, index);
    if (result == 0) result = getMessageTargetAstoron(target, index);
    if (result == 0) result = getMessageTargetNoMosyasu(target, index);
    if (result == 0) result = getMessageTargetNoSplitNoJouk(target, index);
    if (result == 0) result = getMessageTargetSplit(target, index);
    if (result == 0) result = getMessageTargetJouk(target, index);
    if (result == 0) result = getMessageWeaponEquipment(actor, index);
    if (result == 0) result = getMessageNoWeaponEquipment(actor, index);
    if (result == 0) result = getMessageActorMale(actor, index);
    if (result == 0) result = getMessageActorFemale(actor, index);
    if (result == 0) result = unkfunc_dqv_0203c44c(actor, index);
    if (result == 0) result = unkfunc_dqv_0203c490(actor, index);
    if (result == 0) result = unkfunc_dqv_0203c4e4(target, index);
    if (result == 0) result = unkfunc_dqv_0203c51c(target, index);
    if (result == 0) result = unkfunc_dqv_0203c554(target, index);
    if (result == 0) result = unkfunc_dqv_0203c598(target, index);
    if (result == 0) result = unkfunc_dqv_0203c64c(index);
    if (result == 0) result = getMessageRulaOff(index);
    if (result == 0) result = getMessageRiremitoOff(index);
    if (result == 0) result = getMessageNoUse(actor, index);
    if (result == 0) result = unkfunc_dqv_0203c8c0(index);
    if (result == 0) result = unkfunc_dqv_0203c5ec(index);
    if (result == 0) result = unkfunc_dqv_0203c8f4(index);
    if (result == 0) result = unkfunc_dqv_0203c960(index);
    if (result == 0) result = unkfunc_dqv_0203c9cc(index);
    if (result == 0) result = unkfunc_dqv_0203ca38(index);
    if (result == 0) result = unkfunc_dqv_0203cab0(index);
    if (result == 0) result = unkfunc_dqv_0203cb1c(index);
    if (result == 0) result = unkfunc_dqv_0203cb88(index);
    if (result == 0) result = unkfunc_dqv_0203cbf4(index);
    if (result == 0) result = unkfunc_dqv_0203cc6c(index);
    if (result == 0) result = unkfunc_dqv_0203cc9c(index);
    if (result == 0) result = getMessageZero(index);
    if (result == 0) result = unkfunc_dqv_0203cdd4(index);
    return result;
}

THUMB int status::BaseActionMessage::getMessagePlayerOne(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->aliveOne == 0) {
        return result;
    }
    if (target == 0) {
        return result;
    }
    if (target->characterType_ == PLAYER) {
        g_Party.setBattleMode();
        if (g_Party.getCarriageOutAliveCount() == 1) {
            result = messageData_.split_->aliveOne;
            messageData_.splitFlag_ = 1;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessagePlayerMany(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->aliveTwo == 0) {
        return result;
    }
    if (target == 0) {
        return result;
    }
    if (target->characterType_ == PLAYER) {
        g_Party.setBattleMode();
        if (g_Party.getCarriageOutAliveCount() >= 2) {
            result = messageData_.split_->aliveTwo;
            messageData_.splitFlag_ = 1;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203bec4(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_e0 == 0) {
        return result;
    }
    g_Party.setBattleMode();
    if (g_Party.unkfunc_dqv_0200c984() == 1) {
        result = messageData_.split_->unk_e0;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203bf04(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_04 == 0) {
        return result;
    }
    g_Party.setBattleMode();
    if (g_Party.unkfunc_dqv_0200c984() >= 2) {
        result = messageData_.split_->unk_04;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203bf40(status::UseActionParam* param, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_0c == 0) {
        return result;
    }
    if (param->targetCount_ == 1) {
        result = messageData_.split_->unk_0c;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203bf70(status::UseActionParam* param, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_10 == 0) {
        return result;
    }
    if (param->targetCount_ >= 2) {
        result = messageData_.split_->unk_10;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageMonster1G(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->monsterOne == 0) {
        return result;
    }
    if (g_monster.getMonsterCallType() == 0) {
        result = messageData_.split_->monsterOne;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageMonster2G(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->monsterTwo == 0) {
        return result;
    }
    if (g_monster.getMonsterCallType() == 1) {
        result = messageData_.split_->monsterTwo;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageMonsterD(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->monsterMore == 0) {
        return result;
    }
    if (g_monster.getMonsterCallType() == 2) {
        result = messageData_.split_->monsterMore;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c048(status::CharacterStatus* target, int splitIndex)
{
    if (target == 0) {
        return 0;
    }
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_e4 == 0) {
        return result;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2) == 0) {
        result = messageData_.split_->unk_e4;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c090(status::CharacterStatus* target, int splitIndex)
{
    if (target == 0) {
        return 0;
    }
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_24 == 0) {
        return result;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
        result = messageData_.split_->unk_24;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c0d4(status::CharacterStatus* target, int splitIndex)
{
    if (target == 0) {
        return 0;
    }
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_28 == 0) {
        return result;
    }
    if (target->haveStatusInfo_.unkfunc_dqv_0200ff48() == 0) {
        result = messageData_.split_->unk_28;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c114(status::CharacterStatus* target, int splitIndex)
{
    if (target == 0) {
        return 0;
    }
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_2c == 0) {
        return result;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
        result = messageData_.split_->unk_2c;
        messageData_.splitFlag_ = 1;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c158(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (status::BaseActionStatus::isMonsterChange()) {
        result = messageData_.split_->unk_34;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c188(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (status::BaseActionStatus::isMonsterChange() == 0) {
        result = messageData_.split_->unk_30;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetAlive(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (target->haveStatusInfo_.isDeath() == 0) {
        result = messageData_.split_->alive;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetDead(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (target->haveStatusInfo_.isDeath()) {
        result = messageData_.split_->dead;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetAstoron(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)) {
        result = messageData_.split_->astoron;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetNoMosyasu(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (target == 0) {
        return result;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu) == 0) {
        result = messageData_.split_->mosyasu;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetNoSplitNoJouk(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->splitAvoid != 0 && target->haveStatusInfo_.unkfunc_dqv_0200fd34() == 0
        && target->haveStatusInfo_.unkfunc_dqv_0200fd48() == 0) {
        result = messageData_.split_->splitAvoid;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetSplit(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->split != 0 && target->haveStatusInfo_.unkfunc_dqv_0200fd34()) {
        result = messageData_.split_->split;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageTargetJouk(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->avoid != 0 && target->haveStatusInfo_.unkfunc_dqv_0200fd48()) {
        result = messageData_.split_->avoid;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageWeaponEquipment(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->equip != 0 && actor->haveStatusInfo_.haveEquipment_.getEquipItem(result, result)) {
        result = messageData_.split_->equip;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageNoWeaponEquipment(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->notEquip != 0 && actor->haveStatusInfo_.haveEquipment_.getEquipItem(result, result) == 0) {
        result = messageData_.split_->notEquip;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageActorMale(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (actor->haveStatusInfo_.haveStatus_.unkfunc_dqv_0200d5f8() == 0) {
        result = messageData_.split_->male;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageActorFemale(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (actor->haveStatusInfo_.haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
        result = messageData_.split_->female;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

// DQV: a player whose type is not 5 or 6 (unk_64), a player of type 5 or 6 or a monster (unk_68)
THUMB int status::BaseActionMessage::unkfunc_dqv_0203c44c(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (actor->characterType_ == PLAYER) {
        int type = actor->haveStatusInfo_.haveStatus_.type_;
        int special = 1;
        if (type != 5 && type != 6) {
            special = result;
        }
        if (special == 0) {
            result = messageData_.split_->unk_64;
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c490(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    if (actor == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (actor->characterType_ == PLAYER) {
        int type = actor->haveStatusInfo_.haveStatus_.type_;
        int special = 1;
        if (type != 5 && type != 6) {
            special = result;
        }
        if (special) {
            result = messageData_.split_->unk_68;
            messageData_.splitFlag_ = 0;
        }
    }
    if (actor->characterType_ == MONSTER) {
        result = messageData_.split_->unk_68;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c4e4(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (target->haveStatusInfo_.haveStatus_.unkfunc_dqv_0200d5f8() == 0) {
        result = messageData_.split_->unk_e8;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c51c(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (target->haveStatusInfo_.haveStatus_.unkfunc_dqv_0200d5f8() == 1) {
        result = messageData_.split_->unk_ec;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c554(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (target->characterType_ == PLAYER) {
        int type = target->haveStatusInfo_.haveStatus_.type_;
        int special = 1;
        if (type != 5 && type != 6) {
            special = result;
        }
        if (special == 0) {
            result = messageData_.split_->unk_f0;
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c598(status::CharacterStatus* target, int splitIndex)
{
    int result = 0;
    if (target == 0) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (target->characterType_ == PLAYER) {
        int type = target->haveStatusInfo_.haveStatus_.type_;
        int special = 1;
        if (type != 5 && type != 6) {
            special = result;
        }
        if (special) {
            result = messageData_.split_->unk_20;
            messageData_.splitFlag_ = 0;
        }
    }
    if (target->characterType_ == MONSTER) {
        result = messageData_.split_->unk_20;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c5ec(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_6c != 0) {
        if (messageData_.actionIndex_ == 0x81 && DqvUnk020a1618::getSingleton()->unkfunc_dqv_02015bb0() == 0) {
            result = messageData_.split_->unk_6c;
            messageData_.splitFlag_ = 0;
        }
        if ((messageData_.actionIndex_ == 0x137 || messageData_.actionIndex_ == 0x13B) && data_020d45f8.unk_7c == 0) {
            result = messageData_.split_->unk_6c;
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c64c(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_70 != 0) {
        if ((messageData_.actionIndex_ == 0x120 || messageData_.actionIndex_ == 0x126)
            && g_GlobalDQ4.isPartId(6) == 1 && data_0209d6cc.getFieldType() == 0
            && unkfunc_dqv_ov005_02130e54()->player_.carrier2_.canGetOff() == 0) {
            result = messageData_.split_->unk_70;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageNoUse(status::CharacterStatus* actor, int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->wastePlace != 0) {
        int action = messageData_.actionIndex_;
        if (action == 0x137 || action == 0x13B || action == 0x81 || action == 0x11E) {
            if (g_Stage.isRula() == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
        }
        if (messageData_.actionIndex_ == 0x82) {
            if (g_GlobalDQ4.isPartId(4) == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
            if (g_Stage.isRiremito() == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
            if (data_020d45f8.unk_70 == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
        }
        if (messageData_.actionIndex_ == 0x86) {
            if (g_Stage.isLanaruta() == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
            if (g_GlobalDQ4.isPartId(4) == 1) {
                if (data_020d45f8.unk_74 == -1) {
                    result = messageData_.split_->wastePlace;
                    messageData_.splitFlag_ = 0;
                }
                if (data_020d45f8.unk_78 == 0) {
                    result = messageData_.split_->wastePlace;
                    messageData_.splitFlag_ = 0;
                }
            }
        }
        if (messageData_.actionIndex_ == 0x120 || messageData_.actionIndex_ == 0x126) {
            if (g_GlobalDQ4.isPartId(6) == 1) {
                if (data_0209d6cc.getFieldType()) {
                    result = messageData_.split_->wastePlace;
                    messageData_.splitFlag_ = 0;
                }
            } else {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
        }
        if (messageData_.actionIndex_ == 0x14B) {
            if (g_Stage.unkfunc_dqv_02039440() == 0) {
                result = messageData_.split_->wastePlace;
                messageData_.splitFlag_ = 0;
            }
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageRulaOff(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->rura != 0) {
        int action = messageData_.actionIndex_;
        if (action == 0x81 || action == 0x13B || action == 0x137 || action == 0x11E) {
            if (g_Stage.isRulaDisable() == 1) {
                result = messageData_.split_->rura;
                messageData_.splitFlag_ = 0;
            }
        }
        if (messageData_.actionIndex_ == 0x86) {
            if (g_Stage.isLanarutaDisable()) {
                result = messageData_.split_->rura;
                messageData_.splitFlag_ = 0;
            }
            if (g_Stage.unk_dqv_ac) {
                result = messageData_.split_->rura;
                messageData_.splitFlag_ = 0;
            }
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageRiremitoOff(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x82) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->riremito != 0 && g_Stage.isRiremitoDisable()) {
        result = messageData_.split_->riremito;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c8c0(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x14B) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_80 != 0) {
        result = messageData_.split_->unk_80;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

// DQV: the Inpas (action 0x84) on a coffer (0x44) or a pot (0x33), by what it holds
THUMB int status::BaseActionMessage::unkfunc_dqv_0203c8f4(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[0] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x44
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 3) {
            result = messageData_.split_->coffer_[0];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c960(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[1] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x44
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 5) {
            result = messageData_.split_->coffer_[1];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203c9cc(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[2] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x44
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 4) {
            result = messageData_.split_->coffer_[2];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203ca38(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[3] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x44
            && (TownFurnitureManager::getSingleton()->checkCoffer(uid) == 1
                || TownFurnitureManager::getSingleton()->checkCoffer(uid) == 2)) {
            result = messageData_.split_->coffer_[3];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cab0(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[4] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x33
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 3) {
            result = messageData_.split_->coffer_[4];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cb1c(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[5] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x33
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 5) {
            result = messageData_.split_->coffer_[5];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cb88(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[6] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x33
            && TownFurnitureManager::getSingleton()->checkCoffer(uid) == 4) {
            result = messageData_.split_->coffer_[6];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cbf4(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->coffer_[7] != 0 && g_GlobalDQ4.isPartId(4) == 1) {
        int uid = TownPlayerManager::getSingleton()->getInpasMapObj();
        if (TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x33
            && (TownFurnitureManager::getSingleton()->checkCoffer(uid) == 1
                || TownFurnitureManager::getSingleton()->checkCoffer(uid) == 2)) {
            result = messageData_.split_->coffer_[7];
            messageData_.splitFlag_ = 0;
        }
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cc6c(int splitIndex)
{
    int result = 0;
    if (messageData_.actionIndex_ != 0x84) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_a4 != 0) {
        result = messageData_.split_->unk_a4;
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cc9c(int splitIndex)
{
    int result = 0;
    int count = 0;
    int action = messageData_.actionIndex_;
    if (action != 0x154 && action != 0x15D && action != 0x17D) {
        return result;
    }
    unkfunc_dqv_0203bacc(splitIndex);
    int list[11] = {0};
    for (int k = 0; k < 11; k++) {
        list[k] = 0;
    }
    SplitMessageRecord* split = messageData_.split_;
    if (split->random_[0] != 0) {
        list[count] = split->random_[0];
        count++;
    }
    if (split->random_[1] != 0) {
        list[count] = split->random_[1];
        count++;
    }
    if (split->random_[2] != 0) {
        list[count] = split->random_[2];
        count++;
    }
    if (split->random_[3] != 0) {
        list[count] = split->random_[3];
        count++;
    }
    if (split->random_[4] != 0) {
        list[count] = split->random_[4];
        count++;
    }
    if (split->random_[5] != 0) {
        list[count] = split->random_[5];
        count++;
    }
    if (split->random_[6] != 0) {
        list[count] = split->random_[6];
        count++;
    }
    if (split->random_[7] != 0) {
        list[count] = split->random_[7];
        count++;
    }
    if (split->random_[8] != 0) {
        list[count] = split->random_[8];
        count++;
    }
    if (split->random_[9] != 0) {
        list[count] = split->random_[9];
        count++;
    }
    if (split->random_[10] != 0) {
        list[count] = split->random_[10];
        count++;
    }
    if (count != 0) {
        result = list[dssrand::rand(count)];
        messageData_.splitFlag_ = 0;
    }
    return result;
}

THUMB int status::BaseActionMessage::getMessageZero(int splitIndex)
{
    unkfunc_dqv_0203bacc(splitIndex);
    return 0;
}

THUMB int status::BaseActionMessage::unkfunc_dqv_0203cdd4(int splitIndex)
{
    int result = 0;
    unkfunc_dqv_0203bacc(splitIndex);
    if (messageData_.split_->unk_d8 != 0) {
        result = messageData_.split_->unk_d8;
        messageData_.splitFlag_ = 1;
    }
    return result;
}
