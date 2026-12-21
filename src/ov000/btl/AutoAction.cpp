// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/AutoAction.cpp, changed to DQV's
// DQV: the assist actions have their own class; a monster copying a party member
// (Mosyas) picks its actions too and, under Mosyas, may also defend (0x49); the
// tactics are numbers 0-6 (6: an order list read from HaveStatusInfo 0x428); the
// action chosen is kept (selectAction_/selectGroup_) so later steps keep it, and
// one used at a group is marked in AutoActionParam::usedActionFlag_.
#include "ov003/btl/AutoAction.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

#ifndef NONMATCHING
extern "C" void _s32_div_f();
#endif


// DQV: an attack worth more than this is taken at once
static int s_attackValueMin = 30;

THUMB btl::AutoAction::AutoAction()
{
    clear();
}

THUMB btl::AttackAutoActionParam::AttackAutoActionParam() {}
THUMB btl::AttackAutoActionParam::~AttackAutoActionParam() {}
THUMB btl::RecoveryAutoActionParam::RecoveryAutoActionParam() {}
THUMB btl::RecoveryAutoActionParam::~RecoveryAutoActionParam() {}
THUMB btl::DefenceAutoActionParam::DefenceAutoActionParam() {}
THUMB btl::DefenceAutoActionParam::~DefenceAutoActionParam() {}
THUMB btl::AssistAutoActionParam::AssistAutoActionParam() {}
THUMB btl::AssistAutoActionParam::~AssistAutoActionParam() {}

THUMB btl::AutoAction::~AutoAction()
{
}

THUMB void btl::AutoAction::clear()
{
    attackCount_ = 0;
    defenceCount_ = 0;
    assistCount_ = 0;
    recoveryCount_ = 0;

    for (int i = 0; i < 32; i++) {
        attackActionParam_[i].clear();
        defenceActionParam_[i].clear();
        assistActionParam_[i].clear();
        recoveryActionParam_[i].clear();
    }
    selectAction_ = 0;
    selectGroup_ = 0;
}

THUMB void btl::AutoAction::setup(status::CharacterStatus* player, int turn, int flag)
{
    clear();
    turn_ = turn;
    AutoActionParam::s_turn_ = turn;
    player_ = player;

    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 6) {
        setCommandAction();
        return;
    }

    setLevelDifference();
    if (encount::Encount::getSingleton()->tile_.level_ == 0) {
        AutoActionParam::s_unk_dqv_e430_ = 1;
    } else {
        AutoActionParam::s_unk_dqv_e430_ = 0;
    }

    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 4) {
        AttackAutoActionParam::s_rateEnable_ = 1;
        AttackAutoActionParam::s_attackRate_ = 150;
        AttackAutoActionParam::s_actionRate_ = 120;
    } else if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 1) {
        AttackAutoActionParam::s_rateEnable_ = 1;
        AttackAutoActionParam::s_attackRate_ = 130;
        AttackAutoActionParam::s_actionRate_ = 120;
    } else {
        AttackAutoActionParam::s_rateEnable_ = 0;
        AttackAutoActionParam::s_attackRate_ = 100;
        AttackAutoActionParam::s_actionRate_ = 100;
    }

    selectAction();
    selectMaxAction();
    setSelectAction();
    setMosyasAction();

    if (flag == 0) {
        switch (status::UseAction::getUseArea(selectAction_)) {
        case 1:
            if (selectGroup_ != -1) {
                AutoActionParam::usedActionFlag_[selectGroup_].set(selectAction_);
            }
            return;
        case 2:
            if (selectGroup_ != -1) {
                AutoActionParam::usedActionFlag_[selectGroup_].set(selectAction_);
            }
            return;
        case 3:
            AutoActionParam::usedActionFlag_[0].set(selectAction_);
            AutoActionParam::usedActionFlag_[1].set(selectAction_);
            AutoActionParam::usedActionFlag_[2].set(selectAction_);
            AutoActionParam::usedActionFlag_[3].set(selectAction_);
            break;
        case 0:
        case 4:
        case 5:
        case 6:
            break;
        }
    }
}

THUMB void btl::AutoAction::selectAction()
{
    add(0x47, 0);
    if (player_->haveStatusInfo_.isMosyasTarget()) {
        add(0x49, 0);
    }

    status::HaveAction* haveAction = &player_->haveStatusInfo_.haveAction_;
    int count = haveAction->getCount();
    for (int i = 0; i < count; i++) {
        if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 3 &&
            status::UseAction::getActionType(haveAction->getAction(i)) == status::UseAction::ActionTypeMagic &&
            !player_->haveStatusInfo_.isMosyasTarget()) {
            continue;
        }
        add(haveAction->getAction(i), 0);
    }

    int count2;
    status::HaveItem* haveItem = &player_->haveStatusInfo_.haveItem_;
    count2 = haveItem->getCount();
    for (int i = 0; i < count2; i++) {
        int itemIndex = haveItem->getItem(i);
        if (!status::UseItem::isLost(itemIndex)) {
            add(status::UseItem::getBattleUseAction(itemIndex), itemIndex);
        }
    }
}

THUMB void btl::AutoAction::selectMaxAction()
{
    int max = -1;
    attackMaxIndex_ = -1;
    for (int i = 0; i < attackCount_; i++) {
        if (max < attackActionParam_[i].getMaxGroupValue()) {
            max = attackActionParam_[i].getMaxGroupValue();
            attackMaxIndex_ = i;
        }
    }
    if (attackMaxIndex_ == -1) {
        for (int i = 0; i < attackCount_; i++) {
            if (attackActionParam_[i].actionIndex_ == 0x47) {
                attackMaxIndex_ = i;
                break;
            }
        }
    }

    max = 0;
    recoveryMaxIndex_ = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (max < recoveryActionParam_[i].getMaxGroupValue()) {
            max = recoveryActionParam_[i].getMaxGroupValue();
            recoveryMaxIndex_ = i;
        }
    }

    max = -1;
    defenceMaxIndex_ = -1;
    for (int i = 0; i < defenceCount_; i++) {
        if (max < defenceActionParam_[i].getMaxGroupValue()) {
            max = defenceActionParam_[i].getMaxGroupValue();
            defenceMaxIndex_ = i;
        }
    }

    max = 0;
    assistMaxIndex_ = -1;
    for (int i = 0; i < assistCount_; i++) {
        if (max < assistActionParam_[i].getMaxGroupValue()) {
            max = assistActionParam_[i].getMaxGroupValue();
            assistMaxIndex_ = i;
        }
    }
}

THUMB void btl::AutoAction::setMosyasAction()
{
    if (!player_->haveStatusInfo_.isMosyasTarget()) {
        return;
    }

    AutoActionParam* params[16] = { 0 };
    for (int i = 0; i < 16; i++) {
        params[i] = 0;
    }
    int count = 0;

    for (int i = 0; i < attackCount_; i++) {
        params[count] = &attackActionParam_[i];
        count++;
    }
    for (int i = 0; i < recoveryCount_; i++) {
        params[count] = &recoveryActionParam_[i];
        if ((unsigned int)(recoveryActionParam_[i].actionIndex_ - 0x3d) <= 1 && player_->characterType_ == PLAYER) {
            int carriageOut = status::g_Party.getCarriageOutCount();
            recoveryActionParam_[i].maxGroup_ = 0;
            recoveryActionParam_[i].maxIndex_ = dssrand::rand(carriageOut);
        }
        count++;
    }
    for (int i = 0; i < defenceCount_; i++) {
        params[count] = &defenceActionParam_[i];
        count++;
    }
    for (int i = 0; i < assistCount_; i++) {
        params[count] = &assistActionParam_[i];
        count++;
    }

    AutoActionParam* param = params[dssrand::rand(count)];
    int itemIndex = param->itemIndex_;
    int actionIndex = param->actionIndex_;
    int group = param->maxGroup_;
    int target = param->maxIndex_;
    switch (status::UseAction::getUseArea(actionIndex)) {
    case 0:
    case 1:
        break;
    case 2:
        target = -1;
        break;
    case 3:
        target = -1;
        break;
    case 4:
    case 5:
    case 6:
        target = -1;
        break;
    }
    setAction(actionIndex, itemIndex, group, target);
}

THUMB void btl::AutoAction::setLevelDifference()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int total = 0;

    for (int i = 0; i < count; i++) {
        total += status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_;
    }

    playerLevel_ = total / count;

    monsterLevel_ = encount::Encount::getSingleton()->tile_.level_;
    if (monsterLevel_ == 0) {
        monsterLevel_ = 99;
    }
}

THUMB void btl::AutoAction::setSelectAction()
{
    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 4) {
        setSelectAttackAction(0);
        setSelectDefenceAction();
        setSelectAssistAction();
        setDefendAction();
    } else {
        setSelectAttackAction(0);
        setSelectAssistAction();
        setSelectDefenceAction();
        setDefendAction();
    }
    setSelectAttackAction(1);
    setSelectRecoveryAction();
}

THUMB void btl::AutoAction::add(int actionIndex, int itemIndex)
{
    if (validAction(actionIndex)) {
        switch (status::UseAction::getAIType(actionIndex)) {
        case status::UseAction::Attack:
            attackActionParam_[attackCount_].setup(actionIndex, itemIndex, player_);
            attackCount_++;
            break;
        case status::UseAction::Defence:
            defenceActionParam_[defenceCount_].setup(actionIndex, itemIndex, player_);
            defenceCount_++;
            break;
        case status::UseAction::Assist:
            assistActionParam_[assistCount_].setup(actionIndex, itemIndex, player_);
            assistCount_++;
            break;
        case status::UseAction::Recovery:
            recoveryActionParam_[recoveryCount_].setup(actionIndex, itemIndex, player_);
            recoveryCount_++;
            break;
        case status::UseAction::Invalid:
            break;
        }
    }
}

THUMB int btl::AutoAction::validAction(int actionIndex)
{
    if (actionIndex == 0x3F) {
        return 0;
    }
    if (status::UseAction::getUseMp(actionIndex) != 0) {
        status::HaveStatusInfo* info = &player_->haveStatusInfo_;
        if (status::UseAction::getUseMp(actionIndex) > info->getMp()) {
            return 0;
        }
    }
    if (status::UseAction::isMahoton(actionIndex)) {
        status::StatusChange* statusChange = &player_->haveStatusInfo_.statusChange_;
        if (statusChange->isEnable(status::StatusChange::StatusMahoton)) {
            return 0;
        }
        if (statusChange->isEnable(status::StatusChange::StatusFizzleZone)) {
            return 0;
        }
    }
    if (!(char)((ActionData::get(actionIndex)->unk_3b & 4) >> 2) && player_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        return 0;
    }
    if (actionIndex == 0x49) {
        if (player_->haveStatusInfo_.isMosyasTarget() != 0) {
            return 1;
        } else {
            return 0;
        }
    }
    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 4) {
        if (actionIndex == 3) {
            return 0;
        }
        if (actionIndex == 6) {
            return 0;
        }
        if (actionIndex == 9) {
            return 0;
        }
        if (actionIndex == 0xc) {
            return 0;
        }
        if (actionIndex == 0x10) {
            return 0;
        }
        if (actionIndex == 0x11) {
            return 0;
        }
    }
    return 1;
}

THUMB void btl::AutoAction::setSelectAttackAction(int force)
{
    if (selectAction_ != 0) {
        return;
    }
    if (attackMaxIndex_ == -1) {
        return;
    }
    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 2) {
        if (force && selectAction_ == 0) {
            setAction(0x49, 0, -1, -1);
        }
        return;
    }

    AttackAutoActionParam* param = &attackActionParam_[attackMaxIndex_];
    int actionIndex = param->actionIndex_;
    int itemIndex = param->itemIndex_;
    int group = param->maxGroup_;
    int target = param->maxIndex_;
    if (param->targetHpRate_[0] > s_attackValueMin) {
        setAction(actionIndex, itemIndex, group, target);
        if (actionIndex == 0x47 && group == -1) {
            setAction(0x49, 0, -1, -1);
        }
        return;
    }
    if (force && selectAction_ == 0) {
        setAction(actionIndex, itemIndex, group, target);
        if (actionIndex == 0x47 && group == -1) {
            setAction(0x49, 0, -1, -1);
        }
    }
}

THUMB void btl::AutoAction::setSelectRecoveryAction()
{
    setCurePoisonAction();
    setRecoveryAction();
    setAntiSpazzAction();
    setCurePoison2Action();
    setRebirthAction();
}

THUMB void btl::AutoAction::setSelectAssistAction()
{
    if (selectAction_ == 0) {
        setAssistAction();
    }
}

THUMB void btl::AutoAction::setAssistAction()
{
    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 0) {
        return;
    }
    if (assistMaxIndex_ == -1) {
        return;
    }
    AssistAutoActionParam* param = &assistActionParam_[assistMaxIndex_];
    int itemIndex = param->itemIndex_;
    int actionIndex = param->actionIndex_;
    int group = param->maxGroup_;
    int target = param->maxIndex_;
    if (status::UseAction::getUseArea(actionIndex) != status::UseItem::One) {
        target = -1;
    }
    setAction(actionIndex, itemIndex, group, target);
}

THUMB void btl::AutoAction::setSelectDefenceAction()
{
    if (selectAction_ == 0) {
        setDefenceAction();
    }
}

// the tactics that defend when low (4 before 3: an inline predicate keeps
// the two compares, a switch or a plain || gives a range check)
static inline bool isDefendCommand(int command)
{
    return command == 4 || command == 3;
}

THUMB void btl::AutoAction::setDefendAction()
{
    status::CharacterStatus* player = player_;
    int percent = 100 * player->haveStatusInfo_.getHp() / player->haveStatusInfo_.getHpMax();
    if (isDefendCommand(player_->haveStatusInfo_.haveStatus_.battleCommand_)) {
        if (percent <= 30) {
            setAction(0x49, 0, -1, -1);
        }
    }
    if (selectAction_ == 0) {
        switch (player_->haveStatusInfo_.haveStatus_.battleCommand_) {
        case 1:
        case 2: {
            int recovery = 0;
            if (recoveryMaxIndex_ != -1 && recoveryActionParam_[recoveryMaxIndex_].getMaxGroupValue() != 0) {
                recovery = 1;
            }
            if (recovery && percent <= 30) {
                setAction(0x49, 0, -1, -1);
            }
            break;
        }
        default:
            break;
        }
    }
}

THUMB void btl::AutoAction::setDefenceAction()
{
    if (player_->haveStatusInfo_.haveStatus_.battleCommand_ == 0) {
        return;
    }
    if (defenceMaxIndex_ == -1) {
        return;
    }
    DefenceAutoActionParam* param = &defenceActionParam_[defenceMaxIndex_];
    int itemIndex = param->itemIndex_;
    int actionIndex = param->actionIndex_;
    int group = param->maxGroup_;
    int target = param->maxIndex_;
    if (status::UseAction::getUseArea(actionIndex) != status::UseItem::One) {
        target = -1;
    }
    setAction(actionIndex, itemIndex, group, target);
}

// 2026-10-30: all 24 orders of the four param locals (best is this one), the param pointer before the HP test, no pointer: 8 or more.
// target declared first and assigned after the other three: actionIndex in r6, target in r7
THUMB void btl::AutoAction::setRecoveryAction()
{
    if (recoveryMaxIndex_ != -1) {
        int percent = 30;
        int command = player_->haveStatusInfo_.haveStatus_.battleCommand_;
        if (command == 0) percent = 30;
        if (command == 4) percent = 70;
        if (command == 1) percent = 50;
        if (command == 3) percent = 50;
        if (command == 2) percent = 50;

        if (recoveryActionParam_[recoveryMaxIndex_].isMemberHpDown(100 - percent)) {
            RecoveryAutoActionParam* param = &recoveryActionParam_[recoveryMaxIndex_];
            int target;
            int itemIndex = param->itemIndex_;
            int actionIndex = param->actionIndex_;
            int group = param->maxGroup_;
            target = param->maxIndex_;

            if (status::UseAction::getUseType(actionIndex) == 0) {
                if (100 * player_->haveStatusInfo_.getHp() / player_->haveStatusInfo_.getHpMax() >= percent) {
                    return;
                }
            }
            if (status::UseAction::getUseArea(actionIndex) != status::UseItem::One) {
                target = -1;
            }
            setAction(actionIndex, itemIndex, group, target);
        }
    }
}

THUMB void btl::AutoAction::setRebirthAction()
{
    if (recoveryMaxIndex_ != -1) {
        if (recoveryActionParam_[recoveryMaxIndex_].isMemberDeath()) {
            int index = -1;
            for (int i = 0; i < recoveryCount_; i++) {
                if (recoveryActionParam_[i].actionIndex_ == 0x3D) {
                    index = i;
                    break;
                }
            }
            for (int i = 0; i < recoveryCount_; i++) {
                if (recoveryActionParam_[i].actionIndex_ == 0x3E) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                setAction(recoveryActionParam_[index].actionIndex_,
                          0,
                          recoveryActionParam_[index].maxGroup_,
                          recoveryActionParam_[index].maxIndex_);
            }
        }
    }
}

THUMB void btl::AutoAction::setAntiSpazzAction()
{
    if (recoveryCount_ != 0) {
        if (recoveryActionParam_[0].getMemberSpazz()) {
            int index = -1;
            for (int i = 0; i < recoveryCount_; i++) {
                if (recoveryActionParam_[i].actionIndex_ == 0x41) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                setAction(recoveryActionParam_[index].actionIndex_, 0, 0, -1);
            }
        }
    }
}

THUMB void btl::AutoAction::setCurePoisonAction()
{
    if (recoveryCount_ != 0) {
        if (recoveryActionParam_[0].countPoison()) {
            int index = -1;
            for (int i = 0; i < recoveryCount_; i++) {
                if (recoveryActionParam_[i].actionIndex_ == 0x40) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                setAction(recoveryActionParam_[index].actionIndex_, -1,
                          recoveryActionParam_[index].maxGroup_,
                          recoveryActionParam_[index].maxIndex_);
            }
        }
    }
}

THUMB void btl::AutoAction::setCurePoison2Action()
{
    if (recoveryCount_ != 0) {
        if (recoveryActionParam_[0].countPoison2()) {
            int index = -1;
            for (int i = 0; i < recoveryCount_; i++) {
                if (recoveryActionParam_[i].actionIndex_ == 0x40) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                setAction(recoveryActionParam_[index].actionIndex_, -1,
                          recoveryActionParam_[index].maxGroup_,
                          recoveryActionParam_[index].maxIndex_);
            }
        }
    }
}

THUMB void btl::AutoAction::setAction(int actionIndex, int itemIndex, int groupIndex, int targetIndex)
{
    status::CharacterStatus* player = player_;

    if (player->characterType_ == MONSTER) {
        if (groupIndex == player->characterGroup_) {
            if (actionIndex == 0x32) actionIndex = 0x33;
            if (actionIndex == 0x35) actionIndex = 0x36;
            if (actionIndex == 0x38) actionIndex = 0x39;
        } else {
            if (actionIndex == 0x32) actionIndex = 0x34;
            if (actionIndex == 0x35) actionIndex = 0x37;
            if (actionIndex == 0x38) actionIndex = 0x3a;
        }
    }

    if (actionIndex == 0x47) {
        player->haveBattleStatus_.setSelectCommand(status::HaveBattleStatus::Attack, actionIndex);
    } else if (actionIndex == 0x49) {
        player->haveBattleStatus_.setSelectCommand(status::HaveBattleStatus::Defence, actionIndex);
    } else if (actionIndex >= 0xdb && actionIndex <= 0x10c) {
        int count;
        status::HaveItem* haveItem = &player->haveStatusInfo_.haveItem_;
        count = haveItem->getCount();
        for (int i = 0; i < count; i++) {
            if (itemIndex == haveItem->getItem(i)) {
                player_->haveBattleStatus_.setSelectCommand(status::HaveBattleStatus::UseItem, i);
                break;
            }
        }
    } else {
        player->haveBattleStatus_.setSelectCommand(status::HaveBattleStatus::UseAction, actionIndex);
    }

    player_->haveBattleStatus_.setActionIndex(actionIndex);
    player_->haveBattleStatus_.selectedGroup_ = groupIndex;
    player_->haveBattleStatus_.selectedTarget_ = targetIndex;
    selectAction_ = actionIndex;
    selectGroup_ = groupIndex;
}

THUMB void btl::AutoAction::setCommandAction()
{
    switch (player_->haveStatusInfo_.unk_dqv_428) {
    case 0:
        setCommandDefence();
        break;
    case 1:
        setCommandConfusion();
        break;
    case 2:
        setCommandAttack(100);
        break;
    case 3:
        setCommandAttack(50);
        break;
    case 4:
        setCommandAttack(20);
        break;
    case 5:
        setCommandAction42();
        break;
    }
    commandCount_++;
}

THUMB void btl::AutoAction::setCommandDefence()
{
    setAction(0x49, 0, 0, -1);
}

THUMB void btl::AutoAction::setCommandConfusion()
{
    player_->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusConfusion, 0);
}

THUMB void btl::AutoAction::setCommandAttack(int rate)
{
    switch (rate) {
    case 100:
        setAction(0x47, 0, 0, -1);
        break;
    case 50:
        if (commandCount_ % 2 == 0) {
            setAction(0x47, 0, 0, -1);
        } else {
            setAction(0x49, 0, 0, -1);
        }
        break;
    case 20:
        if (commandCount_ % 5 == 0) {
            setAction(0x47, 0, 0, -1);
        } else {
            setAction(0x49, 0, 0, -1);
        }
        break;
    }
}

THUMB void btl::AutoAction::setCommandAction42()
{
    setAction(0x42, -1, -1, -1);
}
