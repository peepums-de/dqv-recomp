// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (__cmd_set_camera_target_chara_frame), changed to DQV's
// One of DQV's small town script command files: the camera moving to a
// character over some frames, then following it.
// The whole file is Thumb (the commands' inline virtuals too).
#pragma thumb on
#pragma ipa file
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownCharacterManager.hpp"

THUMB void __cmd_set_camera_target_chara_frame::initialize(char* scriptParam)
{
    PARAM_SET_CAMERA_TARGET_CHARA_FRAME* data = (PARAM_SET_CAMERA_TARGET_CHARA_FRAME*)scriptParam;
    objNo_ = data->objId;
    int ctrl = getPlacementCtrlId(objNo_);
    dss::Fix32Vector3 target(TownCharacterManager::getSingleton()->getPosition(ctrl));
    TownCamera::getSingleton()->setMoveTo(target, data->frame, true);
}

THUMB int __cmd_set_camera_target_chara_frame::isEnd()
{
    int ctrl = getPlacementCtrlId(objNo_);
    if (TownCamera::getSingleton()->cameraMove_.isEnd() == 1) {
        TownCamera::getSingleton()->setMoveTragetChara(ctrl);
        return true;
    }
    return false;
}

__cmd_set_camera_target_chara_frame g_cmd_set_camera_target_chara_frame;
