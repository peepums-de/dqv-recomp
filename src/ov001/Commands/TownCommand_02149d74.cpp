// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (the player and
// party commands), changed to DQV's. One of DQV's town script command files: fourteen
// command objects (the player's moves, jumps and line moves, the wait, the script
// rotation, the rise-up, the party's order, formation and move to the leader, the raft
// ride, a member's jump) and the player commands the script switch in main calls
// (position, direction, animations, the party joining and leaving, the equipment put
// away, the collision bits). The whole file is Thumb (the commands' inline virtuals too).
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssMath.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/status/MemberStore.hpp"

// DQV: the kept members' records (src/main/status/DqvMemberStore.cpp)

THUMB int cmd_set_player_position(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    TownPlayerManager::getSingleton()->setPosition(pos);
    TownPlayerManager::getSingleton()->setPartyToFirst(pos);
    if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_IKADA) {
        TownPlayerManager::getSingleton()->player_.ikadaAction_.setIkadaPosition(pos);
    }
    return 1;
}

THUMB int cmd_set_player_direction(int* param)
{
    TownPlayerManager::getSingleton()->setDirection(param[0] << 14);
    return 1;
}

THUMB int cmd_player_action_stepping(int* param)
{
    TownPlayerManager::getSingleton()->partyDraw_.setWriggleCharacter(0);
    TownPlayerManager::getSingleton()->partyDraw_.setAnimation(1);
    return 1;
}

THUMB int cmd_player_action_still(int* param)
{
    TownPlayerManager::getSingleton()->partyDraw_.setWriggleCharacter(0);
    TownPlayerManager::getSingleton()->partyDraw_.setAnimation(0);
    return 1;
}

// DQV: the party's places kept (or not) for the map
THUMB int unkfunc_dqv_02149e24(int* param)
{
    g_cmnPartyInfo.unkfunc_dqv_020154fc(param[0], data_0209d6cc.mapNo_, 1);
    return 1;
}

// DQV: the hero's equipment remembered and the rest of his items thrown away (0), or the
// remembered equipment given back (1)
THUMB int unkfunc_dqv_02149e44(int* param)
{
    int i;
    int index = status::g_Party.getSortIndex(1);
    status::HaveItem* items = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveItem_;
    if (param[0] == 0) {
        data_020d4718.unk_08[0] = items->getEquipItem(0, 0);
        data_020d4718.unk_08[1] = items->getEquipItem(1, 0);
        data_020d4718.unk_08[2] = items->getEquipItem(2, 0);
        data_020d4718.unk_08[3] = items->getEquipItem(3, 0);
        data_020d4718.unk_08[4] = items->getEquipItem(4, 0);
        data_020d4718.unk_08[5] = items->getEquipItem(4, 1);
        data_020d4718.unk_08[6] = items->getEquipItem(4, 2);
        data_020d4718.unk_08[7] = items->getEquipItem(4, 3);
        data_020d4718.unk_08[8] = items->getEquipItem(4, 4);
        int count = items->getCount();
        for (i = 0; i < count; i++) {
            if (!items->isEquipment(i)) {
                status::g_Party.haveItemSack_.add(items->getItem(i));
            }
        }
        for (i = 0; i < count; i++) {
            status::g_Party.getPlayerStatus(index)->haveStatusInfo_.execThrow(0);
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (data_020d4718.unk_08[i] != 0) {
                items->add(data_020d4718.unk_08[i]);
                items->sort(items->getCount() - 1);
            }
        }
    }
    return 1;
}

THUMB int cmd_player_action_wriggle(int* param)
{
    TownPlayerManager::getSingleton()->partyDraw_.setAnimationOne(1);
    TownPlayerManager::getSingleton()->partyDraw_.setWriggleCharacter(1);
    return 1;
}

THUMB int cmd_set_player_sleep(int* param)
{
    TownPlayerManager::getSingleton()->setPlayerSleep(param[0]);
    return 1;
}

// DQV: a placed character joins the party (param: the placement, the player index or a
// kept member's kind above 16, the place in the walking party + 1 or 0)
THUMB int unkfunc_dqv_02149fa4(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int ctrl = getPlacementCtrlId(param[0]);
    int count = status::g_Party.getCarriageOutCount();
    int index = param[1];
    int place = param[2] - 1;
    if (index > 16) {
        index = getMemberStoreBase(index);
        setMemberStoreInUse(index, 1);
    }
    status::g_Party.add(index, 1);
    if (place != -1 && place < count) {
        int next = 0;
        int order[4] = {-1};
        for (int i = 0; i < 4; i++) {
            order[i] = -1;
        }
        order[place] = count;
        for (int i = 0; i < count + 1; i++) {
            if (order[i] != -1) {
                i++;
            }
            order[i] = next;
            next++;
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    }
    cmn::GameManager::getSingleton()->resetParty();
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f64(param[1]);
    TownPlayerManager::getSingleton()->resetParty();
    TownCharacterManager::getSingleton()->setDisplay(ctrl, 0);
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, 0);
    return 1;
}

// DQV: a member leaves the party, the placed character shown where the member stood
THUMB int unkfunc_dqv_0214a088(int* param)
{
    status::g_Party.setAllPlayerMode();
    int ctrl = getPlacementCtrlId(param[0]);
    int index;
    if (param[1] > 16) {
        index = getMemberStoreBase(param[1]);
        setMemberStoreInUse(index, 0);
    } else {
        index = status::g_Party.getSortIndex(param[1]);
    }
    if (index != -1) {
        int slot = index;
        if (param[1] == 8 || param[1] == 15) {
            status::g_Party.setDisplayMode();
            slot = status::g_Party.getSortIndex(param[1]);
        }
        if (g_Stage.isBashaEnter() && status::g_Party.basha_ != 0 && index >= 1) {
            slot += 2;
        }
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->party_.getMemberPosition(slot);
        TownCharacterManager::getSingleton()->setDisplay(ctrl, 1);
        TownCharacterManager::getSingleton()->setCollFlag(ctrl, 1);
        TownCharacterManager::getSingleton()->setPosition(ctrl, pos);
        status::g_Party.setAllPlayerMode();
        status::g_Party.del(index);
        cmn::GameManager::getSingleton()->resetParty();
    }
    return 1;
}

THUMB int cmd_player_action_not_change_direction(int* param)
{
    int lock = param[0];
    TownPlayerManager::getSingleton()->setLockRot(lock);
    return 1;
}

THUMB int cmd_player_set_coll(int* param)
{
    int flag = 0;
    if (param[0] == 1) {
        flag |= 2;
    }
    if (param[1] == 1) {
        flag |= 1;
    }
    TownPlayerManager::getSingleton()->scriptColl_ |= flag;
    return 1;
}

THUMB int cmd_set_party_mark(int* param)
{
    TownPlayerManager::getSingleton()->rizeupSetParty(param[0], param[1]);
    return 1;
}

// DQV: the wagon and the carriage placed
THUMB int unkfunc_dqv_0214a1c4(int* param)
{
    TownPlayerManager::getSingleton()->setVanAndBasha();
    return 1;
}

THUMB int cmd_is_player_direction(int* param)
{
    return cmn::CommonCalculate::directionCheckByScriptParam(param[0], TownPlayerManager::getSingleton()->getDirection());
}

THUMB void __cmd_player_move_to::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE_TO* param = (PARAM_PLAYER_MOVE_TO*)scriptParam;
    dss::Fix32Vector3 endPos;
    dss::Fix32Vector3 playerPos = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 startPos(playerPos);
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    if (param->absFlag == 1) {
        endPos += playerPos;
    }
    TownPlayerManager::getSingleton()->setSimpleMove(startPos, endPos, param->frame);
}

THUMB int __cmd_player_move_to::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_move_to g_cmd_player_move_to;

THUMB void __cmd_player_move2_to::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE2_TO* param = (PARAM_PLAYER_MOVE2_TO*)scriptParam;
    dss::Fix32Vector3 startPos;
    dss::Fix32Vector3 endPos;
    dss::Fix32Vector3 playerPos = TownPlayerManager::getSingleton()->getPosition();
    startPos = playerPos;
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    if (param->absFlag == 1) {
        endPos += playerPos;
    }
    dss::Fix32 rate;
    rate.value = param->rate;
    TownPlayerManager::getSingleton()->setSpeedMove(startPos, endPos, rate);
}

THUMB int __cmd_player_move2_to::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_move2_to g_cmd_player_move2_to;

// DQV: the angle is given in degrees
THUMB void __cmd_player_rot::initialize(char* scriptParam)
{
    PARAM_PLAYER_ROT* param = (PARAM_PLAYER_ROT*)scriptParam;
    dss::Fix32 degree;
    degree.value = param->degree;
    TownPlayerManager::getSingleton()->setScriptRot(param->frame, degreeToAngle(degree), param->rotFlag);
    endFlag_ = param->endFlag;
}

THUMB int __cmd_player_rot::isEnd()
{
    if (endFlag_ == 0) {
        if (TownPlayerManager::getSingleton()->scriptRotFlag_ == 0) {
            return true;
        }
        return false;
    }
    return true;
}

__cmd_player_rot g_cmd_player_rot;

// DQV: the rise-up (an icon over the player), waited for
THUMB void __cmd_dqv_0214a378::initialize(char* scriptParam)
{
    PARAM_RIZEUP_SET* param = (PARAM_RIZEUP_SET*)scriptParam;
    TownPlayerManager::getSingleton()->rizeupSet(param->icon);
}

THUMB int __cmd_dqv_0214a378::isEnd()
{
    return TownPlayerManager::getSingleton()->rizeupEnd();
}

__cmd_dqv_0214a378 g_cmd_dqv_0214a378;

THUMB void __cmd_player_move_jump::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE_JUMP* param = (PARAM_PLAYER_MOVE_JUMP*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->endX, param->endY, param->endZ);
    TownPlayerManager::getSingleton()->setJumpMove(pos, param->frame);
}

THUMB int __cmd_player_move_jump::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_move_jump g_cmd_player_move_jump;

THUMB void __cmd_player_move2_jump::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE2_JUMP* param = (PARAM_PLAYER_MOVE2_JUMP*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->endX, param->endY, param->endZ);
    dss::Fix32Vector3 start = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32 rate;
    rate.value = param->rate;
    dss::Fix32 speed = defaultSpeed * rate;
    int frame = cmn::CommonCalculate::getFrameByVector(start, pos, speed);
    TownPlayerManager::getSingleton()->setJumpMove(pos, frame);
}

THUMB int __cmd_player_move2_jump::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_move2_jump g_cmd_player_move2_jump;

THUMB void __cmd_player_line_move::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE* param = (PARAM_PLAYER_LINE_MOVE*)scriptParam;
    dss::Fix32Vector3 start = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    TownPlayerManager::getSingleton()->setSimpleMove(start, target, param->frame);
}

THUMB void __cmd_player_line_move::execute()
{
}

THUMB int __cmd_player_line_move::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_line_move g_cmd_player_line_move;

THUMB void __cmd_player_line_move2::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE2* param = (PARAM_PLAYER_LINE_MOVE2*)scriptParam;
    dss::Fix32Vector3 start = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    dss::Fix32 speed;
    speed.value = param->rate;
    TownPlayerManager::getSingleton()->setSpeedMove(start, target, speed);
}

THUMB void __cmd_player_line_move2::execute()
{
}

THUMB int __cmd_player_line_move2::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_player_line_move2 g_cmd_player_line_move2;

THUMB void __cmd_player_wait::initialize(char* scriptParam)
{
    PARAM_PLAYER_WAIT* param = (PARAM_PLAYER_WAIT*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
}

THUMB void __cmd_player_wait::execute()
{
    count_++;
}

THUMB int __cmd_player_wait::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_player_wait g_cmd_player_wait;

// DQV: the member asked leads, the others keep their order; nothing when it leads already
THUMB void __cmd_set_party_order::initialize(char* scriptParam)
{
    PARAM_SET_PARTY_ORDER* param = (PARAM_SET_PARTY_ORDER*)scriptParam;
    status::g_Party.unkfunc_dqv_0200c004();
    int order[4] = {-1};
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int count = status::g_Party.getCarriageOutCount();
    order[0] = status::g_Party.getSortIndex(param->order1);
    status::g_Party.setMemberShiftMode();
    int next = 1;
    for (int i = 0; i < count; i++) {
        if (i != order[0]) {
            order[next] = i;
            next++;
        }
    }
    change_ = 0;
    if (order[0] != 0) {
        change_ = 1;
    }
    if (change_ != 0) {
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
        cmn::GameManager::getSingleton()->resetParty();
        TownPlayerManager::getSingleton()->unkVirtual_1c();
        TownPlayerManager::getSingleton()->party_.setMoveToFirstHalfSpeed(SPEED_TYPE1);
    }
}

THUMB int __cmd_set_party_order::isEnd()
{
    if (change_ != 0) {
        if (TownPlayerManager::getSingleton()->unkVirtual_20() == 0) {
            return true;
        }
        return false;
    }
    return true;
}

__cmd_set_party_order g_cmd_set_party_order;

// DQV: the party walks to the leader, waited for
THUMB void __cmd_dqv_0214a644::initialize(char* scriptParam)
{
    TownPlayerManager::getSingleton()->unkVirtual_1c();
}

THUMB int __cmd_dqv_0214a644::isEnd()
{
    if (TownPlayerManager::getSingleton()->unkVirtual_20() == 0) {
        return true;
    }
    return false;
}

__cmd_dqv_0214a644 g_cmd_dqv_0214a644;

THUMB void __cmd_party_move2_formation::initialize(char* scriptParam)
{
    PARAM_PARTY_MOVE2_FORMATION* param = (PARAM_PARTY_MOVE2_FORMATION*)scriptParam;
    dss::Fix32 speed;
    speed.value = param->rate;
    speed *= defaultSpeed;
    TownPlayerManager::getSingleton()->setFormation(param->frmDir, param->charaDir, speed);
}

THUMB void __cmd_party_move2_formation::execute()
{
}

THUMB int __cmd_party_move2_formation::isEnd()
{
    if (TownPlayerManager::getSingleton()->party_.isFormationEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_party_move2_formation g_cmd_party_move2_formation;

// DQV: the party gets on the raft (0) or off it at a position (1), waited for
THUMB void __cmd_dqv_0214a6c8::initialize(char* scriptParam)
{
    PARAM_IKADA_RIDE* param = (PARAM_IKADA_RIDE*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    switch (param->mode) {
    case 0:
        TownPlayerManager::getSingleton()->player_.ikadaAction_.unk_dqv_30 = 1;
        TownPlayerManager::getSingleton()->unk_3ef8 = 1;
        break;
    case 1:
        TownPlayerManager::getSingleton()->player_.ikadaAction_.unk_dqv_30 = 2;
        TownPlayerManager::getSingleton()->player_.ikadaAction_.unk_dqv_20 = pos;
        TownPlayerManager::getSingleton()->unk_3ef8 = 1;
        break;
    }
}

THUMB void __cmd_dqv_0214a6c8::execute()
{
}

THUMB int __cmd_dqv_0214a6c8::isEnd()
{
    if (TownPlayerManager::getSingleton()->player_.ikadaAction_.unk_dqv_30 == 0) {
        return true;
    }
    return false;
}

__cmd_dqv_0214a6c8 g_cmd_dqv_0214a6c8;

// DQV: the party's script collision bit 4 set (1) or cleared
THUMB int unkfunc_dqv_0214a758(int* param)
{
    if (param[0] == 1) {
        TownPlayerManager::getSingleton()->scriptColl_ |= 4;
    } else {
        TownPlayerManager::getSingleton()->scriptColl_ &= ~4;
    }
    return 1;
}

// DQV: the player follows a map object (uid) at an offset (script type 8)
THUMB int unkfunc_dqv_0214a788(int* param)
{
    dss::Fix32Vector3 offset;
    offset.vx.value = param[1];
    offset.vy.value = param[2];
    offset.vz.value = param[3];
    TownPlayerManager::getSingleton()->setMapUidMove(param[4], param[0], offset);
    return 1;
}

// DQV: a member (by player index) jumps where it stands, waited for
THUMB void __cmd_dqv_0214a7b4::initialize(char* scriptParam)
{
    PARAM_MEMBER_JUMP* param = (PARAM_MEMBER_JUMP*)scriptParam;
    int index = status::g_Party.getSortIndex(param->playerIndex);
    if (index != -1) {
        TownPlayerManager::getSingleton()->party_.jumpInPlace(index);
    }
}

THUMB void __cmd_dqv_0214a7b4::execute()
{
}

THUMB int __cmd_dqv_0214a7b4::isEnd()
{
    if (TownPlayerManager::getSingleton()->party_.s_moveType == 3) {
        return false;
    }
    return true;
}

__cmd_dqv_0214a7b4 g_cmd_dqv_0214a7b4;
