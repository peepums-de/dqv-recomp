// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleActor2.cpp, changed to DQV's
// DQV: the action runs through two task lists (DqvActionRunnerList: one runner per
// target, DqvActionEndList); no change, tarot or parupunte; the actor's agility varies
// by 20 either way; the targets of a party member's tactics (setupAutoAction),
// Dragoram and confusion (setupStartTurnAction) and of a monster drawn as a party
// member (setupMosyasTargets, its own target lists) are chosen here.
#include "ov003/btl/BattleActor2.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"
#include "ov003/btl/selectAI.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "ov015/btl/BattleSelectTarget.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Random.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"

btl::AutoAction autoAction;

THUMB btl::DqvActionRunner::DqvActionRunner()
{
}

THUMB btl::DqvActionRunner::~DqvActionRunner()
{
}

THUMB btl::BattleActor2::BattleActor2()
{
}

THUMB btl::BattleActor2::~BattleActor2()
{
}

THUMB void btl::BattleActor2::setup(status::CharacterStatus* chara)
{
    if (chara != 0) {
        characterStatus_ = chara;
        haveBattleStatus_ = &chara->haveBattleStatus_;
        agility_ = chara->haveStatusInfo_.getAgility(0);
        agility_ = agility_ * 10;
        agility_ = status::getRandomVariation(agility_, 20, 20);
    } else {
        characterStatus_ = 0;
        haveBattleStatus_ = 0;
    }
    useActionParam_.clear();
    useActionParam_.actorCharacterStatus_ = chara;
}

THUMB void btl::BattleActor2::setup()
{
    actionList_.setup(&useActionParam_);
    end_ = 0;
    listIndex_ = 0;
}

THUMB void btl::BattleActor2::execute()
{
    if (listIndex_ == 0 && !actionList_.execute()) {
        listIndex_ = 1;
    }
    if (listIndex_ == 1 && !endList_.execute()) {
        listIndex_ = 2;
    }
    if (listIndex_ == 2) {
        actionList_.finishAction();
        end_ = 1;
    }
}

THUMB int btl::BattleActor2::isEnd()
{
    return end_;
}

THUMB void btl::BattleActor2::reattack()
{
    useActionParam_.clear();
    useActionParam_.actorCharacterStatus_ = characterStatus_;
    btl::BattleSelectTarget::setActorAction(&useActionParam_, btl::BattleSelectTargetParam::StartRound);
    btl::BattleSelectTarget::setTarget(&useActionParam_, btl::BattleSelectTargetParam::StartRound);
}

THUMB void btl::BattleActor2::meganteRing()
{
    characterStatus_->haveBattleStatus_.setupSpecialAction(0x1ec);
    int actionIndex = characterStatus_->haveBattleStatus_.actionIndex_;
    useActionParam_.clear();
    useActionParam_.setActionIndex(actionIndex);
    useActionParam_.actorCharacterStatus_ = characterStatus_;
    btl::BattleSelectTarget::setTarget(&useActionParam_, btl::BattleSelectTargetParam::StartRound);
}

THUMB void btl::BattleActor2::megazaruRing()
{
    characterStatus_->haveBattleStatus_.setupSpecialAction(0x1eb);
    int actionIndex = characterStatus_->haveBattleStatus_.actionIndex_;
    useActionParam_.clear();
    useActionParam_.setActionIndex(actionIndex);
    useActionParam_.actorCharacterStatus_ = characterStatus_;
    btl::BattleSelectTarget::setTarget(&useActionParam_, btl::BattleSelectTargetParam::StartRound);
}

THUMB void btl::BattleActor2::setAction()
{
    haveBattleStatus_->setActionSelect(status::HaveBattleStatus::StartRound, 0);
    useActionParam_.setActionIndex(haveBattleStatus_->actionIndex_);
    useActionParam_.actorCharacterStatus_ = characterStatus_;
    useActionParam_.itemSortIndex_ = haveBattleStatus_->sortIndex_;
    if (useActionParam_.actionIndex_ != 0x1de) {
        setupAutoAction(&useActionParam_, 1);
        setupMosyasAutoAction(&useActionParam_);
        btl::BattleSelectTarget::setTarget(&useActionParam_, btl::BattleSelectTargetParam::StartRound);
    }
}

THUMB void btl::BattleActor2::setupStartTurnAction(status::UseActionParam* useActionParam, int first)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        return;
    }
    if (first) {
        btl::BattleSelectTarget::setActorAction(useActionParam, btl::BattleSelectTargetParam::StartTurn);
    }
    btl::BattleSelectTarget::setTarget(useActionParam, btl::BattleSelectTargetParam::StartTurn);

    if (useActionParam->actionIndex_ == 0x1de) {
        return;
    }
    if (actor->haveBattleStatus_.actionIndex_ == 0x1de) {
        return;
    }

    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDragoram)) {
        useActionParam->clear();
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 0);
        useActionParam->setActionIndex(actor->haveBattleStatus_.actionIndex_);
        useActionParam->actorCharacterStatus_ = actor;
        btl::BattleSelectTarget::setTarget(useActionParam, btl::BattleSelectTargetParam::StartRound);
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
        useActionParam->clear();
        actor->haveBattleStatus_.setupConfuseAction();
        useActionParam->setActionIndex(actor->haveBattleStatus_.actionIndex_);
        useActionParam->actorCharacterStatus_ = actor;
        btl::BattleSelectTarget::setTarget(useActionParam, btl::BattleSelectTargetParam::StartRound);
        btl::BattleSelectTarget::setTarget(useActionParam, btl::BattleSelectTargetParam::StartTurn);
    }
}

THUMB void btl::BattleActor2::setupAutoAction(status::UseActionParam* useActionParam, int flag)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (useActionParam->actionIndex_ == 0x1de) {
        return;
    }
    if (actor->haveBattleStatus_.actionIndex_ == 0x1de) {
        return;
    }
    if (actor->characterType_ != PLAYER) {
        if (!actor->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
            return;
        }
    }
    if (actor->haveStatusInfo_.haveStatus_.battleCommand_ == 5) {
        return;
    }
    if (!actor->isGrowType()) {
        return;
    }
    if (!actor->haveStatusInfo_.unkfunc_dqv_0201056c()) {
        return;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        actor->haveStatusInfo_.setMosyasTarget(true);
    }
    if (actor->characterType_ == PLAYER && actor->haveStatusInfo_.haveStatus_.type_ == 5) {
        if (actor->haveStatusInfo_.isMosyasTarget()) {
            return;
        }
    }

    int turn = status::g_BattleResult.battleTurnCount_;
    autoAction.clear();
    autoAction.setup(actor, turn, flag);
    if (actor->haveBattleStatus_.getSelectCommand() == 3) {
        actor->haveStatusInfo_.haveItem_.getItem(actor->haveBattleStatus_.selectItem_);
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 0);
    }
    int actionIndex = actor->haveBattleStatus_.actionIndex_;
    useActionParam->clear();
    useActionParam->actorCharacterStatus_ = actor;
    useActionParam->setActionIndex(actionIndex);
}

THUMB void btl::BattleActor2::setupMosyasAutoAction(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (actor->characterType_ != PLAYER) {
        return;
    }
    if (actor->haveStatusInfo_.haveStatus_.type_ != 5) {
        return;
    }
    if (actor->haveStatusInfo_.getWisdom(0) >= 20) {
        return;
    }
    if (dssrand::rand(2)) {
        actor->haveStatusInfo_.setMosyasTarget(true);
    } else {
        actor->haveStatusInfo_.setMosyasTarget(false);
        return;
    }

    int turn = status::g_BattleResult.battleTurnCount_;
    autoAction.clear();
    autoAction.setup(actor, turn, 0);
    if (actor->haveBattleStatus_.getSelectCommand() == 3) {
        actor->haveStatusInfo_.haveItem_.getItem(actor->haveBattleStatus_.selectItem_);
        actor->haveBattleStatus_.setActionSelect(status::HaveBattleStatus::StartRound, 0);
    }
    int actionIndex = actor->haveBattleStatus_.actionIndex_;
    useActionParam->clear();
    useActionParam->actorCharacterStatus_ = actor;
    useActionParam->setActionIndex(actionIndex);
}

THUMB void btl::BattleActor2::setupMosyasTargets(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int actionIndex = useActionParam->actionIndex_;

    if (actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        btl::BattleSelectTargetParam param;
        param.clear();
        param.actionIndex_ = useActionParam->actionIndex_;
        param.actorCharacterStatus_ = actor;
        param.targetGroup_ = actor->haveBattleStatus_.selectedGroup_;
        param.targetIndex_ = actor->haveBattleStatus_.selectedTarget_;
        switch (status::UseAction::getUseType(actionIndex)) {
        case 0:
            setTargetSelf(&param);
            break;
        case 1:
            setTargetMonsterSide(actionIndex, &param);
            break;
        case 2:
            setTargetPartySide(actionIndex, &param);
            break;
        case 3:
            setTargetEveryone(&param);
            break;
        case 4:
            setTargetSelf(&param);
            break;
        }
        int count = param.targetCount_;
        for (int i = 0; i < count; i++) {
            useActionParam->targetCharacterStatus_[i] = param.getTargetCharacterStatus(i);
        }
        useActionParam->targetCount_ = count;
    }
}

THUMB void btl::BattleActor2::setTargetSelf(BattleSelectTargetParam* param)
{
    param->setTargetCharacterStatus(0, param->actorCharacterStatus_);
    param->targetCount_ = 1;
}

THUMB void btl::BattleActor2::setTargetMonsterSide(int actionIndex, BattleSelectTargetParam* param)
{
    switch (status::UseAction::getUseArea(actionIndex)) {
    case 0:
        param->targetCount_ = 1;
        param->setTargetCharacterStatus(0, param->actorCharacterStatus_);
        break;
    case 1:
        setTargetRandomMonster(param);
        break;
    case 2:
        setTargetMonsterGroup(param);
        break;
    case 3:
        setTargetMonsters(param);
        break;
    case 4:
    case 5:
    case 6:
        setTargetMonsters(param);
        break;
    }
}

THUMB void btl::BattleActor2::setTargetPartySide(int actionIndex, BattleSelectTargetParam* param)
{
    switch (status::UseAction::getUseArea(actionIndex)) {
    case 0:
        param->targetCount_ = 1;
        param->setTargetCharacterStatus(0, param->actorCharacterStatus_);
        break;
    case 1:
        setTargetRandomPlayer(param);
        break;
    case 2:
        setTargetPlayers(param);
        break;
    case 3:
        setTargetPlayers2(param);
        break;
    case 4:
    case 5:
    case 6:
        setTargetPlayers2(param);
        break;
    }
}

THUMB void btl::BattleActor2::setTargetEveryone(BattleSelectTargetParam* param)
{
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    int monsterCount = g_monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        targets[count] = g_monster.getMonsterStatus(i);
        count++;
    }

    status::g_Party.setBattleMode();
    int playerCount = status::g_Party.getCount();
    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            targets[count] = status::g_Party.getPlayerStatus(i);
            count++;
        }
    }

    for (int i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, targets[i]);
    }
    param->targetCount_ = count;
}

THUMB void btl::BattleActor2::setTargetRandomMonster(BattleSelectTargetParam* param)
{
    int group = param->targetGroup_;
    int monsterCount = g_monster.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < monsterCount; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            if (group == -1) {
                targets[count] = g_monster.getMonsterStatus(i);
                count++;
            } else if (group == g_monster.getMonsterStatus(i)->characterGroup_) {
                targets[count] = g_monster.getMonsterStatus(i);
                count++;
            }
        }
    }

    param->targetCount_ = 1;
    param->setTargetCharacterStatus(0, targets[dssrand::rand(count)]);
}

THUMB void btl::BattleActor2::setTargetRandomPlayer(BattleSelectTargetParam* param)
{
    status::g_Party.setBattleMode();
    int playerCount = status::g_Party.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            targets[count] = status::g_Party.getPlayerStatus(i);
            count++;
        }
    }

    param->targetCount_ = 1;
    param->setTargetCharacterStatus(0, targets[dssrand::rand(count)]);
}

THUMB void btl::BattleActor2::setTargetMonsterGroup(BattleSelectTargetParam* param)
{
    int group = param->targetGroup_;
    int monsterCount = g_monster.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < monsterCount; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            if (group == -1) {
                targets[count] = g_monster.getMonsterStatus(i);
                count++;
            } else if (group == g_monster.getMonsterStatus(i)->characterGroup_) {
                targets[count] = g_monster.getMonsterStatus(i);
                count++;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, targets[i]);
    }
    param->targetCount_ = count;
}

THUMB void btl::BattleActor2::setTargetPlayers(BattleSelectTargetParam* param)
{
    status::g_Party.setBattleMode();
    int playerCount = status::g_Party.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            targets[count] = status::g_Party.getPlayerStatus(i);
            count++;
        }
    }

    for (int i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, targets[i]);
    }
    param->targetCount_ = count;
}

THUMB void btl::BattleActor2::setTargetMonsters(BattleSelectTargetParam* param)
{
    int monsterCount = g_monster.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < monsterCount; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.isDeath()) {
            targets[count] = g_monster.getMonsterStatus(i);
            count++;
        }
    }

    for (int i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, targets[i]);
    }
    param->targetCount_ = count;
}

THUMB void btl::BattleActor2::setTargetPlayers2(BattleSelectTargetParam* param)
{
    status::g_Party.setBattleMode();
    int playerCount = status::g_Party.getCount();
    status::CharacterStatus* targets[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        targets[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            targets[count] = status::g_Party.getPlayerStatus(i);
            count++;
        }
    }

    for (int i = 0; i < count; i++) {
        param->setTargetCharacterStatus(i, targets[i]);
    }
    param->targetCount_ = count;
}

THUMB int btl::BattleActor2::isActionEnable()
{
    if (useActionParam_.actorCharacterStatus_->haveStatusInfo_.isDeath()) {
        return false;
    }
    if (useActionParam_.actorCharacterStatus_->haveBattleStatus_.escape_ != 0) {
        return false;
    }
    if (!useActionParam_.actorCharacterStatus_->haveStatusInfo_.isStatusChangeRelease()) {
        return true;
    }
    return false;
}
