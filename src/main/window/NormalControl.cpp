// Dragon Quest V: from DQIV-DECOMP's src/main/window/NormalControl.cpp, changed to DQV's
#pragma ipa file
#include "main/window/NormalControl.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCamera.hpp"

window::NormalControl window::g_NormalControl;

THUMB void window::NormalControl::setup()
{
    state_ = CONTROL_NORMAL;
}

THUMB void window::NormalControl::execute()
{
    if (data_0209d6cc.partChangeFlag_) {
        return;
    }
    if (isPlayerLock()) {
        if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54()->inputClear();
            return;
        }
        TownPlayerManager::getSingleton()->inputClear();
        return;
    }
    checkCamera();
    executePlayer();
}

THUMB void window::NormalControl::executePlayer()
{
    if (g_GlobalDQ4.isPartId(6)) {
        unkfunc_dqv_ov005_02130e54()->inputClear();
        if (dss::g_Pad.pad() & 0xf0) {
            unkfunc_dqv_ov005_02130e54()->inputPad(dss::g_Pad.padDir());
        }
    }
    if (g_GlobalDQ4.isPartId(4)) {
        TownPlayerManager::getSingleton()->inputClear();
        if (dss::g_Pad.pad() & 0xf0) {
            TownPlayerManager::getSingleton()->inputPad(dss::g_Pad.padDir());
        }
    }
}

THUMB void window::NormalControl::checkCamera()
{
    if (g_GlobalDQ4.isPartId(4)) {
        switch ((dss::g_Pad.pad() & 0x100) | (dss::g_Pad.pad() & 0x200)) {
            case 0x300:
                if (TownCamera::getSingleton()->areLimitsUnset() != true) {
                    TownPlayerManager::getSingleton()->setCameraRotToNorth();
                }
                break;
            case 0x100:
                if (TownCamera::getSingleton()->areLimitsUnset() != true) {
                    TownPlayerManager::getSingleton()->setCameraRotType((CAMERA_ROT_TYPE)1);
                }
                break;
            case 0x200:
                if (TownCamera::getSingleton()->areLimitsUnset() != true) {
                    TownPlayerManager::getSingleton()->setCameraRotType((CAMERA_ROT_TYPE)2);
                }
                break;
            default:
                TownPlayerManager::getSingleton()->setCameraRotType((CAMERA_ROT_TYPE)0);
                break;
        }
    }
}

ARM int window::NormalControl::getPhase()
{
    return PHASE_NORMAL;
}

ARM window::NormalControl::~NormalControl()
{
}

// the static initializer is Thumb in DQV
#pragma thumb on
