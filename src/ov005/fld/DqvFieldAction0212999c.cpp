// Dragon Quest V: not in DQIV. The world map's sky castle (Thumb, ov005): move type
// 5, the player carried by the castle (the manager's getCarrier(3)). Boarding fades
// the cloud in (state_ 0), zooms the view out over 40 frames (1, FieldStage::setOffset
// up to 20), flies on DqvFieldAction's balloon move (3) and zooms back in (4) before
// the landing (5, 6) where unkvirt_10 lets it down. ARM, emitted here: its inline
// unkvirt_14.
#pragma ipa file
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/window/NormalControl.hpp"

THUMB int DqvFieldAction0212999c::setup()
{
    state_ = 0;
    count_ = 0;
    step_ = 0;
    speedRate_.value = 0x1000;
    return -1;
}

THUMB void DqvFieldAction0212999c::execute()
{
    FieldCarrirerDraw* castle = unkfunc_dqv_ov005_02130e54()->getCarrier(3);
    switch (state_) {
    case 0:
        castle->setDepth(6);
        castle->setShadowFlag(1);
        castle->setAlpha(step_ * 31 / 8);
        if (step_ >= 8) {
            step_ = 0;
            state_ = 1;
        }
        step_++;
        break;
    case 1:
        step_ = dss::clamp<int>(0, step_, 40);
        fld::FieldStage::getSingleton()->setOffset(step_ / 2);
        castle->setHigh(step_ / 2);
        if (step_ >= 40) {
            step_ = 0;
            state_ = 2;
        }
        step_++;
        break;
    case 3:
        window::g_NormalControl.execute();
        execMove();
        break;
    case 4:
        step_ = dss::clamp<int>(0, step_, 40);
        fld::FieldStage::getSingleton()->setOffset((40 - step_) / 2);
        unkfunc_dqv_ov005_02130e54()->castle_.setHigh((40 - step_) / 2);
        if (step_ >= 40) {
            state_ = 5;
            step_ = 0;
        }
        step_++;
        break;
    case 5:
        castle->setAlpha(31 - step_ * 31 / 8);
        if (step_ >= 8) {
            step_ = 0;
            state_ = 6;
        }
        step_++;
        break;
    }
    unkfunc_dqv_ov005_02130e54()->castle_.setPosition(position_);
    unkfunc_dqv_ov005_02130e54()->castle_.setRotate((unsigned short)dirIdx_);
}

THUMB int DqvFieldAction0212999c::update()
{
    switch (state_) {
    case 0:
    case 1:
        break;
    case 2:
        state_ = 3;
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        break;
    case 3:
        if (checkGetOffButton() == 1) {
            state_ = 4;
            count_ = 0;
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
        }
        break;
    case 4:
    case 5:
        break;
    case 6: {
        dss::Fix32Vector3 pos(0.0f, 0.0f, 7.5f);
        data_020a10f8.setExtraLinkTown(0x58, &pos, 0);
        fld::FieldStage::getSingleton()->setOffset(0);
        data_020d4620 = position_;
        break;
    }
    }
    count_++;
    return -1;
}

THUMB void DqvFieldAction0212999c::start()
{
    position_ = *unkfunc_dqv_ov005_02130e54()->castle_.getPosition();
    count_ = 0;
    state_ = 0;
    speed_.set(0, 0, 0);
    unkfunc_dqv_ov005_02130e54()->unkVirtual_28();
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(5);
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
}

THUMB int DqvFieldAction0212999c::unkvirt_10()
{
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    if (DqvFieldAction::unkvirt_10() == 0 || blockType_[8] == 7) {
        return 0;
    }
    // the castle needs the tiles on every side
    dss::Fix32Vector3 pos(position_);
    position_.vx.value += 0x10000;
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(position_.vx.value / 0x10000, position_.vy.value / 0x10000, blockType_);
    if (DqvFieldAction::unkvirt_10() == 0) {
        position_ = pos;
        return 0;
    }
    position_.vx.value -= 0x20000;
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(position_.vx.value / 0x10000, position_.vy.value / 0x10000, blockType_);
    if (DqvFieldAction::unkvirt_10() == 0) {
        position_ = pos;
        return 0;
    }
    position_.vy.value -= 0x10000;
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(position_.vx.value / 0x10000, position_.vy.value / 0x10000, blockType_);
    if (DqvFieldAction::unkvirt_10() == 0) {
        position_ = pos;
        return 0;
    }
    position_.vy.value += 0x10000;
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(position_.vx.value / 0x10000, position_.vy.value / 0x10000, blockType_);
    if (DqvFieldAction::unkvirt_10() == 0) {
        position_ = pos;
        return 0;
    }
    position_ = pos;
    if (fld::FieldStage::getSingleton()->getFieldData()->unkfunc_dqv_0212f56c(position_, 0x20, 0x20) != -1) {
        return 0;
    }
    position_ = pos;
    return 1;
}

THUMB void DqvFieldAction0212999c::execMove()
{
    balloonMove(speedRate_, speedRate_, -1);
    if (fld::FieldStage::getSingleton()->getFieldData()->unkfunc_dqv_0212f56c(positionN_, 0x38, 0x38) == 0x27) {
        positionN_ = position_;
    }
    position_ = positionN_;
}
