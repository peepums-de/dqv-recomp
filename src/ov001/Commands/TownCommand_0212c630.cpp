// Dragon Quest V: one of the town script command files, 0x0212c630-0x0212d84c with its .init,
// .ctor, .data and .bss: the trigger checks, the riseup effects, the map's flash, colours and
// texture scale, the camera commands, the raft moves, the doors (24 command classes, 53
// free commands). Its data order needs the two dead const ints of cmd_set_camera_limit
// and the header's class order (docs/DECOMP.md Part 2, "The town command file 0x0212C630").
// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (the trigger
// checks, the riseup effects, the map's flash, colours and texture scale, the camera
// commands, the raft moves, the doors), changed to DQV's.
// One of DQV's town script command files. Several camera commands take a DQV flag
// (skip_) that ends them at once; the map's colours come from the stage singleton
// (DqvTownUnk02152b9c), the background gradients from BackColorData. The commands'
// inline virtuals are ARM (TownScriptCommand.hpp comes before `#pragma thumb on`),
// their destructors Thumb.
#pragma ipa file
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "ov000/town/DqvTownUnk02148084.hpp"
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundPlayer.hpp"
#pragma thumb on

#ifdef DQ5_PC  // (clang: no static after the header's extern declaration; pc/datamap.txt has the retail name)
static const dss::Fix32 defaultSpeed_0212c630(0x66);
#else
static const dss::Fix32 defaultSpeed(0x66);
#endif

THUMB int cmd_is_trigger2(int* param)
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    if (param[0] < pos.vx.value && param[3] > pos.vx.value &&
        param[1] < pos.vy.value && param[4] > pos.vy.value &&
        param[2] < pos.vz.value && param[5] > pos.vz.value) {
        short dir = TownPlayerManager::getSingleton()->getDirection();
        dss::Fix32Vector3 front;
        TownActionCalculate::getDirByIdx(dir, front);
        dss::Fix32Vector3 target = TownActionCalculate::getParamVec((unsigned char)param[6]);
        dss::Fix32 dot = front * target;
        if (dot >= dss::Fix32(0L)) {
            return 1;
        }
    }
    return 0;
}

THUMB int cmd_is_trigger_character(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(index);
    short dir = TownCharacterManager::getSingleton()->getDirection(index);
    dss::Fix32Vector3 min;
    dss::Fix32Vector3 max;
    min.set(param[0], param[1], param[2]);
    max.set(param[3], param[4], param[5]);
    int type = param[6] == 0 ? 7 : 6;
    return cmn::CommonCalculate::areaCheck(pos, dir, min, max, 0, type);
}

THUMB int cmd_is_trigger2_character(int* param)
{
    int index = getPlacementCtrlId();
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(index);
    short dir = TownCharacterManager::getSingleton()->getDirection(index);
    dss::Fix32Vector3 min;
    dss::Fix32Vector3 max;
    min.set(param[0], param[1], param[2]);
    max.set(param[3], param[4], param[5]);
    int type = param[6] == 0 ? 7 : 6;
    return cmn::CommonCalculate::areaCheck(pos, dir, min, max, 0, type);
}

THUMB int cmd_set_overview_point(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    data_020d4638 = pos;
    return 1;
}

THUMB int cmd_set_overview_point2(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    data_020d462c = pos;
    data_020d4638 = pos;
    return 1;
}

THUMB int cmd_set_ikada_info(int* param)
{
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param[1], param[2], param[3]);
    TownPlayerManager::getSingleton()->player_.ikadaAction_.setIkadaDataByScript(param[0], pos);
    return 1;
}

THUMB void __cmd_effect_wait::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    m_index = TownRiseupManager::getSingleton()->setupSpriteNear(param[0], pos, param[4], 0);
}

THUMB int __cmd_effect_wait::isEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(m_index);
}

__cmd_effect_wait g_cmd_effect_wait;

THUMB void __cmd_effect_move::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.vx.value = param[1];
    start.vy.value = param[2];
    start.vz.value = param[3];
    end.vx.value = param[4];
    end.vy.value = param[5];
    end.vz.value = param[6];
    m_index = TownRiseupManager::getSingleton()->setupSpriteMove(param[0], start, end, param[7], 0);
}

THUMB int __cmd_effect_move::isEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(m_index);
}

__cmd_effect_move g_cmd_effect_move;

THUMB void __cmd_effect_fade::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    m_index = TownRiseupManager::getSingleton()->setupSpriteFade(param[0], pos, param[4], param[5]);
}

THUMB int __cmd_effect_fade::isEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(m_index);
}

__cmd_effect_fade g_cmd_effect_fade;

THUMB void __cmd_map_flash::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    count_ = 0;
    countFrame_ = param[3];
    g_SoundPlayer.playSe(0, param[4]);
    int flash_frame = countFrame_ / 2;
    g_SpriteFade.flashWhite(flash_frame, (unsigned char)param[0], (unsigned char)param[1], (unsigned char)param[2]);
}

THUMB void __cmd_map_flash::execute()
{
    count_++;
    int flash_frame = countFrame_ / 2;
    if (count_ == flash_frame) {
        g_SpriteFade.state_ = (GlobalFade::FADE_STATE)6;
        g_SpriteFade.count_ = 0;
        g_SpriteFade.frames_ = flash_frame;
    }
}

THUMB int __cmd_map_flash::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_map_flash g_cmd_map_flash;

THUMB void __cmd_map_set_back_color::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    current_ = DqvTownUnk02152b9c::getSingleton()->townData_.getCurrentBackColor();
    DqvTownUnk02152b9c::getSingleton()->townData_.setNextBackColor(param[0]);
    index_ = param[0];
    countFrame_ = param[1];
    count_ = 0;
}

THUMB void __cmd_map_set_back_color::execute()
{
    BackColorRecord* from = BackColorData::get(current_);
    BackColorRecord* to = BackColorData::get(index_);
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    unsigned char color[24];
    for (int i = 0; i < 24; i++) {
        color[i] = ((one - ratio) * from->color[i] + ratio * to->color[i]).value / 0x1000;
    }
    setBackgroundGradient(&color[12], &color[15], &color[18], &color[21], &color[0], &color[3], &color[6], &color[9]);
}

THUMB int __cmd_map_set_back_color::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_map_set_back_color g_cmd_map_set_back_color;

THUMB void __cmd_map_restore_back_color::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    current_ = DqvTownUnk02152b9c::getSingleton()->townData_.getCurrentBackColor();
    index_ = DqvTownUnk02152b9c::getSingleton()->townData_.getNextBackColor();
    countFrame_ = param[0];
    count_ = 0;
}

THUMB void __cmd_map_restore_back_color::execute()
{
    BackColorRecord* to = BackColorData::get(current_);
    BackColorRecord* from = BackColorData::get(index_);
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    unsigned char color[24];
    for (int i = 0; i < 24; i++) {
        color[i] = ((one - ratio) * from->color[i] + ratio * to->color[i]).value / 0x1000;
    }
    setBackgroundGradient(&color[12], &color[15], &color[18], &color[21], &color[0], &color[3], &color[6], &color[9]);
}

THUMB int __cmd_map_restore_back_color::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_map_restore_back_color g_cmd_map_restore_back_color;

THUMB void __cmd_map_blend_color::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    rate_.vx.value = param[0];
    rate_.vy.value = param[1];
    rate_.vz.value = param[2];
    count_ = 0;
    countFrame_ = param[3];
}

THUMB void __cmd_map_blend_color::execute()
{
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    dss::Fix32Vector3 defaultRate = DqvTownUnk02152b9c::getSingleton()->townData_.getDefaultPaletteRate();
    dss::Fix32Vector3 current;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    current = defaultRate * (one - ratio) + rate_ * ratio;
    DqvTownUnk02152b9c::getSingleton()->setRGBRate(current, 0);
}

THUMB int __cmd_map_blend_color::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_map_blend_color g_cmd_map_blend_color;

THUMB void __cmd_map_blend_init::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    rate_ = DqvTownUnk02152b9c::getSingleton()->townData_.rate_;
    count_ = 0;
    countFrame_ = param[0];
}

THUMB void __cmd_map_blend_init::execute()
{
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    dss::Fix32Vector3 defaultRate = DqvTownUnk02152b9c::getSingleton()->townData_.getDefaultPaletteRate();
    dss::Fix32Vector3 current;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    current = rate_ * (one - ratio) + defaultRate * ratio;
    TownStageManager::getSingleton()->stage_.m_fld.SetRGBRate((VecFx32*)&current, 1);
}

THUMB int __cmd_map_blend_init::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_map_blend_init g_cmd_map_blend_init;

THUMB void __cmd_map_texture_scale::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    fx32 x;
    fx32 y;
    DqvTownUnk02152b9c::getSingleton()->getTextureScaling(x, y);
    frame_ = param[0];
    scaleX_ = (param[1] - x) / frame_;
    scaleY_ = (param[2] - y) / frame_;
    counter_ = 0;
}

THUMB void __cmd_map_texture_scale::execute()
{
    fx32 x;
    fx32 y;
    DqvTownUnk02152b9c::getSingleton()->getTextureScaling(x, y);
    DqvTownUnk02152b9c::getSingleton()->setTextureScaling(x + scaleX_, y + scaleY_);
    counter_++;
}

THUMB int __cmd_map_texture_scale::isEnd()
{
    if (frame_ <= counter_) {
        return true;
    }
    return false;
}

__cmd_map_texture_scale g_cmd_map_texture_scale;

THUMB void __cmd_world_image_map_open::initialize(char* scriptParam)
{
    DqvTownUnk02148084::getSingleton()->loadMap();
    DqvTownUnk02148084::getSingleton()->open();
}

THUMB int __cmd_world_image_map_open::isEnd()
{
    if (DqvTownUnk02148084::getSingleton()->isOpen()) {
        return true;
    }
    return false;
}

__cmd_world_image_map_open g_cmd_world_image_map_open;

THUMB void __cmd_world_image_map_close::initialize(char* scriptParam)
{
    DqvTownUnk02148084::getSingleton()->close();
}

THUMB int __cmd_world_image_map_close::isEnd()
{
    if (DqvTownUnk02148084::getSingleton()->isClose()) {
        DqvTownUnk02148084::getSingleton()->cleanup();
        return true;
    }
    return false;
}

__cmd_world_image_map_close g_cmd_world_image_map_close;

THUMB int cmd_world_image_map_mark(int* param)
{
    DqvTownUnk02148084::getSingleton()->setPoint(param[0], param[1], param[2]);
    return 1;
}

THUMB void __cmd_map_camera_position::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 target;
    target.vx.value = param[0];
    target.vy.value = param[1];
    target.vz.value = param[2];
    skip_ = param[4];
    TownCamera::getSingleton()->setMoveTo(target, param[3], false);
}

THUMB int __cmd_map_camera_position::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->cameraMove_.isEnd();
}

__cmd_map_camera_position g_cmd_map_camera_position;

THUMB void __cmd_camera_move_abs::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 target;
    target.vx.value = param[0];
    target.vy.value = param[1];
    target.vz.value = param[2];
    TownCamera::getSingleton()->setMoveTo(target, param[3], true);
    skip_ = param[4];
}

THUMB int __cmd_camera_move_abs::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->cameraMove_.isEnd();
}

__cmd_camera_move_abs g_cmd_camera_move_abs;

THUMB void __cmd_map_camera_angle::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32 degree;
    degree.value = param[1];
    short idx = degreeToAngle(degree);
    dss::Vector3<short> angle;
    TownActionCalculate::setAngle(param[0], idx, angle);
    skip_ = param[3];
    TownCamera::getSingleton()->setRotTo(angle, param[2], false);
}

THUMB int __cmd_map_camera_angle::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->cameraMove_.isEnd();
}

__cmd_map_camera_angle g_cmd_map_camera_angle;

THUMB void __cmd_map_camera_gaze::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    TownCamera::getSingleton()->resetCameraMove(param[0]);
}

THUMB int __cmd_map_camera_gaze::isEnd()
{
    if (TownCamera::getSingleton()->isEndChangeDistance() == false) {
        return false;
    }
    return TownCamera::getSingleton()->cameraMove_.isEnd();
}

__cmd_map_camera_gaze g_cmd_map_camera_gaze;

THUMB void __cmd_map_event_camera::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    TownStageManager::getSingleton()->setCameraNo(param[0], param[1]);
    TownCamera::getSingleton()->setCameraLock(true);
    countFrame_ = param[2];
    count_ = 0;
}

THUMB void __cmd_map_event_camera::execute()
{
    count_++;
}

THUMB int __cmd_map_event_camera::isEnd()
{
    if (count_ >= countFrame_) {
        TownStageManager::getSingleton()->setCameraNo(0, 0);
        TownStageManager::getSingleton()->setCameraNo(0, 1);
        TownCamera::getSingleton()->setCameraLock(false);
        return true;
    }
    return false;
}

__cmd_map_event_camera g_cmd_map_event_camera;

THUMB int cmd_map_animation(int* param)
{
    TownStageManager::getSingleton()->eventAnim(param[0] - 500, 0);
    return 1;
}

THUMB int cmd_map_shake(int* param)
{
    TownCamera::getSingleton()->setShake(param[0], param[1]);
    return 1;
}

THUMB int cmd_effect_blur(int* param)
{
    if (param[0] == 1) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(0);
    } else {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(1);
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(param[1], param[2]);
    }
    return 1;
}

THUMB void __cmd_camera_change_distance::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32 distance;
    distance.value = param[0];
    TownCamera::getSingleton()->setChangeDistance(param[1], distance);
    skip_ = param[2];
}

THUMB int __cmd_camera_change_distance::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->isEndChangeDistance();
}

__cmd_camera_change_distance g_cmd_camera_change_distance;

THUMB int cmn_camera_lock_pov(int* param)
{
    TownCamera::getSingleton()->setLockPov(param[0]);
    return 1;
}

THUMB int cmd_effect_transfer(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    TownRiseupManager::getSingleton()->setupSpriteNear(param[0], pos, param[4], 0);
    return 1;
}

THUMB int cmd_effect_dream(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    TownRiseupManager::getSingleton()->setup3DEffect(param[0], pos);
    return 1;
}

THUMB int cmd_map_camera_lock_target_player(int* param)
{
    TownCamera::getSingleton()->setTargetPlayer(param[0]);
    return 1;
}

THUMB int cmd_camera_clip_distance(int* param)
{
    dss::Fix32 dist;
    dist.value = param[0];
    TownStageManager::getSingleton()->setClipDistance(dist);
    return 1;
}

THUMB int cmd_map_camera_near(int* param)
{
    TownCamera::getSingleton()->camera_.setNear(param[0]);
    return 1;
}

THUMB void __cmd_camera_reset_distance::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    TownCamera::getSingleton()->resetDistance(param[0]);
}

THUMB int __cmd_camera_reset_distance::isEnd()
{
    return TownCamera::getSingleton()->isEndChangeDistance();
}

__cmd_camera_reset_distance g_cmd_camera_reset_distance;

THUMB void __cmd_camera_move_pov::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param[0], param[1], param[2]);
    TownCamera::getSingleton()->setPovMove(pos, param[3], param[4]);
    skip_ = param[5];
}

THUMB int __cmd_camera_move_pov::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    if (TownCamera::getSingleton()->isPovMove_ == 0) {
        return true;
    }
    return false;
}

__cmd_camera_move_pov g_cmd_camera_move_pov;

THUMB void __cmd_camera_move_to_player::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    TownCamera::getSingleton()->setMoveTargetPlayer(param[0]);
}

THUMB int __cmd_camera_move_to_player::isEnd()
{
    if (TownCamera::getSingleton()->cameraMove_.isEnd() == 1) {
        TownCamera::getSingleton()->setTargetPlayer(1);
        return true;
    }
    return false;
}

__cmd_camera_move_to_player g_cmd_camera_move_to_player;

THUMB void __cmd_ikada_move2_player_get_on::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 start = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 target = cmn::CommonCalculate::setVecByParam(param[0], param[1], param[2]);
    dss::Fix32 speed;
    speed.value = param[4];
    if (param[3] == 1) {
        target += start;
    }
    TownPlayerManager::getSingleton()->setIkadaSpeedMove(start, target, speed);
}

THUMB int __cmd_ikada_move2_player_get_on::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_ikada_move2_player_get_on g_cmd_ikada_move2_player_get_on;

THUMB void __cmd_ikada_move_player_get_on::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Fix32Vector3 start = TownPlayerManager::getSingleton()->getPosition();
    dss::Fix32Vector3 target = cmn::CommonCalculate::setVecByParam(param[0], param[1], param[2]);
    if (param[3] == 1) {
        target += start;
    }
    TownPlayerManager::getSingleton()->setIkadaFrameMove(start, target, param[4]);
}

THUMB int __cmd_ikada_move_player_get_on::isEnd()
{
    if (TownPlayerManager::getSingleton()->isFinish() != 0) {
        return true;
    }
    return false;
}

__cmd_ikada_move_player_get_on g_cmd_ikada_move_player_get_on;

THUMB void __cmd_set_camera_angle_abs::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    dss::Vector3short& nowAngle = TownCamera::getSingleton()->camera_.m_camera0.getAngle();
    short x = nowAngle.vx;
    short z = nowAngle.vz;
    dss::Vector3<short> angle;
    dss::Fix32 degree;
    degree.value = param[0];
    angle.set(x, degreeToAngle(degree), z);
    TownCamera::getSingleton()->setRotTo(angle, param[1], true);
    skip_ = param[2];
}

THUMB int __cmd_set_camera_angle_abs::isEnd()
{
    if (skip_ == 1) {
        return true;
    }
    getPlacementCtrlId();
    if (TownCamera::getSingleton()->cameraMove_.isEnd() == 1) {
        return true;
    }
    return false;
}

__cmd_set_camera_angle_abs g_cmd_set_camera_angle_abs;

THUMB void __cmd_door_action::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    TownPlayerManager::getSingleton()->player_.doorAction_.scriptOpen(param[0], param[1], param[2]);
}

THUMB int __cmd_door_action::isEnd()
{
    return TownPlayerManager::getSingleton()->player_.doorAction_.scriptEnd();
}

__cmd_door_action g_cmd_door_action;

THUMB int cmd_is_trigger3(int* scriptParam)
{
    PARAM_IS_TRIGGER3* param = (PARAM_IS_TRIGGER3*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.vx.value = param->startX;
    start.vy.value = param->startY;
    start.vz.value = param->startZ;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    short idx = TownPlayerManager::getSingleton()->getDirection();
    static dss::Fix32Vector3 returnPos(0, 0, 0);
    static int firstFlag = true;
    if (cmn::CommonCalculate::areaCheck(pos, idx, start, end, 0, 6) == 1) {
        g_cmnPartyInfo.position_ = g_cmnPartyInfo.prev_position_;
        if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_IKADA) {
            TownPlayerManager::getSingleton()->player_.ikadaAction_.setIkadaPosition(g_cmnPartyInfo.prev_position_);
        }
        if (firstFlag == 0) {
            if (cmn::CommonCalculate::areaCheck(g_cmnPartyInfo.position_, idx, start, end, 0, 6) == 1) {
                g_cmnPartyInfo.position_ = returnPos;
                if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_IKADA) {
                    TownPlayerManager::getSingleton()->player_.ikadaAction_.setIkadaPosition(returnPos);
                }
            }
        }
        return true;
    }
    returnPos = pos;
    firstFlag = 0;
    return false;
}

THUMB int cmd_is_open_door(int* param)
{
    int open = TownFurnitureManager::getSingleton()->isOpenDoor(param[1]);
    if (param[0] == 0) {
        return open;
    }
    if (open == 0) {
        return 1;
    }
    return 0;
}

THUMB int cmd_show_map_objects(int* param)
{
    int count = TownStageManager::getSingleton()->stage_.m_fld.m_map->uid_num;
    for (int i = 0; i < count; i++) {
        TownStageManager* stage = TownStageManager::getSingleton();
        int id = i == -1 ? -1 : stage->stage_.m_fld.GetMapObjCommonId(i);
        switch (id) {
        case 0x1130:
        case 0x1131:
        case 0x1132:
        case 0x1133:
        case 0x1134:
        case 0x1135:
        case 0x1136:
        case 0x1137:
        case 0x1138:
        case 0x1139:
        case 0x113a:
        case 0x113b:
        case 0x113c: {
            int uid = TownStageManager::getSingleton()->stage_.m_fld.GetMapObjUid(i);
            TownStageManager::getSingleton()->setObjectDraw(uid, 1, 1);
            TownStageManager::getSingleton()->stage_.setAlpha(i, 0x1f);
            break;
        }
        }
    }
    data_020d4478.unkfunc_dqv_02031e58();
    return 1;
}

THUMB int cmd_set_camera_default_angle(int* param)
{
    dss::Vector3<short> angle;
    dss::Fix32Vector3 degree;
    degree.vx.value = param[0];
    degree.vy.value = param[1];
    degree.vz.value = param[2];
    angle.set(degreeToAngle(degree.vx), degreeToAngle(degree.vy), degreeToAngle(degree.vz));
    TownCamera::getSingleton()->setDefaultAngle(angle);
    return 1;
}

THUMB int cmd_set_camera_limit(int* param)
{
    const int limitWide = 0x1e000;
    const int limitNarrow = -0x1000;
    dss::Fix32 limit;
    switch (param[0]) {
    case 0:
        limit.value = 0;
        TownCamera::getSingleton()->setLimitL(limit);
        TownCamera::getSingleton()->setLimitR(limit);
        break;
    case 1:
        limit.value = limitWide;
        TownCamera::getSingleton()->setLimitL(limit);
        TownCamera::getSingleton()->setLimitR(limit);
        break;
    case 2:
        limit.value = limitNarrow;
        TownCamera::getSingleton()->setLimitL(limit);
        TownCamera::getSingleton()->setLimitR(limit);
        break;
    }
    return 1;
}

THUMB int cmd_set_furniture_flag(int* param)
{
    TownFurnitureManager::getSingleton()->setFurnFlag(param[0], param[1]);
    return 1;
}
