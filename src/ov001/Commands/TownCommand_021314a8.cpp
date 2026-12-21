// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (the town
// characters' commands), changed to DQV's. One of DQV's town script command files:
// the commands on the script's own character (getPlacementCtrlId): its moves, turns,
// jumps, fades, marks, animations and collision, and the command objects that wait
// for them. The whole file is Thumb (the commands' inline virtuals too).
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/Random.hpp"
#include "main/script/ScriptBaseCommand.hpp"

THUMB int cmd_is_talked_at_shop(int* param)
{
    int index = getPlacementCtrlId();
    if (param[0] == 1) {
        if (TownCharacterManager::getSingleton()->character_[index]->getCounterTalk() == 1 &&
            TownCharacterManager::getSingleton()->isTalked(index) == 1) {
            return 1;
        }
    } else {
        if (TownCharacterManager::getSingleton()->character_[index]->getCounterTalk() == 0 &&
            TownCharacterManager::getSingleton()->isTalked(index) == 1) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_character_not_change_direction(int* param)
{
    int index = getPlacementCtrlId();
    int lock = param[0];
    TownCharacterManager::getSingleton()->setLockRot(index, lock);
    return 1;
}

THUMB int cmd_character_swing_round(int* param)
{
    int index = getPlacementCtrlId();
    int value = param[0];
    TownCharacterManager::getSingleton()->setSwingRound(index, value);
    return 1;
}

THUMB int cmd_character_action_stepping(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setWriggleCharacter(index, 0);
    TownCharacterManager::getSingleton()->setAnimation(index, 1);
    return 1;
}

THUMB int cmd_character_action_still(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setWriggleCharacter(index, 0);
    TownCharacterManager::getSingleton()->setAnimation(index, 0);
    return 1;
}

THUMB int cmd_character_action_wriggle(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setAnimation(index, 1);
    TownCharacterManager::getSingleton()->setWriggleCharacter(index, 1);
    return 1;
}

THUMB int cmd_character_action_sleep(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setSleepCharacter(index, param[0]);
    return 1;
}

THUMB int cmd_character_move_roam(int* param)
{
    int index = getPlacementCtrlId();
    TownCharaMoveParam move;
    move.counter_ = dssrand::rand(0x50);
    move.frame_ = 0;
    move.pos_[0].vx.value = param[0];
    move.pos_[0].vy.value = 0;
    move.pos_[0].vz.value = param[1];
    move.pos_[1].vx.value = param[2];
    move.pos_[1].vy.value = 0;
    move.pos_[1].vz.value = param[3];
    move.speed_.value = param[4];
    move.speed_ *= defaultSpeed;
    TownCharacterBase** chara = TownCharacterManager::getSingleton()->character_;
    chara[index]->moveType_ = MOVE_TYPE_AREA;
    TownCharacterBase* c = chara[index];
    c->moveData_.vector[0] = move.pos_[0];
    c->moveData_.vector[1] = move.pos_[1];
    c->moveData_.vector[2] = move.pos_[2];
    c->moveData_.vector[3] = move.pos_[3];
    c->moveData_.speed = move.speed_;
    c->moveData_.frame = move.frame_;
    c->moveData_.counter = move.counter_;
    return 1;
}

THUMB int cmd_set_character_position(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    TownCharacterManager::getSingleton()->setPosition(index, pos);
    return 1;
}

// DQV: eight directions (4-7 the diagonals)
THUMB int cmd_set_character_direction(int* param)
{
    int index = getPlacementCtrlId();
    short rot;
    int dir = param[0];
    switch (dir) {
    case 0:
    case 1:
    case 2:
    case 3:
        rot = dir << 14;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        rot = ((dir - 4) << 14) + 0x2000;
        break;
    }
    TownCharacterManager::getSingleton()->setRotate(index, rot);
    return 1;
}

// DQV: the character's own event lock off, stepping if asked
THUMB int cmd_dqv_021316f4(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[index]->setPersonalEventLock(0);
    if (param[0] == 1) {
        TownCharacterManager::getSingleton()->setAnimation(index, 1);
    }
    return 1;
}

THUMB int cmd_character_action_near(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setNearCharacter(index, param[0]);
    return 1;
}

THUMB int cmd_set_character_collision(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setCollFlag(index, param[0]);
    return 1;
}

THUMB int cmd_chara_shadow(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setShadow(index, param[0]);
    return 1;
}

THUMB int cmd_chara_alpha(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setAlpha(index, param[0]);
    return 1;
}

THUMB int cmd_character_action_display(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setDisplay(index, param[0]);
    return 1;
}

THUMB int cmd_character_set_coll_stage(int* param)
{
    int index = getPlacementCtrlId();
    signed char flag = 0;
    if (param[0] == 1) {
        flag |= 2;
    }
    if (param[1] == 1) {
        flag |= 1;
    }
    if (param[2] == 1) {
        flag |= 4;
    }
    TownCharacterManager::getSingleton()->character_[index]->stageColl_ = flag;
    return 1;
}

THUMB int cmd_character_move_passive(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[index]->setMovePassive();
    return 1;
}

THUMB int cmd_character_move_reverse(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[index]->setMoveReverse();
    return 1;
}

THUMB int cmd_character_move_random(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[index]->setMoveRandom();
    return 1;
}

THUMB int cmd_character_action_pursue(int* param)
{
    TownCharaMoveParam move;
    int index = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[index]->moveType_ != MOVE_TYPE_PURSUE) {
        TownCharacterManager::getSingleton()->setCollFlag(index, 0);
        index = getPlacementCtrlId();
        move.speed_.value = param[0];
        move.speed_ *= defaultSpeed;
        move.counter_ = 0;
        move.frame_ = 0;
        TownCharacterBase** chara = TownCharacterManager::getSingleton()->character_;
        chara[index]->moveType_ = MOVE_TYPE_PURSUE;
        TownCharacterBase* c = chara[index];
        c->moveData_.vector[0] = move.pos_[0];
        c->moveData_.vector[1] = move.pos_[1];
        c->moveData_.vector[2] = move.pos_[2];
        c->moveData_.vector[3] = move.pos_[3];
        c->moveData_.speed = move.speed_;
        c->moveData_.frame = move.frame_;
        c->moveData_.counter = move.counter_;
    }
    return 1;
}

THUMB int cmd_character_pose_change(int* param)
{
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPosing(index, param[0]);
    return 1;
}

THUMB int cmd_is_character_direction(int* param)
{
    int index = getPlacementCtrlId();
    short dir = TownCharacterManager::getSingleton()->getDirection(index);
    return cmn::CommonCalculate::directionCheckByScriptParam(param[0], dir);
}

THUMB int cmd_is_character_front(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32Vector3 playerPos = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 charaPos = TownCharacterManager::getSingleton()->getPosition(index);
    dss::Fix32Vector3 front;
    TownActionCalculate::getDirByIdx((short)TownCharacterManager::getSingleton()->getDirection(index), front);
    // DQV: the other way round (1: behind)
    if (front * (playerPos - charaPos) >= dss::Fix32(0L)) {
        if (param[0] == 0) {
            return 1;
        }
    } else {
        if (param[0] == 1) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_is_trigger_distance(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32Vector3 playerPos = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 charaPos = TownCharacterManager::getSingleton()->getPosition(index);
    dss::Fix32 distance;
    distance.value = param[0];
    distance *= distance;
    if (TownSystem::getSingleton()->eventCount_.unk04_ == 1) {
        dss::Fix32 length = playerPos.lengthsq(charaPos);
        if (length <= distance) {
            TownSystem::getSingleton()->eventCount_.unk04_ = 0;
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_copy_party_chara(int* param)
{
    dss::Fix32Vector3 pos;
    int index = getPlacementCtrlId();
    int value;
    short dir;
    if (TownPlayerManager::getSingleton()->getPlayerCopyInfo(param[0], pos, dir, value) == 1) {
        TownCharacterManager::getSingleton()->setCopyPlayerChara(index, pos, dir, value);
    }
    return 1;
}

// DQV: the map object the character stands for
THUMB int cmd_dqv_02131ae4(int* param)
{
    int index = getPlacementCtrlId();
    int uid = param[0];
    TownCharacterManager::getSingleton()->setMapUid(index, uid);
    return 1;
}

THUMB int cmd_chara_voice(int* param)
{
    int index = getPlacementCtrlId();
    int voice;
    switch (param[0]) {
    case 0:
        voice = 0x30;
        break;
    case 1:
        voice = 0x31;
        break;
    case 2:
        voice = 0x32;
        break;
    case 3:
        voice = 0x33;
        break;
    case 4:
        voice = 0x39;
        break;
    default:
        voice = 0x32;
        break;
    }
    TownCharacterManager::getSingleton()->character_[index]->setVoice(voice);
    return 1;
}

THUMB int cmd_character_anim(int* param)
{
    int index = getPlacementCtrlId();
    int anim = param[0];
    if (anim == 0) {
        anim = -1;
    }
    TownCharacterManager::getSingleton()->setCharaAnim(index, anim);
    return 1;
}

// DQV: a motion, looped unless the second word is set
THUMB int cmd_dqv_02131b80(int* param)
{
    int index = getPlacementCtrlId();
    int loop;
    if (param[1] == 0) {
        loop = 1;
    } else {
        loop = 0;
    }
    int motion = param[0];
    TownCharacterManager::getSingleton()->setMotion(index, motion, loop);
    return 1;
}

// DQV: the character's scale
THUMB int cmd_dqv_02131bb4(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32 scale;
    scale.value = param[0];
    TownCharacterManager::getSingleton()->setScale(index, scale);
    return 1;
}

THUMB int cmd_dqv_02131bf4(int* param)
{
    int index = getPlacementCtrlId();
    int flag = param[0];
    TownCharacterManager::getSingleton()->setBoxTestOff(index, flag);
    return 1;
}

THUMB void __cmd_character_move_to::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_TO* param = (PARAM_CHARACTER_MOVE_TO*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    scriptData.node[1].vx.value = param->endX;
    scriptData.node[1].vy.value = param->endY;
    scriptData.node[1].vz.value = param->endZ;
    if (param->relative == 1) {
        scriptData.node[1] += scriptData.node[0];
    }
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
}

THUMB void __cmd_character_move_to::execute()
{
}

THUMB int __cmd_character_move_to::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move_to g_cmd_character_move_to;

THUMB void __cmd_character_move2_to::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE2_TO* param = (PARAM_CHARACTER_MOVE2_TO*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    scriptData.node[1].vx.value = param->endX;
    scriptData.node[1].vy.value = param->endY;
    scriptData.node[1].vz.value = param->endZ;
    if (param->relative == 1) {
        scriptData.node[1] += scriptData.node[0];
    }
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    dss::Fix32 len = ((scriptData.node[1] - scriptData.node[0])).length();
    scriptData.frame = len.value / (param->rate * defaultSpeed.value / 0x1000);
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
}

THUMB void __cmd_character_move2_to::execute()
{
}

THUMB int __cmd_character_move2_to::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move2_to g_cmd_character_move2_to;

THUMB void __cmd_character_wait::initialize(char* scriptParam)
{
    PARAM_CHARACTER_WAIT* param = (PARAM_CHARACTER_WAIT*)scriptParam;
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
}

THUMB void __cmd_character_wait::execute()
{
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[ctrl]->execWait();
}

THUMB int __cmd_character_wait::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_wait g_cmd_character_wait;

THUMB void __cmd_character_action_tremble::initialize(char* scriptParam)
{
    PARAM_CHARACTER_ACTION_TREMBLE* param = (PARAM_CHARACTER_ACTION_TREMBLE*)scriptParam;
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    scriptData.num[0] = param->dir;
    scriptData.num[1] = param->mode;
    scriptData.num[2] = param->sycle;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[ctrl]->setScriptData(scriptData);
}

THUMB void __cmd_character_action_tremble::execute()
{
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[ctrl]->execTremble();
}

THUMB int __cmd_character_action_tremble::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd()) {
        return true;
    }
    return false;
}

__cmd_character_action_tremble g_cmd_character_action_tremble;

THUMB void __cmd_character_action_jump::initialize(char* scriptParam)
{
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos(TownCharacterManager::getSingleton()->getPosition(ctrl));
    TownCharacterManager::getSingleton()->setJumpMove(ctrl, pos, 0x10);
}

THUMB int __cmd_character_action_jump::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd();
}

__cmd_character_action_jump g_cmd_character_action_jump;

THUMB void __cmd_character_action_gaze::initialize(char* scriptParam)
{
    PARAM_CHARACTER_ACTION_GAZE* param = (PARAM_CHARACTER_ACTION_GAZE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 vec = (TownPlayerManager::getSingleton()->getPosition() - TownCharacterManager::getSingleton()->getPosition(ctrl));
    short idx = TownCharacterManager::getSingleton()->getDirection(ctrl);
    TownActionCalculate::getIdxByVec(idx, vec);
    TownCharacterManager::getSingleton()->setSimpleRot(ctrl, idx, param->frame, 0);
}

THUMB int __cmd_character_action_gaze::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isRotEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_action_gaze g_cmd_character_action_gaze;

THUMB void __cmd_fadein_character::initialize(char* scriptParam)
{
    PARAM_FADEIN_CHARACTER* param = (PARAM_FADEIN_CHARACTER*)scriptParam;
    int type;
    int ctrl = getPlacementCtrlId();
    switch (param->pattern) {
    case 0:
        type = 2;
        break;
    case 1:
        type = 3;
        break;
    }
    TownCharacterManager::getSingleton()->setFadeType(ctrl, type, param->frame);
}

THUMB int __cmd_fadein_character::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isEndFade();
}

__cmd_fadein_character g_cmd_fadein_character;

THUMB void __cmd_fadeout_character::initialize(char* scriptParam)
{
    PARAM_FADEIN_CHARACTER* param = (PARAM_FADEIN_CHARACTER*)scriptParam;
    int type;
    int ctrl = getPlacementCtrlId();
    switch (param->pattern) {
    case 0:
        type = 4;
        break;
    case 1:
        type = 5;
        break;
    }
    TownCharacterManager::getSingleton()->setFadeType(ctrl, type, param->frame);
}

THUMB int __cmd_fadeout_character::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isEndFade();
}

__cmd_fadeout_character g_cmd_fadeout_character;

THUMB void __cmd_character_effect_mark::initialize(char* scriptParam)
{
    PARAM_CHARACTER_EFFECT_MARK* param = (PARAM_CHARACTER_EFFECT_MARK*)scriptParam;
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.num[0] = param->mark;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
}

THUMB void __cmd_character_effect_mark::execute()
{
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->character_[ctrl]->execRiseup();
}

THUMB int __cmd_character_effect_mark::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_effect_mark g_cmd_character_effect_mark;

THUMB void __cmd_set_chara_rot::initialize(char* scriptParam)
{
    PARAM_SET_CHARA_ROT* param = (PARAM_SET_CHARA_ROT*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32 degree;
    degree.value = param->degree;
    TownCharacterManager::getSingleton()->setRotFrame(ctrl, param->frame, degreeToAngle(degree), param->rotFlag, param->endFlag);
}

THUMB int __cmd_set_chara_rot::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isRotFrameEnd();
}

__cmd_set_chara_rot g_cmd_set_chara_rot;

THUMB void __cmd_character_action_turn::initialize(char* scriptParam)
{
    PARAM_CHARACTER_ACTION_TURN* param = (PARAM_CHARACTER_ACTION_TURN*)scriptParam;
    int ctrl = getPlacementCtrlId();
    short idx = TownActionCalculate::getIdxByParam(param->direction);
    TownCharacterManager::getSingleton()->setSimpleRot(ctrl, idx, param->frame, param->rot + 1);
}

THUMB int __cmd_character_action_turn::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isRotEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_action_turn g_cmd_character_action_turn;

THUMB void __cmd_character_normal_jump::initialize(char* scriptParam)
{
    PARAM_CHARACTER_NORMAL_JUMP* param = (PARAM_CHARACTER_NORMAL_JUMP*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos;
    pos.vx.value = param->endX;
    pos.vy.value = param->endY;
    pos.vz.value = param->endZ;
    TownCharacterManager::getSingleton()->setJumpMove(ctrl, pos, param->frame);
}

THUMB int __cmd_character_normal_jump::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd();
}

__cmd_character_normal_jump g_cmd_character_normal_jump;

THUMB void __cmd_chara_move_line_to_player::initialize(char* scriptParam)
{
    PARAM_CHARA_MOVE_LINE_TO_PLAYER* param = (PARAM_CHARA_MOVE_LINE_TO_PLAYER*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start(TownCharacterManager::getSingleton()->getPosition(ctrl));
    dss::Fix32Vector3 end = TownPlayerManager::getSingleton()->getPosition();
    end.vy = start.vy;
    dss::Fix32Vector3 vec = (end - start);
    if (param->line == 0) {
        if (vec.vx < dss::Fix32(0L)) {
            end.vx.value += param->offset;
        } else {
            end.vx.value -= param->offset;
        }
        end.vz = start.vz;
    } else {
        if (vec.vz < dss::Fix32(0L)) {
            end.vz.value += param->offset;
        } else {
            end.vz.value -= param->offset;
        }
        end.vx = start.vx;
    }
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = start;
    scriptData.node[1] = end;
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    scriptData.frame = ((scriptData.node[1] - scriptData.node[0])).length().value / (param->rate * defaultSpeed.value / 0x1000);
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
}

THUMB int __cmd_chara_move_line_to_player::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_chara_move_line_to_player g_cmd_chara_move_line_to_player;

THUMB void __cmd_character_move2_player::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE2_PLAYER* param = (PARAM_CHARACTER_MOVE2_PLAYER*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.num[0] = param->mode;
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    scriptData.node[1] = TownPlayerManager::getSingleton()->getPosition();
    unsigned char dir = param->direction;
    dss::Fix32Vector3 vec = TownActionCalculate::getParamVec(dir);
    dss::Fix32 rate;
    rate.value = param->adjust;
    scriptData.node[1] += vec * rate;
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    dss::Fix32 len = ((scriptData.node[1] - scriptData.node[0])).length();
    scriptData.frame = len.value / (param->rate * defaultSpeed.value / 0x1000);
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setMoveToParty();
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, 0);
}

THUMB void __cmd_character_move2_player::execute()
{
}

THUMB int __cmd_character_move2_player::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move2_player g_cmd_character_move2_player;

THUMB void __cmd_character_move_party::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_PARTY* param = (PARAM_CHARACTER_MOVE_PARTY*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.num[0] = param->mode;
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int drawCount = TownPlayerManager::getSingleton()->getPartyCount();
    scriptData.node[1] = TownPlayerManager::getSingleton()->party_.getMemberPosition(drawCount);
    scriptData.frame = param->frame;
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setMoveToParty();
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, 0);
}

THUMB void __cmd_character_move_party::execute()
{
}

THUMB int __cmd_character_move_party::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move_party g_cmd_character_move_party;

THUMB void __cmd_character_move2_party::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE2_PARTY* param = (PARAM_CHARACTER_MOVE2_PARTY*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int drawCount = TownPlayerManager::getSingleton()->getPartyCount();
    scriptData.node[1] = TownPlayerManager::getSingleton()->party_.getMemberPosition(drawCount);
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    dss::Fix32Vector3 vec = (scriptData.node[1] - scriptData.node[0]);
    dss::Fix32 speed;
    dss::Fix32 dv;
    speed.value = param->rate;
    speed *= defaultSpeed;
    dv = vec.length() / speed;
    scriptData.frame = dv.value / 0x1000;
    scriptData.num[0] = param->mode;
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setMoveToParty();
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, 0);
}

THUMB void __cmd_character_move2_party::execute()
{
}

THUMB int __cmd_character_move2_party::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move2_party g_cmd_character_move2_party;

THUMB void __cmd_character_move_player::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_PLAYER* param = (PARAM_CHARACTER_MOVE_PLAYER*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.num[0] = param->mode;
    scriptData.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    scriptData.node[1] = TownPlayerManager::getSingleton()->getPosition();
    unsigned char dir = param->direction;
    dss::Fix32Vector3 vec = TownActionCalculate::getParamVec(dir);
    dss::Fix32 rate;
    rate.value = param->adjust;
    scriptData.node[1] += vec * rate;
    scriptData.frame = param->frame;
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setMoveToParty();
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, 0);
}

THUMB void __cmd_character_move_player::execute()
{
}

THUMB int __cmd_character_move_player::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_move_player g_cmd_character_move_player;

THUMB void __cmd_character_rgb_anim2::initialize(char* scriptParam)
{
    PARAM_CHARACTER_RGB_ANIM2* param = (PARAM_CHARACTER_RGB_ANIM2*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setChangePaletteRate(ctrl, param->R, param->G, param->B, param->frame);
    endFlag_ = param->flag;
}

THUMB int __cmd_character_rgb_anim2::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (endFlag_ == 0) {
        return true;
    }
    return TownCharacterManager::getSingleton()->character_[ctrl]->isEndPalletRate();
}

__cmd_character_rgb_anim2 g_cmd_character_rgb_anim2;

THUMB void __cmd_charcter_3d_motion::initialize(char* scriptParam)
{
    PARAM_CHARCTER_3D_MOTION* param = (PARAM_CHARCTER_3D_MOTION*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setMotion(ctrl, param->motion, param->flag == 0);
}

THUMB int __cmd_charcter_3d_motion::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->character_[ctrl]->isMotion();
}

__cmd_charcter_3d_motion g_cmd_charcter_3d_motion;

// DQV: a character's line moves along one axis, as the player's
THUMB void __cmd_character_line_move::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE* param = (PARAM_PLAYER_LINE_MOVE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    scriptData.node[0] = start;
    scriptData.node[1] = target;
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
}

THUMB void __cmd_character_line_move::execute()
{
}

THUMB int __cmd_character_line_move::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_line_move g_cmd_character_line_move;

THUMB void __cmd_character_line_move2::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE2* param = (PARAM_PLAYER_LINE_MOVE2*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = start;
    scriptData.node[1] = target;
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    dss::Fix32 len = ((scriptData.node[1] - scriptData.node[0])).length();
    scriptData.frame = len.value / (param->rate * defaultSpeed.value / 0x1000);
    TownCharacterManager::getSingleton()->setScriptData(ctrl, scriptData);
    TownCharacterManager::getSingleton()->character_[ctrl]->setSimpleMove();
}

THUMB void __cmd_character_line_move2::execute()
{
}

THUMB int __cmd_character_line_move2::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->isScriptEnd() != 0) {
        return true;
    }
    return false;
}

__cmd_character_line_move2 g_cmd_character_line_move2;

THUMB void __cmd_dqv_02132978::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->unkVirtual_50(ctrl, param[0], param[1]);
}

THUMB int __cmd_dqv_02132978::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->character_[ctrl]->unkVirtual_54()) {
        return true;
    }
    return false;
}

__cmd_dqv_02132978 g_cmd_dqv_02132978;

// DQV: the character to one of the ten places kept with the stage flags, unless
// that place is cleared
THUMB int cmd_dqv_021329c0(int* param)
{
    int index = getPlacementCtrlId();
    int slot = param[0];
    if (data_020d4478.unk_dqv_168[slot] == 0) {
        TownCharacterManager::getSingleton()->setPosition(index, data_020d4478.unk_0f0[slot]);
    }
    return 1;
}

// DQV: the character's place kept in one of the ten
THUMB int cmd_dqv_021329f4(int* param)
{
    int index = getPlacementCtrlId();
    data_020d4478.unk_dqv_168[param[0]] = 0;
    data_020d4478.unk_0f0[param[0]] = TownCharacterManager::getSingleton()->getPosition(index);
    return 1;
}

// DQV: the character and another one talk to each other
THUMB int cmd_dqv_02132a30(int* param)
{
    int index = getPlacementCtrlId();
    int other = getPlacementCtrlId(param[0]);
    TownCharacterManager::getSingleton()->unkfunc_dqv_0213a0cc(index, param[1], other);
    TownCharacterManager::getSingleton()->unkfunc_dqv_0213a0cc(other, param[1], index);
    return 1;
}

THUMB int cmd_dqv_02132a70(int* param)
{
    int index = getPlacementCtrlId();
    int flag = param[0];
    TownCharacterManager::getSingleton()->unkfunc_dqv_0213a12c(index, flag);
    return 1;
}

// DQV: an extra collision box (x from, z from, x to, z to)
THUMB int cmd_dqv_02132a90(int* param)
{
    dss::Fix32 minX;
    dss::Fix32 maxX;
    dss::Fix32 minZ;
    dss::Fix32 maxZ;
    minX.value = param[0];
    maxX.value = param[2];
    minZ.value = param[1];
    maxZ.value = param[3];
    TownExtraCollManager::getSingleton()->addRect(minX, maxX, minZ, maxZ);
    return 1;
}
