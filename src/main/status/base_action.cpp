// Dragon Quest V: from DQIV-DECOMP's src/main/status/base_action.cpp, changed to
// DQV's (main 0x0203CEC8-0x0203DA08). DQV keeps BaseAction's flags here (the
// work flags, the call friend, a count per action) and its effect value
// functions, rewritten on the action's UseActionParam (DQV moved the effect
// values there: UseActionParam::setEffectValue); DQIV's checks are in
// DqvActionCheck.cpp.
#include "main/status/BaseAction.hpp"
#include "main/status/DqvActionCheck.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/dss/Random.hpp"


// (the definition order gives DQV's .bss order, one size sort)
status::BaseActionWorkParam status::BaseAction::workParam_;
int data_020df028;                              // DQV: 1 after a multi attack starts (DQIV's multiFlag_?)
int status::BaseAction::doubleFlag_;
int status::BaseAction::timeReverseFlag_;
int status::BaseAction::eventBattle_;           // DQV (DqvActionCheck.cpp reads it)
int status::BaseAction::callMonster_[4];        // DQV: [0] the called friend's group, [1] the monster
short data_020df03c[500];                       // DQV: a count per action

THUMB void unkfunc_dqv_0203cec8()
{
    status::BaseAction::workParam_.value_ = 0;
    unkfunc_dqv_0203cfd4();
}

THUMB void status::BaseAction::setBreakPrayRing(int flag)
{
    if (flag) {
        status::BaseAction::workParam_.value_ |= 1;
    } else {
        status::BaseAction::workParam_.value_ &= ~1;
    }
}

THUMB bool status::BaseAction::isBreakPrayRing()
{
    return (status::BaseAction::workParam_.value_ & 1) != 0;
}

THUMB void status::HaveStatusInfo::setGlbMegazaruRing(bool flag)
{
    if (flag) {
        status::BaseAction::workParam_.value_ |= 2;
    } else {
        status::BaseAction::workParam_.value_ &= ~2;
    }
}

THUMB void unkfunc_dqv_0203cf30(int flag)
{
    if (flag) {
        status::BaseAction::workParam_.value_ |= 8;
    } else {
        status::BaseAction::workParam_.value_ &= ~8;
    }
}

THUMB int unkfunc_dqv_0203cf50(status::UseActionParam* param)
{
    if (status::BaseAction::workParam_.value_ & 8) {
        return 1;
    }
    return 0;
}

THUMB void status::BaseAction::setCallFriend(int flag, int group, int monster)
{
    if (flag) {
        status::BaseAction::workParam_.value_ |= 4;
    } else {
        status::BaseAction::workParam_.value_ &= ~4;
    }
    status::BaseAction::callMonster_[0] = group;
    status::BaseAction::callMonster_[1] = monster;
}

THUMB int status::BaseAction::isCallFriend()
{
    if (status::BaseAction::workParam_.value_ & 4) {
        return 1;
    }
    return 0;
}

THUMB int status::BaseAction::getCallFriendGroup()
{
    return status::BaseAction::callMonster_[0];
}

THUMB int status::BaseAction::getCallFriendMonster()
{
    return status::BaseAction::callMonster_[1];
}

THUMB void unkfunc_dqv_0203cfc4(int actionIndex)
{
    data_020df03c[actionIndex]++;
}

THUMB void unkfunc_dqv_0203cfd4()
{
    for (int i = 0; i < 500; i++) {
        data_020df03c[i] = 0;
    }
}

THUMB void unkfunc_dqv_0203cff0(status::UseActionParam* param)
{
    unkfunc_dqv_0203d008(param);
    unkfunc_dqv_0203d078(param);
    unkfunc_dqv_0203d864(param);
}

THUMB void unkfunc_dqv_0203d008(status::UseActionParam* param)
{
    status::CharacterStatus* target = param->getCurrentTarget();
    int action = param->actionIndex_;
    if (target == 0) {
        param->unk_dqv_b8 = 1000;
    } else {
        param->unk_dqv_b8 = target->haveStatusInfo_.actionDefence_.execAction(action);
    }
    param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * param->unk_dqv_b8 / 1000);
    param->unkfunc_dqv_02022904(param->unk_dqv_c4 * param->unk_dqv_b8 / 1000);
}

THUMB void unkfunc_dqv_0203d078(status::UseActionParam* param)
{
    if (param->getCurrentTarget() == 0) {
        return;
    }
}

THUMB void unkfunc_dqv_0203d088(status::UseActionParam* param, int ratio)
{
    param->unk_dqv_b8 = ratio * param->unk_dqv_b8 / 1000;
}

THUMB void unkfunc_dqv_0203d0a0(status::UseActionParam* param, int flag)
{
    unkfunc_dqv_0203d0d4(param);
    if (data_020df424 == 0) {
        if (flag) {
            data_020df424 = 1;
        }
        unkfunc_dqv_0203d10c(param);
        unkfunc_dqv_0203d144(param);
        setActionEffectValueException(param);
    }
}

THUMB void unkfunc_dqv_0203d0d4(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    if (status::unkfunc_dqv_020212e0(actor, param->actionIndex_) && actor->haveStatusInfo_.isMultiAttack()
        && param->currentTargetIndex_ == 1) {
        data_020df424 = 0;
    }
}

THUMB void unkfunc_dqv_0203d10c(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (actor != 0 && target != 0) {
        int value = status::getUsuallyAttackEffectValue(actor, target);
        param->setEffectValue(value, value, value);
    }
}

THUMB void unkfunc_dqv_0203d144(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    int action = param->actionIndex_;
    if (target == 0) {
        return;
    }
    int monster = status::UseAction::getEffectValueToMonster(action);
    int player = status::UseAction::getEffectValueToPlayer(action);
    if (monster + player == 0) {
        return;
    }
    param->unkfunc_dqv_020228ec(monster);
    param->unkfunc_dqv_02022904(player);
    if (target->characterType_ == PLAYER) {
        param->unk_dqv_bc = param->unk_dqv_c0;
    } else {
        param->unk_dqv_bc = param->unk_dqv_c4;
    }
    if (actor != 0 && target != 0) {
        param->unk_dqv_bc = status::getUsuallyAttackEffectValue(actor, target);
    }
}

THUMB void unkfunc_dqv_0203d1b4(status::UseActionParam* param, int ratio, int offset)
{
    param->unk_dqv_bc = ratio * param->unk_dqv_bc / 1000 + offset;
    param->unkfunc_dqv_020228ec(ratio * param->unk_dqv_c0 / 1000 + offset);
    param->unkfunc_dqv_02022904(ratio * param->unk_dqv_c4 / 1000 + offset);
}

THUMB void unkfunc_dqv_0203d208(status::UseActionParam* param)
{
    unkfunc_dqv_0203d218(param);
    unkfunc_dqv_0203d398(param);
}

// DQV: the actor's weapon against the target (its defence kinds 10 and 4,
// a zombie's and a dragon's bane)
THUMB void unkfunc_dqv_0203d218(status::UseActionParam* param)
{
    status::CharacterStatus* actor = param->actorCharacterStatus_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (!status::UseAction::func_0202206c(param->actionIndex_)) {
        return;
    }
    if ((actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x13) || actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x1A))
        && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        int ratio = target->haveStatusInfo_.actionDefence_.execAction(10);
        int value = param->unk_dqv_bc;
        value += value * ratio / 1000 / 2;
        param->setEffectValue(value, value, value);
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x2E) && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        int ratio = target->haveStatusInfo_.actionDefence_.execAction(4);
        int value = param->unk_dqv_bc;
        value += value * ratio / 1000 / 2;
        param->setEffectValue(value, value, value);
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x14) && target->haveBattleStatus_.zombi_
        && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * 3 / 2);
        param->unkfunc_dqv_02022904(param->unk_dqv_c4 * 3 / 2);
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x16) && target->haveBattleStatus_.dragon_
        && !actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        param->unkfunc_dqv_020228ec(param->unk_dqv_c0 * 3 / 2);
        param->unkfunc_dqv_02022904(param->unk_dqv_c4 * 3 / 2);
    }
}

// DQV: the target's equipment lowers (or raises) the damage of the action's
// element (UseAction::func_02021bb0)
THUMB void unkfunc_dqv_0203d398(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0) {
        return;
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x5D)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x64)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x65)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x67)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 0x10:
            unkfunc_dqv_0203d1b4(param, 1000, -25);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x68)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
            unkfunc_dqv_0203d1b4(param, 1000, -20);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x69)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x6C)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 3:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x6D)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 3:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -25);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x70)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -40);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x71)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 1:
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -20);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x72)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -30);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x73)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -30);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x75)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 3:
        case 4:
            unkfunc_dqv_0203d1b4(param, 1000, 20);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x7A)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -4);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x7B)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 0x10:
            unkfunc_dqv_0203d1b4(param, 1000, -7);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x7C)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x7D)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x7F)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 3:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x81)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x82)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 0x10:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x83)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -15);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x84)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0x10:
        case 0x11:
            unkfunc_dqv_0203d1b4(param, 1000, -20);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x9E)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 2:
        case 3:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x9F)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 0:
        case 1:
        case 4:
            unkfunc_dqv_0203d1b4(param, 1000, -10);
            break;
        }
    }
}

// DQV: the target's equipment that may block the action's element outright
THUMB void unkfunc_dqv_0203d864(status::UseActionParam* param)
{
    int action = param->actionIndex_;
    status::CharacterStatus* target = param->getCurrentTarget();
    if (target == 0) {
        return;
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x6D) && status::UseAction::func_02021bb0(action) == 6) {
        unkfunc_dqv_0203d088(param, dssrand::rand(2) * 1000);
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x85)) {
        int blocked = 0;
        switch (status::UseAction::func_02021bb0(action)) {
        case 6:
        case 9:
        case 10:
        case 11:
        case 0x1F:
            blocked = 1;
            break;
        }
        if (blocked) {
            if (dssrand::rand(2) == 0) {
                unkfunc_dqv_0203d088(param, 1000);
            } else {
                unkfunc_dqv_0203d088(param, 0);
            }
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x95)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 6:
        case 10:
        case 11:
        case 12:
        case 0x1F:
            if (dssrand::rand(2) == 0) {
                unkfunc_dqv_0203d088(param, 1000);
            } else {
                unkfunc_dqv_0203d088(param, 0);
            }
            break;
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x98) && status::UseAction::func_02021bb0(action) == 7) {
        unkfunc_dqv_0203d088(param, 0);
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x9D)) {
        switch (status::UseAction::func_02021bb0(action)) {
        case 6:
        case 10:
        case 11:
        case 12:
        case 0x1F:
            if (dssrand::rand(4) == 0) {
                unkfunc_dqv_0203d088(param, 1000);
                return;
            }
            unkfunc_dqv_0203d088(param, 0);
            break;
        }
    }
}

