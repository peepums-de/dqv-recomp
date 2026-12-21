// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleSelectTarget.cpp, changed to DQV's
// DQV: in the battle overlay. The per-brain switches on the action's check
// (DQIV's excelParam fool, human, god) are BattleSecondCheck's dispatch; the
// targets keep last turn's choice when it is still valid; monsters that are
// gone or hidden (unkfunc_dqv_020102d8, the disappear flag) are never targets;
// arena battles pick among the monsters; a normal attack hits a group or all
// with some weapons (whips, boomerangs); the special target picks by status
// first and asks for the action's damage (unkfunc_dqv_0203d0a0, base_action.cpp).
#pragma ipa file
#include "ov015/btl/BattleSelectTarget.hpp"
#include "ov015/btl/BattleSecondCheck.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/dss/Random.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/global/Global.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/DqvActionCheck.hpp"
#include "main/status/BaseAction.hpp"

status::CharacterStatus * btl::BattleSelectTarget::specialTarget_[8];
struct SpecialPlayerRate2 { int rate_[2]; };
struct SpecialPlayerRate3 { int rate_[3]; };
struct SpecialPlayerRate4 { int rate_[4]; };

const SpecialPlayerRate2 specialPlayerRate2 = { { 0x92, 0x6E } };
const SpecialPlayerRate3 specialPlayerRate3 = { { 0x72, 0x55, 0x39 } };
const SpecialPlayerRate4 specialPlayerRate4 = { { 0x71, 0x4D, 0x2D, 0x15 } };


THUMB void btl::BattleSelectTarget::setTarget(status::UseActionParam* param, BattleSelectTargetParam::CallTargetSelect select)
{
    if (param->actionIndex_ == 0) {
        return;
    }

    int i;
    int count;
    unsigned char brain;
    status::CharacterStatus* actor;

    actor = param->actorCharacterStatus_;
    brain = actor->haveBattleStatus_.brains_;

    if (select == BattleSelectTargetParam::StartRound && brain == 2) {
        return;
    }
    if (select == BattleSelectTargetParam::StartTurn && brain == 2) {
        actor->haveBattleStatus_.selectedGroup_ = 0;
        actor->haveBattleStatus_.selectedTarget_ = 0;
        count = param->targetCount_;
        param->targetCount_ = 0;
        for (i = 0; i < count; i++) {
            param->targetCharacterStatus_[i] = 0;
        }
    }

    while (setTargetSet(param, select) == 0) {
    }
}

THUMB int btl::BattleSelectTarget::setTargetSet(
    status::UseActionParam* actionParam,
    btl::BattleSelectTargetParam::CallTargetSelect callTarget)
{
    int result;
    int action;
    status::CharacterStatus* actor;
    int count;

    action = actionParam->actionIndex_;

    if (action == 0) {
        return 1;
    }

    actor = actionParam->actorCharacterStatus_;

    {
        btl::BattleSelectTargetParam selectParam;

        selectParam.clear();

        selectParam.actionIndex_ = actionParam->actionIndex_;
        selectParam.actorCharacterStatus_ = actor;
        selectParam.callTarget_ = callTarget;

        if (actionParam->actorCharacterStatus_->haveBattleStatus_.selectCommand_ == status::HaveBattleStatus::AISelect) {
            if (callTarget == BattleSelectTargetParam::StartTurn) {
                selectParam.targetGroup_ = unkfunc_dqv_02130544(actor, action);
                selectParam.targetIndex_ = actor->haveBattleStatus_.selectedTarget_;

                count = actionParam->targetCount_;
                selectParam.targetCount_ = count;

                for (int i = 0; i < count; i++) {
                    selectParam.setTargetCharacterStatus(i, actionParam->targetCharacterStatus_[i]);
                }
            }
        }
        else {
            selectParam.targetGroup_ = unkfunc_dqv_02130544(actor, action);
            selectParam.targetIndex_ = actor->haveBattleStatus_.selectedTarget_;

            count = actionParam->targetCount_;

            if (callTarget == BattleSelectTargetParam::StartTurn) {
                selectParam.targetCount_ = count;

                for (int i = 0; i < count; i++) {
                    selectParam.setTargetCharacterStatus(i, actionParam->targetCharacterStatus_[i]);
                }
            }
        }

        result = 1;

        switch (status::UseAction::getUseType(action)) {
        case status::UseItem::Myself:
            result = setTargetMyself(actor, &selectParam);
            break;

        case status::UseItem::Friend:
            result = setTargetFriend(actor, action, &selectParam);
            break;

        case status::UseItem::Enemy:
            result = setTargetEnemy(actor, action, &selectParam);
            break;

        case status::UseItem::Both:
            result = setTargetBoth(action, &selectParam);
            break;

        case status::UseItem::None:
            result = setTargetNone(actor, &selectParam);
            break;
        }

        if (g_Global.fightStadiumFlag_ && !unkfunc_dqv_02130868(selectParam.actionIndex_)) {
            unkfunc_dqv_02130e24(&selectParam);
            result = 0;
        }

        if (result != 0) {
            count = selectParam.targetCount_;

            for (int i = 0; i < count; i++) {
                actionParam->targetCharacterStatus_[i] = selectParam.getTargetCharacterStatus(i);
            }

            actionParam->targetCount_ = count;

            if (selectParam.actionIndex_ == 0x1e2) {
                actionParam->setActionIndex(0x1e2);
            }

            if (count != 0) {
                actor->haveBattleStatus_.selectedGroup_ = selectParam.getTargetCharacterStatus(0)->characterGroup_;
            }
            else {
                actor->haveBattleStatus_.selectedGroup_ = selectParam.actorCharacterStatus_->characterGroup_;
            }

            actor->haveBattleStatus_.selectedTarget_ = selectParam.targetIndex_;

            actor->haveBattleStatus_.setActionIndex(selectParam.actionIndex_);
        }
        else {
            actionParam->setActionIndex(selectParam.actorCharacterStatus_->haveBattleStatus_.actionIndex_);
        }
    }

    return result;
}

THUMB void btl::BattleSelectTarget::setTargetPlayer(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    if (g_Global.fightStadiumFlag_) {
        setTargetStadiumEnemy(param);
        return;
    }

    status::g_Party.setBattleMode();
    count = status::g_Party.getCarriageOutCount();
    index = 0;

    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
            index++;
        }
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetPlayerWithDeath(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    status::g_Party.setBattleMode();
    count = status::g_Party.getCarriageOutCount();
    index = 0;

    for (int i = 0; i < count; i++) {
        param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
        index++;
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetPlayerAll(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    status::g_Party.setBattleMode();
    count = status::g_Party.getCount();
    index = 0;
    if (!status::g_Party.unkfunc_dqv_02033030()) {
        count = status::g_Party.getCarriageOutCount();
    }

    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
            index++;
        }
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetPlayerAllWithDeath(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    status::g_Party.setBattleMode();
    count = status::g_Party.getCount();
    index = 0;
    if (!status::g_Party.unkfunc_dqv_02033030()) {
        count = status::g_Party.getCarriageOutCount();
    }

    for (int i = 0; i < count; i++) {
        param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
        index++;
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetMonster(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    if (g_Global.fightStadiumFlag_) {
        param->setSourceCharacterStatus(0, param->actorCharacterStatus_);
        param->sourceCount_ = 1;
        return;
    }

    status::g_Party.setBattleMode();
    count = g_monster.getCount();
    index = 0;

    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath() == 0
            && !g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()
            && !g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
            param->setSourceCharacterStatus(index, g_monster.getMonsterStatus(i));
            index++;
        }
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetMonsterWithDeath(btl::BattleSelectTargetParam* param)
{
    int index;
    int count;

    status::g_Party.setBattleMode();
    count = g_monster.getCount();
    index = 0;

    for (int i = 0; i < count; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()
            && !g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
            param->setSourceCharacterStatus(index, g_monster.getMonsterStatus(i));
            index++;
        }
    }
    param->sourceCount_ = index;
}

THUMB void btl::BattleSelectTarget::setTargetStadiumEnemy(BattleSelectTargetParam* param)
{
    int outCount;
    int i;
    int count;

    status::g_Party.setBattleMode();
    count = g_monster.getCount();
    outCount = 0;
    for (i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath() == 0) {
            status::CharacterStatus* actor = param->actorCharacterStatus_;
            if (g_monster.getMonsterStatus(i) != actor
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
                param->setSourceCharacterStatus(outCount, g_monster.getMonsterStatus(i));
                outCount++;
            }
        }
    }
    param->sourceCount_ = outCount;
}

THUMB void btl::BattleSelectTarget::unkfunc_dqv_0212fff8(BattleSelectTargetParam* param, int playerCount, int monsterCount)
{
    int action;
    int index;
    int i;
    bool alive;
    int playerFirst;

    status::g_Party.setBattleMode();
    action = param->actionIndex_;
    index = 0;
    alive = status::UseAction::func_02022120(action);

    playerFirst = param->actorCharacterStatus_->characterType_ == PLAYER ? 1 : 0;
    if (action == 0x1b9) {
        playerFirst = playerFirst == 0 ? 1 : 0;
    }

    if (playerFirst) {
        for (i = 0; i < playerCount; i++) {
            if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() || !alive) {
                param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
                index++;
            }
        }
        for (i = 0; i < monsterCount; i++) {
            if ((!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath() || !alive)
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
                param->setSourceCharacterStatus(index, g_monster.getMonsterStatus(i));
                index++;
            }
        }
    }
    else {
        for (i = 0; i < monsterCount; i++) {
            if ((!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath() || !alive)
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.unkfunc_dqv_020102d8()
                && !g_monster.getMonsterStatus(i)->haveStatusInfo_.isDisappearFlag()) {
                param->setSourceCharacterStatus(index, g_monster.getMonsterStatus(i));
                index++;
            }
        }
        if (!g_Global.fightStadiumFlag_) {
            for (i = 0; i < playerCount; i++) {
                if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() || !alive) {
                    param->setSourceCharacterStatus(index, status::g_Party.getPlayerStatus(i));
                    index++;
                }
            }
        }
    }
    param->sourceCount_ = index;
}

THUMB int btl::BattleSelectTarget::setTargetBoth(int actionIndex, btl::BattleSelectTargetParam* param)
{
    int count;
    int monsterCount;
    int playerCount;
    int result;

    param->actionIndex_ = actionIndex;
    playerCount = status::g_Party.getCarriageOutCount();
    monsterCount = g_monster.getCount();
    unkfunc_dqv_0212fff8(param, playerCount, monsterCount);

    result = 1;
    switch (status::UseAction::getUseArea(actionIndex)) {
    case 0:
        result = setTargetOne(param);
        break;
    case 1:
        param->targetGroup_ = -1;
        result = setTargetOne(param);
        break;
    case 2:
        result = setTargetGroup(param);
        break;
    case 3:
        result = setTargetAll(param);
        break;
    case 4:
    case 5:
    case 6:
        count = status::g_Party.getCount();
        if (!status::g_Party.unkfunc_dqv_02033030()) {
            count = status::g_Party.getCarriageOutCount();
        }
        unkfunc_dqv_0212fff8(param, count, monsterCount);
        result = setTargetAllWithCarriage(param);
        break;
    }
    return result;
}

THUMB int btl::BattleSelectTarget::setTargetNone(status::CharacterStatus* chara, BattleSelectTargetParam* param)
{
    if (param->actionIndex_ == 0x1D4) {
        if (dssrand::rand(300) > 99) {
            setTargetPlayer(param);
        }
        else {
            setTargetMonster(param);
        }
        return setTargetAll(param);
    }
    param->setSourceCharacterStatus(0, chara);
    param->sourceCount_ = 1;
    return setTargetOne(param);
}

THUMB int btl::BattleSelectTarget::setTargetMyself(status::CharacterStatus* chara, BattleSelectTargetParam* param)
{
    int result;

    if (chara->characterType_ == PLAYER) {
        setTargetPlayer(param);
    }
    if (chara->characterType_ == MONSTER) {
        setTargetMonster(param);
    }

    if (param->callTarget_ == BattleSelectTargetParam::StartTurn && param->targetCount_ > 0
        && !param->getTargetCharacterStatus(0)->haveStatusInfo_.isDeath()) {
        return 1;
    }

    result = BattleSecondCheck::unkfunc_dqv_0212efd4(param);
    if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        result = 1;
    }
    if (result == 0) {
        param->actorCharacterStatus_->haveBattleStatus_.setActionDisable2nd();
        param->actorCharacterStatus_->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 1);
        return 0;
    }

    param->setTargetCharacterStatus(0, param->actorCharacterStatus_);
    param->targetCount_ = 1;
    return 1;
}

THUMB int btl::BattleSelectTarget::setTargetFriend(status::CharacterStatus* chara, int action, BattleSelectTargetParam* param)
{
    int result;
    bool alive = status::UseAction::func_02022120(action);

    if (chara->characterType_ == PLAYER) {
        if (alive) {
            setTargetPlayer(param);
        }
        else {
            setTargetPlayerWithDeath(param);
        }
        if (action == 0x1f3) {
            param->targetIndex_ = -1;
        }
        if (unkfunc_dqv_0213042c(param)) {
            return 1;
        }
    }
    if (chara->characterType_ == MONSTER) {
        if (status::UseAction::func_02022120(action)) {
            if (param->actionIndex_ == 0x192) {
                setTargetStadiumEnemy(param);
            }
            else {
                setTargetMonster(param);
            }
        }
        else {
            setTargetMonsterWithDeath(param);
        }
    }

    result = 1;
    switch (status::UseAction::getUseArea(action)) {
    case 0:
        result = setTargetOne(param);
        break;
    case 1:
        result = setTargetOne(param);
        break;
    case 2:
        result = setTargetGroup(param);
        break;
    case 3:
        result = setTargetAll(param);
        break;
    case 4:
    case 5:
    case 6:
        if (chara->characterType_ == PLAYER) {
            if (status::UseAction::func_02022120(action)) {
                setTargetPlayerAll(param);
            }
            else {
                setTargetPlayerAllWithDeath(param);
            }
        }
        result = setTargetAllWithCarriage(param);
        break;
    }
    return result;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_0213042c(BattleSelectTargetParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getTargetCharacterStatus(0);
    int index = param->targetIndex_;
    bool alive = status::UseAction::func_02022120(param->actionIndex_);

    if (index != -1 && actor->haveBattleStatus_.brains_ == 0) {
        setTargetPlayerWithDeath(param);
        if (target == 0) {
            target = param->getSourceCharacterStatus(index);
        }
        if (alive && param->callTarget_ == BattleSelectTargetParam::StartTurn && target->haveStatusInfo_.isDeath()) {
            setTargetPlayer(param);
            return 0;
        }
        for (int i = 0; i < param->sourceCount_; i++) {
            if (target == param->getSourceCharacterStatus(i)) {
                param->setTargetCharacterStatus(0, param->getSourceCharacterStatus(i));
                param->targetCount_ = 1;
                param->targetIndex_ = i;
                return 1;
            }
        }
    }
    return 0;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_021304e8(status::CharacterStatus* chara, int action)
{
    if (action != 0x47) {
        return status::UseAction::getUseArea(action);
    }
    switch (chara->haveStatusInfo_.haveEquipment_.getEquipItem(0, 0)) {
    case 0x17:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x3d:
        return 3;
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3b:
    case 0x3c:
        return 2;
    }
    return status::UseAction::getUseArea(action);
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_02130544(status::CharacterStatus* chara, int action)
{
    if (action == 0x1f3) {
        return -1;
    }
    return chara->haveBattleStatus_.selectedGroup_;
}

THUMB int btl::BattleSelectTarget::setTargetEnemy(status::CharacterStatus* chara, int action, BattleSelectTargetParam* param)
{
    int area = 1;
    int result;

    if (chara->characterType_ == PLAYER) {
        setTargetMonster(param);
        area = unkfunc_dqv_021304e8(chara, action);
    }
    else if (chara->characterType_ == MONSTER) {
        setTargetPlayer(param);
        area = status::UseAction::getUseArea(action);
    }

    result = 1;
    switch (area) {
    case 0:
        result = setTargetOne(param);
        break;
    case 1:
        result = setTargetOne(param);
        break;
    case 2:
        result = setTargetGroup(param);
        break;
    case 3:
        result = setTargetAll(param);
        break;
    case 4:
    case 5:
    case 6:
        result = setTargetAllWithCarriage(param);
        break;
    }
    return result;
}

THUMB int btl::BattleSelectTarget::setTargetOne(btl::BattleSelectTargetParam* param)
{
    if (param->callTarget_ == BattleSelectTargetParam::StartTurn && unkfunc_dqv_02130604(param)) {
        return 1;
    }
    return unkfunc_dqv_021308a8(param);
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_02130604(BattleSelectTargetParam* param)
{
    int i;
    int count;
    status::CharacterStatus* target;

    if (param->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return 0;
    }
    if (param->actionIndex_ == 0) {
        return 0;
    }
    if (param->targetCount_ == 0) {
        return 0;
    }
    if (param->actionIndex_ == 0xca) {
        return 0;
    }
    count = param->sourceCount_;
    if (count == 0) {
        return 0;
    }

    target = param->getTargetCharacterStatus(0);
    for (i = 0; i < param->targetCount_; i++) {
        param->setTargetCharacterStatus(i, 0);
    }
    param->targetCount_ = 0;
    param->targetIndex_ = 0;

    for (i = 0; i < count; i++) {
        status::CharacterStatus* source = param->getSourceCharacterStatus(i);
        if (source == target) {
            param->setTargetCharacterStatus(0, source);
            param->targetCount_ = 1;
            param->targetIndex_ = i;
            return 1;
        }
    }
    return 0;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_021306bc(BattleSelectTargetParam* param)
{
    int i;
    int count;
    int group = param->targetGroup_;
    int alive = 1;

    if (param->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return 0;
    }
    if (param->actionIndex_ == 0) {
        return 0;
    }
    if (status::UseAction::func_02022120(param->actionIndex_)) {
        count = param->getSourceCountForGroup(group);
    }
    else {
        count = param->getSourceCountForGroupDead(group);
        alive = 0;
    }
    if (count == 0) {
        return 0;
    }

    for (i = 0; i < param->targetCount_; i++) {
        param->setTargetCharacterStatus(i, 0);
    }
    param->targetCount_ = 0;
    param->targetIndex_ = 0;

    for (i = 0; i < count; i++) {
        if (alive) {
            param->setTargetCharacterStatus(i, param->getSourceCharacterStatusForGroup(group, i));
        }
        else {
            param->setTargetCharacterStatus(i, param->getSourceCharacterStatusForGroupDead(group, i));
        }
    }
    param->targetCount_ = count;
    param->targetIndex_ = 0;
    return 1;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_02130790(BattleSelectTargetParam* param)
{
    int i;
    int outCount;
    int count = param->sourceCount_;

    if (param->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return 0;
    }
    if (param->actionIndex_ == 0) {
        return 0;
    }
    if (count == 0) {
        return 0;
    }

    for (i = 0; i < param->targetCount_; i++) {
        param->setTargetCharacterStatus(i, 0);
    }
    param->targetCount_ = 0;
    param->targetIndex_ = 0;

    outCount = 0;
    for (i = 0; i < count; i++) {
        status::CharacterStatus* target = param->getSourceCharacterStatus(i);
        status::HaveStatusInfo* info = &target->haveStatusInfo_;
        if (!info->unkfunc_dqv_020102d8() && !info->isDisappearFlag()) {
            if (param->actionIndex_ != 0x3f || target != param->actorCharacterStatus_) {
                param->setTargetCharacterStatus(outCount, target);
                outCount++;
            }
        }
    }
    param->targetCount_ = outCount;
    param->targetIndex_ = 0;
    return 1;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_02130868(int action)
{
    if ((signed char)((ActionData::get(action)->unk_3b & 8) >> 3)) {
        return 1;
    }
    return 0;
}

// The group loop's index j is declared at the top, before total (it gives DQV's registers).
THUMB int btl::BattleSelectTarget::unkfunc_dqv_021308a8(BattleSelectTargetParam* param)
{
    status::CharacterStatus* list[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        list[i] = 0;
    }
    unsigned char groups[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        groups[i] = 0;
    }
    unsigned char indices[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        indices[i] = 0;
    }
    status::CharacterStatus* actor;
    int count;
    int actorIndex;
    int num;
    int j;
    int total;
    int groupCount;
    int k;
    int group;
    actor = param->actorCharacterStatus_;
    group = param->targetGroup_;
    count = param->getSourceCountForGroupDead(group);
    actorIndex = -1;

    if (!BattleSecondCheck::unkfunc_dqv_0212efa4(param) && !param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        unkfunc_dqv_02130e24(param);
        return 0;
    }

    num = 0;
    for (int i = 0; i < count; i++) {
        list[num] = param->getSourceCharacterStatusForGroupDead(group, i);
        groups[num] = group;
        indices[num] = i;
        if (BattleSecondCheck::targetCheckInGroup(param, group, i)) {
            if (actor == list[num]) {
                actorIndex = num;
            }
            num++;
        }
    }

    total = num;
    if (total == 0 || param->actorCharacterStatus_->characterType_ == MONSTER) {
        for (int g = 0; g < 4; g++) {
            if (group != g) {
                groupCount = param->getSourceCountForGroupDead(g);
                if (groupCount > 0) {
                    for (j = 0; j < groupCount; j++) {
                        list[total] = param->getSourceCharacterStatusForGroupDead(g, j);
                        groups[total] = g;
                        indices[total] = j;
                        if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                            total++;
                        }
                        else if (BattleSecondCheck::targetCheckInGroup(param, g, j)) {
                            if (actor == list[num]) {
                                actorIndex = num;
                            }
                            total++;
                        }
                    }
                }
            }
        }
    }

    if (total == 0) {
        unkfunc_dqv_02130e24(param);
        return 0;
    }

    int pick;
    if (param->actionIndex_ == 0x47) {
        unsigned char awake[18] = { 0 };
        for (int i = 0; i < 18; i++) {
            awake[i] = 0;
        }
        int awakeCount = 0;
        for (k = 0; k < total; k++) {
            if (!list[k]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefenceChange)) {
                awake[awakeCount] = k;
                awakeCount++;
            }
        }
        if (awakeCount > 0) {
            dssrand::rand(awakeCount);
        }
        pick = dssrand::rand(total);
    }
    else {
        pick = BattleSecondCheck::randomTargetIndex(param, total, actorIndex);
    }

    param->setTargetCharacterStatus(0, list[pick]);
    param->targetCount_ = 1;
    param->targetGroup_ = groups[pick];
    param->targetIndex_ = indices[pick];
    return 1;
}

THUMB int btl::BattleSelectTarget::setTargetGroup(btl::BattleSelectTargetParam* param)
{
    int groups[4] = { -1 };
    for (int g = 0; g < 4; g++) {
        groups[g] = -1;
    }
    int group = param->targetGroup_;
    int i = 0;
    int groupCount = 0;

    if (param->callTarget_ == BattleSelectTargetParam::StartTurn && unkfunc_dqv_021306bc(param)) {
        return 1;
    }
    if (!BattleSecondCheck::unkfunc_dqv_0212faa8(param) && !param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        unkfunc_dqv_02130e24(param);
        return 0;
    }

    int count = param->getSourceCountForGroupDead(group);
    int okCount = 0;
    int unreflected = 0;
    for (; i < count; i++) {
        if (BattleSecondCheck::checkNoMahokanta(param->getSourceCharacterStatusForGroupDead(group, i))) {
            unreflected++;
        }
        if (BattleSecondCheck::targetCheckInGroup(param, group, i)) {
            okCount++;
        }
    }
    if (BattleSecondCheck::unkfunc_dqv_0212fab0(param, count, okCount, unreflected)) {
        groups[0] = group;
        groupCount++;
    }

    if (groupCount == 0 || param->actorCharacterStatus_->characterType_ == MONSTER) {
        for (int g = 0; g < 4; g++) {
            int groupSize = param->getSourceCountForGroupDead(g);
            if (groupSize != 0) {
                int groupOk = 0;
                int groupUnreflected = 0;
                for (; i < groupSize; i++) {
                    if (BattleSecondCheck::checkNoMahokanta(param->getSourceCharacterStatusForGroupDead(g, i))) {
                        groupUnreflected++;
                    }
                    if (BattleSecondCheck::targetCheckInGroup(param, g, i)) {
                        groupOk++;
                    }
                }
                if (BattleSecondCheck::unkfunc_dqv_0212fab0(param, groupSize, groupOk, groupUnreflected)) {
                    groups[groupCount] = g;
                    groupCount++;
                }
                else if (param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                    groups[groupCount] = g;
                    groupCount++;
                }
            }
        }
    }

    if (groupCount == 0) {
        unkfunc_dqv_02130e24(param);
        return 0;
    }

    group = groups[dssrand::rand(groupCount)];
    count = param->getSourceCountForGroupDead(group);
    for (i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, param->getSourceCharacterStatusForGroupDead(group, i));
    }
    param->targetCount_ = count;
    param->targetGroup_ = group;
    return 1;
}

THUMB int btl::BattleSelectTarget::setTargetAllWithCarriage(btl::BattleSelectTargetParam* param)
{
    return setTargetAll(param);
}

THUMB int btl::BattleSelectTarget::setTargetAll(btl::BattleSelectTargetParam* param)
{
    status::CharacterStatus* target;
    int count = param->sourceCount_;
    int okCount = 0;
    int unreflected = 0;
    status::HaveStatusInfo* info;
    if (param->callTarget_ == BattleSelectTargetParam::StartTurn && unkfunc_dqv_02130790(param)) {
        return 1;
    }
    if (!BattleSecondCheck::unkfunc_dqv_0212efa4(param) && !param->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        unkfunc_dqv_02130e24(param);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (BattleSecondCheck::checkNoMahokanta(param->getSourceCharacterStatus(i))) {
            unreflected++;
        }
        if (BattleSecondCheck::targetCheckAt(param, i)) {
            okCount++;
        }
    }
    if (!BattleSecondCheck::unkfunc_dqv_0212fa5c(param, okCount, unreflected)) {
        status::CharacterStatus* actor = param->actorCharacterStatus_;
        if (actor->isGrowType() && param->actionIndex_ == 0x1ec) {
            param->setTargetCharacterStatus(0, actor);
            param->targetCount_ = 1;
            return 1;
        }
        if (!actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
            unkfunc_dqv_02130e24(param);
            return 0;
        }
    }

    int outCount = 0;
    for (int i = 0; i < count; i++) {
        target = param->getSourceCharacterStatus(i);
        info = &target->haveStatusInfo_;
        if (!info->unkfunc_dqv_020102d8() && !info->isDisappearFlag()) {
            if (param->actionIndex_ != 0x3f || count <= 1 || target != param->actorCharacterStatus_) {
                param->setTargetCharacterStatus(outCount, target);
                outCount++;
            }
        }
    }
    param->targetCount_ = outCount;
    return 1;
}

THUMB void btl::BattleSelectTarget::unkfunc_dqv_02130e24(BattleSelectTargetParam* param)
{
    param->actorCharacterStatus_->haveBattleStatus_.setActionDisable2nd();
    param->actorCharacterStatus_->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 1);
}

THUMB void btl::BattleSelectTarget::setTargetSpecial(status::UseActionParam* param)
{
    if (param->actorCharacterStatus_->characterType_ == PLAYER) {
        setTargetSpecialToMonster(param);
    }
    if (param->actorCharacterStatus_->characterType_ == MONSTER) {
        setTargetSpecialToPlayer(param);
        param->targetCharacterStatus_[0]->haveStatusInfo_.addSpTargetCount();
    }
}

THUMB void btl::BattleSelectTarget::setTargetSpecialToPlayer(status::UseActionParam* param)
{
    status::CharacterStatus* actor;
    int aliveCount;
    int i;
    int count;
    int target;
    int aliveIndex;
    int value;

    if (g_Global.fightStadiumFlag_) {
        return;
    }

    status::g_Party.setBattleMode();
    count = status::g_Party.getCount();

    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.isInsideCarriage(i) == 0) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
                aliveCount++;
            }
        }
    }

#ifdef DQ5_PC  // the same, each case in its own scope (clang refuses jumping over the tables' initialisation)
    switch (aliveCount) {
    case 1:
        target = 0;
        break;
    case 2: {
        SpecialPlayerRate2 table = specialPlayerRate2;
        target = dss::arrayToIndex(table.rate_, dssrand::rand(256), 2);
        break;
    }
    case 3: {
        SpecialPlayerRate3 table2 = specialPlayerRate3;
        target = dss::arrayToIndex(table2.rate_, dssrand::rand(256), 3);
        break;
    }
    default: {
        SpecialPlayerRate4 table3 = specialPlayerRate4;
        target = dss::arrayToIndex(table3.rate_, dssrand::rand(256), 4);
        break;
    }
    }
#else
    switch (aliveCount) {
    case 1:
        target = 0;
        break;
    case 2:
        SpecialPlayerRate2 table = specialPlayerRate2;
        target = dss::arrayToIndex(table.rate_, dssrand::rand(256), 2);
        break;

    case 3:
        SpecialPlayerRate3 table2 = specialPlayerRate3;
        target = dss::arrayToIndex(table2.rate_, dssrand::rand(256), 3);
        break;
    default:
        SpecialPlayerRate4 table3 = specialPlayerRate4;
        target = dss::arrayToIndex(table3.rate_, dssrand::rand(256), 4);
        break;
    }
#endif
    aliveIndex = 0;
    for (i = 0; i < count; i++) {
        if (status::g_Party.isInsideCarriage(i) == 0) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
                if (target == aliveIndex) {
                    target = i;
                    break;
                }
                aliveIndex++;
            }
        }
    }

    param->targetCharacterStatus_[0] = status::g_Party.getPlayerStatus(target);
    param->targetCount_ = 1;
    actor = param->actorCharacterStatus_;
    value = status::getUsuallyAttackEffectValue(actor, status::g_Party.getPlayerStatus(target));
    param->unk_dqv_bc = value;
    param->unkfunc_dqv_020228ec(value);
    param->unkfunc_dqv_02022904(value);
    param->damage_ = value;
}

THUMB void btl::BattleSelectTarget::setTargetSpecialToMonster(status::UseActionParam* param)
{
    BattleSelectTargetParam list;
    int values[8];
    int group;
    int count;
    int i;
    list.clear();
    setTargetMonster(&list);

    group = param->actorCharacterStatus_->haveBattleStatus_.selectedGroup_;
    list.targetGroup_ = group;

    count = list.getSourceCountForGroup(group);
    for (int i = 0; i < count; i++) {
        specialTarget_[i] = list.getSourceCharacterStatusForGroup(group, i);
    }

    for (int g = 0; g < 4; g++) {
        if (g != group && count == 0) {
            count = list.getSourceCountForGroup(g);
            i = 0;
            if (count > 0) {
                group = g;
                for (; i < count; i++) {
                    specialTarget_[i] = list.getSourceCharacterStatusForGroup( g, i);
                }
            }
        }
    }

    for (int i = 0; i < 8; i++) {
        values[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefenceChange);
    }
    for (int i = 0; i < count; i++) {
        if (!specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefenceChange)) {
            param->targetCharacterStatus_[0] = specialTarget_[i];
            data_020df424 = 0;
            unkfunc_dqv_0203d0a0(param, 1);
            param->damage_ = param->unk_dqv_bc;
            break;
        }
    }
    for (int i = 0; i < count; i++) {
        values[i] = param->unk_dqv_c0;
        specialTarget_[i]->haveStatusInfo_.setSpecialTargetDamage(values[i]);
    }

    count = unkfunc_dqv_0213118c(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
    count = unkfunc_dqv_0213120c(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
    count = setTargetSpecialToMonsterNoSpazz2(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
    count = setTargetSpecialToMonsterNoConfusion2(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
    count = setTargetSpecialToMonsterNearDeath2(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
    count = setTargetSpecialToMonsterHpMin2(count);
    if (count == 1) {
        setTargetSpecialToParam2(param);
        return;
    }
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_0213118c(int targetCount)
{
    status::CharacterStatus* list[8] = { 0 };
    int count;

    count = 0;
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        if (specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron) == 0) {
            list[count++] = specialTarget_[i];
        }
    }
    if (count != 0) {
        for (int i = 0; i < 8; i++) {
            specialTarget_[i] = 0;
        }
        for (int i = 0; i < count; i++) {
            specialTarget_[i] = list[i];
        }
    }
    else {
        count = targetCount;
    }
    return count;
}

THUMB int btl::BattleSelectTarget::unkfunc_dqv_0213120c(int targetCount)
{
    status::CharacterStatus* list[8] = { 0 };
    int count;

    count = 0;
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        if (specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep) == 0) {
            list[count++] = specialTarget_[i];
        }
    }
    if (count != 0) {
        for (int i = 0; i < 8; i++) {
            specialTarget_[i] = 0;
        }
        for (int i = 0; i < count; i++) {
            specialTarget_[i] = list[i];
        }
    }
    else {
        count = targetCount;
    }
    return count;
}

THUMB int btl::BattleSelectTarget::setTargetSpecialToMonsterNoSpazz2(int targetCount)
{
    status::CharacterStatus* list[8] = { 0 };
    int noSpazzCount;

    noSpazzCount = 0;
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        if (specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz) == 0) {
            list[noSpazzCount++] = specialTarget_[i];
        }
    }
    if (noSpazzCount != 0) {
        for (int i = 0; i < 8; i++) {
            specialTarget_[i] = 0;
        }
        for (int i = 0; i < noSpazzCount; i++) {
            specialTarget_[i] = list[i];
        }
    }
    else {
        noSpazzCount = targetCount;
    }
    return noSpazzCount;
}

THUMB int btl::BattleSelectTarget::setTargetSpecialToMonsterNoConfusion2(int targetCount)
{
    status::CharacterStatus* list[8] = { 0 };
    int noConfusionCount;

    noConfusionCount = 0;
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        if (specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion) == 0) {
            list[noConfusionCount++] = specialTarget_[i];
        }
    }
    if (noConfusionCount != 0) {
        for (int i = 0; i < 8; i++) {
            specialTarget_[i] = 0;
        }
        for (int i = 0; i < noConfusionCount; i++) {
            specialTarget_[i] = list[i];
        }
    }
    else {
        noConfusionCount = targetCount;
    }
    return noConfusionCount;
}

THUMB int btl::BattleSelectTarget::setTargetSpecialToMonsterNearDeath2(int targetCount)
{
    status::CharacterStatus* list[8] = { 0 };
    status::CharacterStatus* target;
    int damage;
    int maxHp;
    int nearCount;

    nearCount = 0;
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        damage = specialTarget_[i]->haveStatusInfo_.getSpecialTargetDamage();
        if (specialTarget_[i]->haveStatusInfo_.getHp() <= damage) {
            list[nearCount++] = specialTarget_[i];
        }
    }
    if (nearCount != 0) {
        for (int i = 0; i < 8; i++) {
            specialTarget_[i] = 0;
        }
        for (int i = 0; i < nearCount; i++) {
            specialTarget_[i] = list[i];
        }
        maxHp = 0;
        target = 0;
        for (int i = 0; i < nearCount; i++) {
            if (maxHp < specialTarget_[i]->haveStatusInfo_.getHp()) {
                maxHp = specialTarget_[i]->haveStatusInfo_.getHp();
                target = specialTarget_[i];
            }
        }
        if (target != 0) {
            nearCount = 1;
            for (int i = 0; i < 8; i++) {
                specialTarget_[i] = 0;
            }
            specialTarget_[0] = target;
        }
    }
    else {
        nearCount = targetCount;
    }
    return nearCount;
}

THUMB int btl::BattleSelectTarget::setTargetSpecialToMonsterHpMin2(int targetCount)
{
    int values[8];
    int damage;
    int index;
    status::CharacterStatus* target;

    for (int i= 0; i < targetCount; i++) {
        values[i] = 0;
    }
    for (int i= 0; i < targetCount; i++) {
        damage = specialTarget_[i]->haveStatusInfo_.getSpecialTargetDamage();
        values[i] = specialTarget_[i]->haveStatusInfo_.getHp() - damage;
    }
    index = dss::arrayToMinIndex(values, targetCount);
    target = specialTarget_[index];
    for (int i = 0; i < 8; i++) {
        specialTarget_[i] = 0;
    }
    specialTarget_[0] = target;
    return 1;
}

THUMB void btl::BattleSelectTarget::setTargetSpecialToParam2(status::UseActionParam* param)
{
    if (specialTarget_[0] != 0) {
        if (specialTarget_[0]->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefenceChange)) {
            param->targetCharacterStatus_[0] = specialTarget_[0];
            data_020df424 = 0;
            unkfunc_dqv_0203d0a0(param, 1);
            specialTarget_[0]->haveStatusInfo_.setSpecialTargetDamage(param->unk_dqv_bc);
        }
        param->targetCharacterStatus_[0] = specialTarget_[0];
        param->targetCount_ = 1;
        param->damage_ = specialTarget_[0]->haveStatusInfo_.getSpecialTargetDamage();
    }
}

THUMB int btl::BattleSelectTarget::setTargetCrossFire(status::UseActionParam* param)
{
    BattleSelectTargetParam list;
    int i;
    int found;
    int crossFire;

    list.clear();
    list.actorCharacterStatus_ = param->actorCharacterStatus_;

    if (param->actorCharacterStatus_->characterType_ == PLAYER) {
        setTargetMonster(&list);
    }
    if (param->actorCharacterStatus_->characterType_ == MONSTER) {
        setTargetPlayer(&list);
    }

    crossFire = param->actorCharacterStatus_->haveBattleStatus_.crossFire_;
    if (crossFire == 0) {
        return 0;
    }

    if (crossFire == 1) {
        found = -1;
        int target = param->actorCharacterStatus_->haveBattleStatus_.crossFireTarget_;
        if (target != -1) {
            int count = list.sourceCount_;
            for (i = 0; i < count; i++) {
                if (target == list.getSourceCharacterStatus(i)->arrayIndex_) {
                    found = i;
                    break;
                }
            }
        }
        if (found == -1) {
            target = -1;
        }
        if (target == -1) {
            found = dssrand::rand(list.sourceCount_);
            list.actorCharacterStatus_->haveBattleStatus_.crossFireTarget_ = list.getSourceCharacterStatus(found)->arrayIndex_;
        }
        param->targetCharacterStatus_[0] = list.getSourceCharacterStatus(found);
        param->targetCount_ = 1;
    }

    if (crossFire == 2) {
        int hp[8];
        for (int i = 0; i < 8; i++) {
            hp[i] = 0;
        }
        int count = list.targetCount_;
        for (int i = 0; i < count; i++) {
            hp[i] = list.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        }
        int index =  dss::arrayToMinIndex(hp, count);
        param->targetCharacterStatus_[0] = list.getSourceCharacterStatus(index);
        param->targetCount_ = 1;
    }

    if (crossFire == 3) {
        list.setTargetCharacterStatus(0, list.getSourceCharacterStatus(list.targetCount_ - 1));
        list.targetCount_ = 1;
        param->targetCharacterStatus_[0] = list.getSourceCharacterStatus(0);
        param->targetCount_ = 1;
    }
    return 1;
}

THUMB void btl::BattleSelectTarget::setActorAction(status::UseActionParam* param,
                                             BattleSelectTargetParam::CallTargetSelect select)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;

    if (actor->haveStatusInfo_.isDeath()) {
        return;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        return;
    }
    if (actor->haveBattleStatus_.actionIndex_ == 0x1de) {
        param->setActionIndex(actor->haveBattleStatus_.actionIndex_);
        return;
    }

    if (select == BattleSelectTargetParam::StartTurn) {
        if (actor->haveBattleStatus_.brains_ == 2) {
            actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartTurn, 0);
        }
    }
    else {
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 0);
    }

    if (param->actionIndex_ == 0) {
        if (select == BattleSelectTargetParam::StartTurn) {
            actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartTurn, 0);
        }
        else {
            actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 0);
        }
    }

    param->actorCharacterStatus_->haveBattleStatus_.unkfunc_dqv_02012940();

    param->setActionIndex(actor->haveBattleStatus_.actionIndex_);
    param->itemSortIndex_ = actor->haveBattleStatus_.sortIndex_;
}
