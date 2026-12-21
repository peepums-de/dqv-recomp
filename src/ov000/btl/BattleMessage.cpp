// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleMessage.cpp, changed to DQV's
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleExecVictory.hpp"



THUMB void btl::BattleMessage::setMessage(int message1, int message2, int message3, int message4)
{
    if ((message1 | message2 | message3 | message4) == 0) {
        return;
    }

    MenuAPI::openBattleMessage();

    if (message1 != 0) {
        MenuAPI::addMessageSerial(message1);
    }
    if (message2 != 0) {
        MenuAPI::addMessageSerial(message2);
    }
    if (message3 != 0) {
        MenuAPI::addMessageSerial(message3);
    }
    if (message4 != 0) {
        MenuAPI::addMessageSerial(message4);
    }

    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

// DQV
THUMB void btl::BattleMessage::setMessage8(int message1, int message2, int message3, int message4,
                                           int message5, int message6, int message7, int message8)
{
    if ((message1 | message2 | message3 | message4 | message5 | message6 | message7 | message8) == 0) {
        return;
    }

    MenuAPI::openBattleMessage();

    if (message1 != 0) {
        MenuAPI::addMessage(message1);
    }
    if (message2 != 0) {
        MenuAPI::addMessage(message2);
    }
    if (message3 != 0) {
        MenuAPI::addMessage(message3);
    }
    if (message4 != 0) {
        MenuAPI::addMessage(message4);
    }
    if (message5 != 0) {
        MenuAPI::addMessage(message5);
    }
    if (message6 != 0) {
        MenuAPI::addMessage(message6);
    }
    if (message7 != 0) {
        MenuAPI::addMessage(message7);
    }
    if (message8 != 0) {
        MenuAPI::addMessage(message8);
    }

    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

THUMB void btl::BattleMessage::setMessageInTown(int message1, int message2, int message3, int message4)
{
    MenuAPI::openCommonMessage();

    if (message1 != 0) {
        MenuAPI::addMessageSerial(message1);
    }
    if (message2 != 0) {
        MenuAPI::addMessageSerial(message2);
    }
    if (message3 != 0) {
        MenuAPI::addMessageSerial(message3);
    }
    if (message4 != 0) {
        MenuAPI::addMessageSerial(message4);
    }

    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

THUMB int btl::BattleMessage::setBeforeMessage(status::UseActionParam* useActionParam)
{
    int message[4] = {0, 0, 0, 0};
    status::UseActionMessage* msg = &useActionParam->message_[0];

    message[0] = msg->beforeMessage_[0];
    message[1] = msg->beforeMessage_[1];

    if (message[0] + message[1] == 0) {
        return 0;
    }

    setMessage(message[0], message[1], 0, 0);
    return 1;
}

THUMB int btl::BattleMessage::setExecMessage(status::UseActionParam* useActionParam)
{
    int message[4] = {0, 0, 0, 0};
    status::UseActionMessage* msg = &useActionParam->message_[0];

    message[0] = msg->execMessage_[0];
    message[1] = msg->execMessage_[1];
    message[2] = msg->execMessage_[2];
    message[3] = msg->execMessage_[3];

    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return 0;
    }

    setMessage(message[0], message[1], message[2], message[3]);
    return 1;
}

THUMB int btl::BattleMessage::setSpecialMessage(status::UseActionParam* useActionParam, int currentTarget)
{
    int message[4] = {0, 0, 0, 0};
    status::UseActionMessage* msg = &useActionParam->message_[currentTarget];

    message[0] = msg->spclMessage_[0];
    message[1] = msg->spclMessage_[1];

    if (message[0] + message[1] + message[2] + message[3] == 0) {
        return 0;
    }

    setMessage(message[0], message[1], message[2], message[3]);
    return 1;
}

THUMB int btl::BattleMessage::setResultMessage(status::UseActionParam* useActionParam, int index)
{
    int message[3] = {0, 0, 0};
    status::UseActionMessage* msg = &useActionParam->message_[index];

    message[0] = msg->resultMessage_[0];
    message[1] = msg->resultMessage_[1];

    if (message[0] + message[1] == 0) {
        return 0;
    }

    setMessage(message[0], message[1], 0, 0);
    return 1;
}

THUMB int btl::BattleMessage::setAfterMessage(status::UseActionParam* useActionParam, int index)
{
    int message[4] = {0, 0, 0, 0};

    status::UseActionMessage* msg = &useActionParam->message_[index];

    message[0] = msg->addMessage_[0];
    message[1] = msg->addMessage_[1];

    if (message[0] + message[1] == 0) {
        return 0;
    }

    setMessage(message[0], message[1], 0, 0);
    return 1;
}

THUMB void btl::BattleMessage::setShakeMessage(status::UseActionParam* useActionParam, int currentTarget)
{
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[currentTarget];

    if (target == 0) {
        return;
    }
    if (useActionParam->targetResult_[currentTarget] == 0) {  // DQIV: result_
        return;
    }
    if (status::UseAction::getDamageType(useActionParam->actionIndex_) != status::UseAction::DamageTypeDamage) {
        return;
    }
    if (target->characterType_ != PLAYER) {
        return;
    }
    if (target->haveStatusInfo_.effectValue_ != 0) {
        MenuAPI::shakeMessage();
    }
}

// DQV
THUMB void btl::BattleMessage::openBattleMessage()
{
    MenuAPI::openBattleMessage();
}

THUMB void btl::BattleMessage::openEncountMessage()
{
    MenuAPI::openEncountMessage();
}

THUMB void btl::BattleMessage::addEncountMessage(int message)
{
    MenuAPI::catMessage(message);
    BattleAutoFeed::setMessage();
}