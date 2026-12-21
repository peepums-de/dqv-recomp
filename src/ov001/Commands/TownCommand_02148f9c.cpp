// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (the map, furniture and
// camera commands), changed to DQV's. One of DQV's town script command files: ten command
// objects (map animation, furniture move/rotate, group move/rotate, furniture open, the
// darkness mask closing on a point and its holes growing, the sliding map objects) and
// the map commands the script switch in main calls (collision, event doors, floor
// objects, furniture, textures, the camera lock, the rails, the surfaces and the raft).
// The whole file is Thumb (the commands' inline virtuals too).
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownExtraMapObjManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/dss/DssMath.hpp"
#include <nitro/fx/fx_atan.h>

THUMB int cmd_map_animation_a(int* param)
{
    TownStageManager::getSingleton()->setObjectDraw(param[0], param[1], 1);
    return 1;
}

THUMB int cmd_set_map_collision(int* param)
{
    if (param[1] == 1) {
        TownStageManager::getSingleton()->setCollision(param[0], 0);
        TownStageManager::getSingleton()->setCollisionObject(param[0]);
    } else {
        TownStageManager::getSingleton()->setCollision(param[0], 1);
        TownStageManager::getSingleton()->collEraseMapUid(param[0]);
    }
    return 1;
}

// DQV: an event door: its uid and how it opens (1, 4-8: a message says why it stays shut)
THUMB int unkfunc_dqv_02148ff8(int* param)
{
    int message = 0;
    TownDoorAction::DOOR_OPEN_TYPE type;
    switch (param[1]) {
    case 1:
    case 4:
        message = 0xc45b2;
        type = TownDoorAction::DOOR_NOT_OPEN_EVENT;
        break;
    case 5:
        message = 0xc45b4;
        type = TownDoorAction::DOOR_NOT_OPEN_EVENT;
        break;
    case 6:
        message = 0xc45e0;
        type = TownDoorAction::DOOR_NOT_OPEN_EVENT;
        break;
    case 7:
        message = 0xc45e2;
        type = TownDoorAction::DOOR_NOT_OPEN_EVENT;
        break;
    case 8:
        message = 0xc45e4;
        type = TownDoorAction::DOOR_NOT_OPEN_EVENT;
        break;
    case 2:
        type = TownDoorAction::DOOR_OPEN_EVENT;
        break;
    case 3:
        type = TownDoorAction::DOOR_LOCK;
        break;
    default:
        type = TownDoorAction::DOOR_OPEN_KEY;
        break;
    }
    if (message != 0) {
        TownPlayerManager::getSingleton()->player_.doorAction_.eventMessage_ = message;
    }
    TownPlayerManager::getSingleton()->player_.doorAction_.setEventDoor(param[0], type);
    return 1;
}

THUMB int cmd_set_floor_map_object(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    TownExtraMapObjManager::getSingleton()->setData(param[0], pos);
    return 1;
}

THUMB int cmd_furniture_move_request(int* param)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 base;
    base = TownStageManager::getSingleton()->getMapUidPos(param[0]);
    pos.vx.value = param[1] + base.vx.value;
    pos.vy.value = param[2] + base.vy.value;
    pos.vz.value = param[3] + base.vz.value;
    if (param[4] == 0) {
        param[4] = 0x1000;
    }
    int frame = ((base - pos)).length().value / ((param[4] * defaultSpeed.value) / 4096);
    TownFurnitureControlManager::getSingleton()->setFurnitureMove(param[0], frame, pos);
    return 1;
}

// DQV: is the coffer (map uid) opened (param[1] 1) or still shut (0)
THUMB int unkfunc_dqv_02149158(int* param)
{
    int open;
    switch (TownFurnitureManager::getSingleton()->checkCoffer(param[0])) {
    case 0:
    case 1:
    case 2:
        open = 1;
        break;
    case 3:
    case 4:
    case 5:
        open = 0;
        break;
    }
    if (open == param[1]) {
        return 1;
    }
    return 0;
}

THUMB int cmd_set_furniture_position(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    TownStageManager::getSingleton()->setMapUidPosFX32(param[3], pos);
    return 1;
}

THUMB int cmd_furniture_fadeout(int* param)
{
    TownFurnitureControlManager::getSingleton()->setFurnitureFade(param[0], param[1], param[2], param[3]);
    return 1;
}

THUMB int cmd_set_map_texture(int* param)
{
    switch (param[0]) {
    case 0:
        DqvTownUnk02152b9c::getSingleton()->setEffect((TownMapEffect::EFFECT_TYPE)0);
        break;
    case 1:
        DqvTownUnk02152b9c::getSingleton()->setEffect((TownMapEffect::EFFECT_TYPE)1);
        break;
    }
    return 1;
}

THUMB int cmd_map_texture(int* param)
{
    int enable = param[0];
    DqvTownUnk02152b9c::getSingleton()->mapEffect_.m_enable = enable;
    return 1;
}

// DQV: the camera lock
THUMB int unkfunc_dqv_02149220(int* param)
{
    TownCamera::getSingleton()->setCameraLock(param[0]);
    return 1;
}

THUMB void __cmd_map_animation_b::initialize(char* scriptParam)
{
    PARAM_MAP_ANIMATION_B* param = (PARAM_MAP_ANIMATION_B*)scriptParam;
    TownStageManager::getSingleton()->setObjectDraw(param->target, param->anim, 1);
    objNo_ = param->target;
}

THUMB int __cmd_map_animation_b::isEnd()
{
    if (TownStageManager::getSingleton()->isCommonAnimationEnd(objNo_)) {
        return true;
    }
    return false;
}

THUMB void __cmd_furniture_move::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE* param = (PARAM_FURNITURE_MOVE*)scriptParam;
    dss::Fix32Vector3 end;
    dss::Fix32Vector3 start;
    start = TownStageManager::getSingleton()->getMapUidPos(param->target);
    end.vx.value = param->endX + start.vx.value;
    end.vy.value = param->endY + start.vy.value;
    end.vz.value = param->endZ + start.vz.value;
    m_index = TownFurnitureControlManager::getSingleton()->setFurnitureMove(param->target, param->frame, end);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(m_index, false);
}

THUMB int __cmd_furniture_move::isEnd()
{
    if (TownFurnitureControlManager::getSingleton()->isEnd(m_index) != 0) {
        TownFurnitureControlManager::getSingleton()->cleanup(m_index);
        return true;
    }
    return false;
}

THUMB void __cmd_furniture_move2::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE2* param = (PARAM_FURNITURE_MOVE2*)scriptParam;
    dss::Fix32Vector3 end;
    dss::Fix32Vector3 start;
    start = TownStageManager::getSingleton()->getMapUidPos(param->target);
    end.vx.value = param->endX + start.vx.value;
    end.vy.value = param->endY + start.vy.value;
    end.vz.value = param->endZ + start.vz.value;
    if (param->rate == 0) {
        param->rate = 0x1000;
    }
    int frame = ((start - end)).length().value / ((param->rate * defaultSpeed.value) / 4096);
    m_index = TownFurnitureControlManager::getSingleton()->setFurnitureMove(param->target, frame, end);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(m_index, false);
}

THUMB int __cmd_furniture_move2::isEnd()
{
    if (TownFurnitureControlManager::getSingleton()->isEnd(m_index) != 0) {
        TownFurnitureControlManager::getSingleton()->cleanup(m_index);
        return true;
    }
    return false;
}

// DQV: a map object turns to the angles (degrees) over the frames
THUMB void __cmd_dqv_021493b8::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE* param = (PARAM_FURNITURE_MOVE*)scriptParam;
    dss::Fix32Vector3 end;
    dss::Fix32Vector3 start;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    end.vx.value = degreeToAngle(end.vx);
    end.vy.value = degreeToAngle(end.vy);
    end.vz.value = degreeToAngle(end.vz);
    m_index = TownFurnitureControlManager::getSingleton()->setFurnitureRot(param->target, param->frame, end);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(m_index, false);
}

THUMB int __cmd_dqv_021493b8::isEnd()
{
    if (TownFurnitureControlManager::getSingleton()->isEnd(m_index) != 0) {
        TownFurnitureControlManager::getSingleton()->cleanup(m_index);
        return true;
    }
    return false;
}

// DQV: the map objects of a group move by the vector over the frames
THUMB void __cmd_dqv_0214944c::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE* param = (PARAM_FURNITURE_MOVE*)scriptParam;
    dss::Fix32Vector3 vec;
    vec.vx.value = param->endX;
    vec.vy.value = param->endY;
    vec.vz.value = param->endZ;
    m_index = TownFurnitureControlManager::getSingleton()->setGroupMove(param->target, param->frame, vec);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(m_index, false);
}

THUMB int __cmd_dqv_0214944c::isEnd()
{
    if (TownFurnitureControlManager::getSingleton()->isEnd(m_index) != 0) {
        TownFurnitureControlManager::getSingleton()->cleanup(m_index);
        return true;
    }
    return false;
}

// DQV: the map objects of a group turn by the angles (degrees) over the frames
THUMB void __cmd_dqv_021494ac::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE* param = (PARAM_FURNITURE_MOVE*)scriptParam;
    dss::Fix32Vector3 vec;
    vec.vx.value = param->endX;
    vec.vy.value = param->endY;
    vec.vz.value = param->endZ;
    vec.vx.value = degreeToAngle(vec.vx);
    vec.vy.value = degreeToAngle(vec.vy);
    vec.vz.value = degreeToAngle(vec.vz);
    m_index = TownFurnitureControlManager::getSingleton()->setGroupRot(param->target, param->frame, vec);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(m_index, false);
}

THUMB int __cmd_dqv_021494ac::isEnd()
{
    if (TownFurnitureControlManager::getSingleton()->isEnd(m_index) != 0) {
        TownFurnitureControlManager::getSingleton()->cleanup(m_index);
        return true;
    }
    return false;
}

THUMB void __cmd_furniture_open::initialize(char* scriptParam)
{
    PARAM_FURNITURE_OPEN* param = (PARAM_FURNITURE_OPEN*)scriptParam;
    TownFurnitureManager::getSingleton()->force_ = 1;
    TownFurnitureManager::getSingleton()->checkObject(param->target, 0, 0, 0);
    uid_ = param->target;
}

THUMB int __cmd_furniture_open::isEnd()
{
    if (!TownFurnitureManager::getSingleton()->isProcess()) {
        int objectId = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid_);
        int common = TownStageManager::getSingleton()->getMapObjCommonId(objectId);
        if (common == 0xc1c || common == 0xd48) {
            TownPlayerManager::getSingleton()->player_.walkAction_.searchObjectId_ = -1;
            TownPlayerManager::getSingleton()->searchMapUid_ = 0;
        }
        return true;
    }
    return false;
}

// DQV: the darkness mask closes on a point over the frames (its holes of the size)
THUMB void __cmd_dqv_021495d0::initialize(char* scriptParam)
{
    PARAM_MASK_CLOSE* param = (PARAM_MASK_CLOSE*)scriptParam;
    frame_ = param->frame;
    counter_ = 0;
    pos_.vx.value = param->posX;
    pos_.vy.value = param->posY;
    pos_.vz.value = param->posZ;
    DqvTownUnk02152b9c::getSingleton()->setMaskAround(&pos_);
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(param->size);
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleAlpha(1);
    DqvTownUnk02152b9c::getSingleton()->mask_.unkfunc_dqv_0212e968(0);
}

THUMB int __cmd_dqv_021495d0::isEnd()
{
    int counter = counter_;
    int frame = frame_;
    if (frame <= counter) {
        return true;
    }
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleAlpha(1);
    DqvTownUnk02152b9c::getSingleton()->mask_.unkfunc_dqv_0212e968((unsigned char)(((0x1e00 / frame) * counter) >> 8));
    counter_++;
    return false;
}

// DQV: the mask's holes grow from one size to another over the frames, then the mask goes
THUMB void __cmd_dqv_02149660::initialize(char* scriptParam)
{
    PARAM_MASK_OPEN* param = (PARAM_MASK_OPEN*)scriptParam;
    frame_ = param->frame;
    counter_ = 0;
    from_ = param->from;
    to_ = param->to;
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(param->from);
}

THUMB int __cmd_dqv_02149660::isEnd()
{
    int counter = counter_;
    int frame = frame_;
    if (frame <= counter) {
        DqvTownUnk02152b9c::getSingleton()->clearMask();
        return true;
    }
    int from = from_;
    DqvTownUnk02152b9c::getSingleton()->setMaskHoleSize(from + (to_ - from) * counter / frame);
    DqvTownUnk02152b9c::getSingleton()->setMaskAlpha(0x1e - 0x1e * counter_ / frame_);
    counter_++;
    return false;
}

// DQV: an event item made usable (DQIV's cmd_enable_event_item, through DqvUnk02045638)
THUMB int unkfunc_dqv_021496e0(int* param)
{
    if (unkfunc_dqv_02045638()->unk_04 != 0) {
        unkfunc_dqv_02045638()->unkfunc_dqv_02045c00();
    }
    unkfunc_dqv_02045638()->unkfunc_dqv_020459c0(param[0]);
    return 1;
}

THUMB int unkfunc_dqv_02149704(int* param)
{
    unkfunc_dqv_02045638()->unkfunc_dqv_02045dfc(param[0]);
    return 1;
}

// DQV: the sliding block puzzle reset and set up
THUMB int unkfunc_dqv_02149718(int* param)
{
    DqvTownUnk02152b9c::getSingleton()->unk_270.reset();
    return 1;
}

THUMB int unkfunc_dqv_0214972c(int* param)
{
    DqvTownUnk02152b9c::getSingleton()->unk_270.setup();
    return 1;
}

// DQV: a map object turns to face the player
THUMB int unkfunc_dqv_02149740(int* param)
{
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 rot;
    dss::Fix32Vector3& playerPos = TownPlayerManager::getSingleton()->getPosition();
    dir = playerPos - TownStageManager::getSingleton()->getMapUidPos(param[0]);
    dir.vy.value = 0;
    dir.normalize();
    rot.vy.value = FX_Atan2Idx(dir.vx.value, dir.vz.value);
    TownStageManager::getSingleton()->setMapUidRot(param[0], rot);
    return 1;
}

// DQV: is the sugoroku's state (1-6) the one asked (0-5)
THUMB int unkfunc_dqv_021497a8(int* param)
{
    switch (data_020de2fc.unk_7c) {
    case 1:
        if (param[0] == 0) {
            return 1;
        }
        break;
    case 2:
        if (param[0] == 1) {
            return 1;
        }
        break;
    case 3:
        if (param[0] == 2) {
            return 1;
        }
        break;
    case 4:
        if (param[0] == 3) {
            return 1;
        }
        break;
    case 5:
        if (param[0] == 4) {
            return 1;
        }
        break;
    case 6:
        if (param[0] == 5) {
            return 1;
        }
        break;
    }
    return 0;
}

// DQV: the rails: a switch's pair of objects, and the pairs of an object thrown
THUMB int unkfunc_dqv_02149810(int* param)
{
    TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212bbf0(param[0], param[1], param[2], param[3], param[4], param[5]);
    return 1;
}

THUMB int unkfunc_dqv_02149840(int* param)
{
    TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212bcd4(param[0]);
    return 1;
}

// DQV: a collision surface erased (param[1]) or marked, or put back (param[2])
THUMB int unkfunc_dqv_0214985c(int* param)
{
    int surface = param[0];
    if (param[2] == 1) {
        TownStageManager::getSingleton()->coll_.setEraseSurface(surface, false);
        TownStageManager::getSingleton()->unkfunc_dqv_02141f20(surface);
        return 1;
    }
    if (param[1] == 1) {
        TownStageManager::getSingleton()->coll_.setEraseSurface(surface, true);
    } else {
        TownStageManager::getSingleton()->unkfunc_dqv_02141f10(surface);
    }
    return 1;
}

// DQV: is the map object searched (its uid, or one of a range) a new one
THUMB int unkfunc_dqv_021498b0(int* param)
{
    int poly = TownPlayerManager::getSingleton()->player_.walkAction_.searchPoly_;
    int prevPoly = TownPlayerManager::getSingleton()->player_.walkAction_.prevSearchPoly_;
    int obj = TownStageManager::getSingleton()->collGetObjId(poly);
    int uid = TownStageManager::getSingleton()->getMapObjUid(obj);
    obj = TownStageManager::getSingleton()->collGetObjId(prevPoly);
    int prevUid = TownStageManager::getSingleton()->getMapObjUid(obj);
    if (uid == 0) {
        uid = TownPlayerManager::getSingleton()->player_.walkAction_.unk_10;
        prevUid = TownPlayerManager::getSingleton()->player_.walkAction_.unk_14;
    }
    if (param[2] == 0 && prevUid == uid) {
        return 0;
    }
    if (param[1] == 0) {
        if (uid == param[0]) {
            return 1;
        }
    } else {
        if ((unsigned int)param[0] <= (unsigned int)uid && (unsigned int)param[1] >= (unsigned int)uid) {
            return 1;
        }
    }
    return 0;
}

// DQV: the map uids the search accepts (from, to); 1 when the one searched is among them
THUMB int unkfunc_dqv_02149954(int* param)
{
    int to = param[1];
    int from = param[0];
    TownPlayerManager* player = TownPlayerManager::getSingleton();
    player->unk_3efc = from;
    player->unk_3f00 = to;
    if (TownSystem::getSingleton()->eventCount_.unk0c_ != 0
        && TownPlayerManager::getSingleton()->searchMapUid_ >= param[0]
        && TownPlayerManager::getSingleton()->searchMapUid_ <= param[1]) {
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        return 1;
    }
    return 0;
}

// DQV: is the surface hit (by type, or one of the second list) the one asked, and new
THUMB int unkfunc_dqv_021499ac(int* param)
{
    int prev = TownPlayerManager::getSingleton()->player_.walkAction_.unk_4c;
    int found = -1;
    for (int i = 0; i < 22; i++) {
        if (param[0] == TownStageManager::getSingleton()->getHitSurfaceIdByType(i)) {
            found = TownStageManager::getSingleton()->getHitSurfaceIdByType(i);
            break;
        }
    }
    if (found == -1) {
        int surface = param[0];
        FldCollision* coll = &TownStageManager::getSingleton()->coll_;
        if (coll->func_0206a57c(surface)) {
            found = param[0];
        }
    }
    TownPlayerManager::getSingleton()->player_.walkAction_.unk_4c = found;
    if (param[1] == 0 && prev == found) {
        return 0;
    }
    if (found == param[0]) {
        TownPlayerManager::getSingleton()->player_.walkAction_.unk_4c = prev;
        return 1;
    }
    return 0;
}

// DQV: a sliding map object (by uid) moves one cell in a direction at a speed
THUMB void DqvTownUnk0216bbfc::initialize(char* scriptParam)
{
    PARAM_SLIDE_OBJECT* param = (PARAM_SLIDE_OBJECT*)scriptParam;
    dss::Fix32 speed;
    speed.value = param->speed;
    for (int i = 0; i < count_; i++) {
        if (param->uid == slots_[i]->unk_00) {
            slots_[i]->unkfunc_dqv_0214ec04(param->dir, speed);
            current_ = i;
            return;
        }
    }
}

THUMB void DqvTownUnk0216bbfc::execute()
{
    if (current_ != -1) {
        slots_[current_]->unkfunc_dqv_0214eb70();
    }
}

THUMB int DqvTownUnk0216bbfc::isEnd()
{
    if (slots_[current_]->unk_34 == 0) {
        current_ = -1;
        return true;
    }
    return false;
}

THUMB void DqvTownUnk0216bbfc::add(int uid, int flag, dss::Fix32 size)
{
    slots_[count_] = &data_020f3db8[count_];
    slots_[count_]->unkfunc_dqv_0214eab8(uid, flag, size);
    count_++;
}

// DQV: a sliding map object added (uid, flag, its cell size)
THUMB int unkfunc_dqv_02149afc(int* param)
{
    dss::Fix32 size;
    size.value = param[2];
    data_ov001_0216bbfc.add(param[0], param[1], size);
    return 1;
}

// DQV: the raft put where the party stands (map 0xAA)
THUMB int unkfunc_dqv_02149b2c(int* param)
{
    g_cmnPartyInfo.unkfunc_dqv_020154f4(0x13);
    g_cmnPartyInfo.unk_ec = g_cmnPartyInfo.position_;
    g_cmnPartyInfo.unk_f8 = g_cmnPartyInfo.dirIdx_;
    dss::Fix32Vector3 pos(0, 0, 0);
    data_020a10f8.setExtraLinkTown(0xaa, &pos, 0);
    return 1;
}

// DQV: a map object's collision polygons moved
THUMB int unkfunc_dqv_02149b80(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    TownStageManager::getSingleton()->collAddPolyPosByMapUid(param[0], pos);
    return 1;
}

// DQV: the placed character follows a map object at an offset
THUMB int unkfunc_dqv_02149bb0(int* param)
{
    int ctrl;
    int uid;
    int face;
    ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 offset;
    offset.vx.value = param[1];
    offset.vy.value = param[2];
    offset.vz.value = param[3];
    face = param[5];
    uid = param[0];
    TownCharacterBase* chara = TownCharacterManager::getSingleton()->character_[ctrl];
    chara->unkfunc_dqv_02139fd8(uid, offset, face);
    return 1;
}

// DQV: the rails' second cart moves on from a point to the next
THUMB int unkfunc_dqv_02149bec(int* param)
{
    int prev = TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212b614(param[0]);
    int index = TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212b614(param[1]);
    TownPlayerManager::getSingleton()->player_.action19_.unkfunc_dqv_0212a7b0(param[2], index, prev);
    return 1;
}

// DQV: has the second cart stopped
THUMB int unkfunc_dqv_02149c30(int* param)
{
    if (TownPlayerManager::getSingleton()->player_.action19_.unk_d38 == 0) {
        return 1;
    }
    return 0;
}

// DQV: a cart (map object) put at a position
THUMB int unkfunc_dqv_02149c4c(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212b8d8(param[0])->pos_ = pos;
    TownStageManager::getSingleton()->setMapUidPosFX32(param[0], pos);
    return 1;
}

THUMB int unkfunc_dqv_02149c90(int* param)
{
    g_cmnPartyInfo.unk_12c = 1;
    return 1;
}

// DQV: a cart passed by
THUMB int unkfunc_dqv_02149c9c(int* param)
{
    int passed = param[0];
    TownPlayerManager::getSingleton()->player_.action19_.unk_04.unk_08 = passed;
    return 1;
}

THUMB int unkfunc_dqv_02149cb0(int* param)
{
    TownPlayerManager::getSingleton()->unkfunc_dqv_02014244(param[0]);
    return 1;
}

// DQV: the ship put on a map at a position, facing an angle (degrees)
THUMB int unkfunc_dqv_02149cc4(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    dss::Fix32 degree;
    degree.value = param[4];
    short dir = degreeToAngle(degree);
    TownPlayerManager::getSingleton()->player_.shipAction_.setShipLocation(param[0], &pos, dir);
    return 1;
}

__cmd_map_animation_b g_cmd_map_animation_b;
__cmd_furniture_move g_cmd_furniture_move;
__cmd_furniture_move2 g_cmd_furniture_move2;
__cmd_dqv_021493b8 g_cmd_dqv_021493b8;
__cmd_dqv_0214944c g_cmd_dqv_0214944c;
__cmd_dqv_021494ac g_cmd_dqv_021494ac;
__cmd_furniture_open g_cmd_furniture_open;
__cmd_dqv_021495d0 g_cmd_dqv_021495d0;
__cmd_dqv_02149660 g_cmd_dqv_02149660;
DqvTownUnk0216bbfc data_ov001_0216bbfc;
