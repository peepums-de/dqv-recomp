// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownActionRura.cpp, changed to DQV's
// DQV sparkles behind the rising party every 12 frames (when the texture
// VRAM in use is 0x1000 or more at the start), keeps the flags and the map
// link in its own objects, and the camera turns back to its default when
// the next map opens. There is no singleton (TownPlayerManager keeps it).
#pragma ipa file
#include "ov000/town/TownActionRura.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"

THUMB int TownActionRura::setup()
{
    counter_ = 0;
    return -1;
}

THUMB void TownActionRura::execute()
{
    position_ = tempPos_;
    short dirIdx = dirIdx_;
    gMoveToTarget.execute();
    dss::Fix32Vector3 pos = position_;
    dirIdx_ = dirIdx;
    TownStageManager::getSingleton()->computeCollFloor(pos, TownPlayerAction::collR, pos);
    TownPlayerManager::getSingleton()->setEffectPos(position_);
    tempPos_ = position_;
    position_ = startPos_;
    if (counter_ == 0) {
        if (g_VramTransfer.unk_08 >= 0x1000) {
            sparkle_ = 1;
        } else {
            sparkle_ = 0;
        }
    }
    if (counter_ % 12 == 0 && sparkle_ != 0) {
        TownRiseupManager::getSingleton()->setupSpriteNear(0x39e, tempPos_, 0, 0);
    }
    counter_++;
}

THUMB int TownActionRura::update()
{
    if (gMoveToTarget.update() != -1) {
        data_020d4478.unkfunc_dqv_0203247c();
        g_cmnPartyInfo.unkfunc_dqv_020154f4(3);
        data_020a10f8.setRuraLink();
        TownPlayerManager::getSingleton()->setLock(1);
        data_020d4678.idoLinkIn_ = 0;
        data_020d4678.idoLinkOut_ = 0;
        g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
        TownCamera::getSingleton()->unk_27c = 1;
    }
    return -1;
}

THUMB int TownActionRura::startCheck()
{
    static const dss::Fix32 dy(0x14000);
    short dirIdx = dirIdx_;
    dss::Fix32Vector3 pos = position_;
    startPos_ = position_;
    tempPos_ = position_;
    pos.vy += dy;
    gMoveToTarget.setAction(position_, pos, TownPlayerAction::ruraSpeed, 0, 0, ACTION_TYPE_RURA);
    data_020d4478.unkfunc_dqv_02032440(2);
    TownCamera::getSingleton()->setCameraLock(true);
    TownPlayerManager::getSingleton()->setRemote(1);
    TownPlayerManager::getSingleton()->unkVirtual_14();
    TownPlayerManager::getSingleton()->shadowSet_ = 1;
    if (g_cmnPartyInfo.rideOnType_ == cmn::RIDE_ON_SHIP_IKADA) {
        TownPlayerManager::getSingleton()->setPartyToFirst(position_);
    }
    dirIdx_ = dirIdx;
    TownPlayerManager::getSingleton()->mapChangeSE_ = 0;
    SoundManager::playSe(0x23b, 0);
    TownPlayerManager::getSingleton()->setEffectPos(position_);
    TownPlayerManager::getSingleton()->effectPosFlag_ = 1;
    return ACTION_TYPE_RURA;
}

#if 0  // not in DQV: TownPlayerManager keeps the action
THUMB TownActionRura* TownActionRura::getSingleton()
{
    static TownActionRura townActionRura;
    return &townActionRura;
}
#endif
