// Dragon Quest V: not in DQIV. The world map's carrier 4 (Thumb, ov005): move type 7,
// the player on carrier 4 (the manager's getCarrier(4)). It slides in (state_ 1),
// rises and zooms the view out (2-5, FieldStage::setOffset), flies on DqvFieldAction's
// balloon move, and lands on a circle round centerX_/centerY_ from the direction
// the manager's dirIdx_ gives (6, 7) before sliding off that way (8).
#pragma ipa file
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/fld/FieldPlayerDoku.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/NormalControl.hpp"
#include "nitro/fx/fx_trig.h"

const dss::Fix32 DqvFieldAction02129e60::s_cos45(0.7071067f);

THUMB int DqvFieldAction02129e60::setup()
{
    state_ = 0;
    step_ = 0;
    speedRate_.value = 0x1000;
    return -1;
}

THUMB void DqvFieldAction02129e60::execute()
{
    FieldCarrirerDraw* carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(4);
    switch (state_) {
    case 0:
        if (unkfunc_dqv_ov005_02130e54()->unkVirtual_20() != 0) {
            break;
        }
        carrier->setShadowFlag(0);
        carrier->setPosition(position_);
        if ((unsigned short)*unkfunc_dqv_ov005_02130e54()->dirIdx_ < 4) {
            carrier->setRotate(2);
        } else {
            carrier->setRotate(6);
        }
        step_ = 0;
        SoundManager::stopBgm(0x14);
        state_ = 1;
        return;
    case 1:
        carrier->setDisplayEnable(1);
        if (*unkfunc_dqv_ov005_02130e54()->dirIdx_ < 4) {
            carrier->unkvirt_18(step_ * 0xc0 / 0x78 - 0xc0, 0);
        } else {
            carrier->unkvirt_18(0xc0 - step_ * 0xc0 / 0x78, 0);
        }
        carrier->unkvirt_1c(0x30 - step_ * 0x30 / 0x78);
        step_++;
        if (step_ > 0x78) {
            unkfunc_dqv_ov005_02130e54()->unkVirtual_28();
            state_ = 4;
            step_ = 0;
            return;
        }
        break;
    case 2:
        state_ = 3;
    case 3:
        state_ = 4;
    case 5: {
        int step = step_;
        if (step * 2 / 3 < 0x5a) {
            fld::FieldStage::getSingleton()->setOffset(step / 3);
            carrier->unkvirt_1c(step_ / 3);
            step_++;
            execMove(dirIdx_);
        } else {
            window::g_NormalControl.execute();
            execMove(-1);
        }
        carrier->setPosition(position_);
        carrier->setRotate((unsigned short)dirIdx_);
        return;
    }
    case 6:
        switch (*unkfunc_dqv_ov005_02130e54()->dirIdx_) {
        case 0:
            centerX_ = position_.vx.value - 0x20000;
            centerY_ = position_.vy.value;
            angle_ = 0;
            break;
        case 1:
            centerX_ = position_.vx.value - (s_cos45.value << 5);
            centerY_ = position_.vy.value - (s_cos45.value << 5);
            angle_ = 0x2000;
            break;
        case 2:
            centerX_ = position_.vx.value;
            centerY_ = position_.vy.value - 0x20000;
            angle_ = 0x4000;
            break;
        case 3:
            centerX_ = position_.vx.value + (s_cos45.value << 5);
            centerY_ = position_.vy.value - (s_cos45.value << 5);
            angle_ = 0x6000;
            break;
        case 4:
            centerX_ = position_.vx.value + 0x20000;
            centerY_ = position_.vy.value;
            angle_ = 0x8000;
            break;
        case 5:
            centerX_ = position_.vx.value + (s_cos45.value << 5);
            centerY_ = position_.vy.value + (s_cos45.value << 5);
            angle_ = 0xa000;
            break;
        case 6:
            centerX_ = position_.vx.value;
            centerY_ = position_.vy.value + 0x20000;
            angle_ = 0xc000;
            break;
        default:
            centerX_ = position_.vx.value - (s_cos45.value << 5);
            centerY_ = position_.vy.value + (s_cos45.value << 5);
            angle_ = 0xe000;
            break;
        }
        state_ = 7;
        return;
    case 7: {
        fld::FieldStage::getSingleton()->setOffset((0x5a - (step_ << 12) / 0x1800) / 2);
        unkfunc_dqv_ov005_02130e54()->carrier4_.unkvirt_1c((0x5a - (step_ << 12) / 0x1800) / 2);
        unsigned int angle = (unsigned short)(angle_ + ((-step_ << 12) / 0x1800 << 16) / 0x5a);
        int sin = FX_SinIdx(angle);
        int cos = FX_CosIdx(angle);
        int y = centerY_ + (sin << 5);
        int x = centerX_ + (cos << 5);
        position_.vx.value = x;
        position_.vy.value = y;
        carrier->setPosition(position_);
        carrier->setRotate((angle << 3) >> 16);
        step_++;
        if ((step_ << 12) / 0x1800 > 0x5a) {
            state_ = 8;
            step_ = 0;
            unk_1c = 0;
            unk_20 = 0;
            return;
        }
        break;
    }
    case 8:
        unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
        unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 0;
        unkfunc_dqv_ov005_02130e54()->unkVirtual_14();
        carrier->setDisplayEnable(1);
        switch (*unkfunc_dqv_ov005_02130e54()->dirIdx_) {
        case 0:
            unk_1c = 0;
            unk_20 = -(step_ * balSpeed.value) / 0x1000;
            break;
        case 1:
            unk_1c = step_ * balXSpeed.value / 0x1000;
            unk_20 = -(step_ * balYSpeed.value) / 0x1000;
            break;
        case 2:
            unk_1c = step_ * balSpeed.value / 0x1000;
            unk_20 = 0;
            break;
        case 3:
            unk_1c = step_ * balXSpeed.value / 0x1000;
            unk_20 = step_ * balYSpeed.value / 0x1000;
            break;
        case 4:
            unk_1c = 0;
            unk_20 = step_ * balYSpeed.value / 0x1000;
            break;
        case 5:
            unk_1c = -(step_ * balXSpeed.value) / 0x1000;
            unk_20 = step_ * balYSpeed.value / 0x1000;
            break;
        case 6:
            unk_1c = -(step_ * balSpeed.value) / 0x1000;
            unk_20 = 0;
            break;
        default:
            unk_1c = -(step_ * balXSpeed.value) / 0x1000;
            unk_20 = -(step_ * balYSpeed.value) / 0x1000;
            break;
        }
        carrier->setRotate(*unkfunc_dqv_ov005_02130e54()->dirIdx_);
        carrier->unkvirt_18(unk_1c, unk_20);
        carrier->unkvirt_1c(step_ * 0x30 / 0x50);
        step_++;
        if (step_ > 0x50) {
            state_ = 9;
            step_ = 0;
            return;
        }
        if (step_ == 0x32) {
            SoundManager::stopBgm(0x14);
        }
        break;
    }
}

THUMB int DqvFieldAction02129e60::update()
{
    switch (state_) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        SoundManager::play(0x11, 5);
        state_ = 5;
        break;
    case 5:
        if (FieldSystem::getSingleton()->part9_.isLocked() == 1) {
            return -1;
        }
        if (fld::FieldStage::getSingleton()->getSearchSymbolAttach(position_, NULL) == 0x27) {
            break;
        }
        if (checkGetOffButton() == 1) {
            state_ = 6;
            step_ = 0;
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
        }
        break;
    case 6:
    case 7:
    case 8:
        break;
    case 9:
        unkfunc_dqv_ov005_02130e54()->carrier4_.setDisplayEnable(0);
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        fld::FieldStage::getSingleton()->setOffset(0);
        SoundManager::fieldPlay(7);
        return 0;
    }
    step_++;
    return -1;
}

THUMB void DqvFieldAction02129e60::start()
{
    step_ = 0;
    state_ = 0;
    speed_.set(0, 0, 0);
    unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 1;
    unkfunc_dqv_ov005_02130e54()->unkVirtual_1c();
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    SoundManager::playSe(0x16b, 0);
    FieldPlayerDoku::getSingleton()->clear();
}

THUMB void DqvFieldAction02129e60::start2()
{
    step_ = 0x5a;
    fld::FieldStage::getSingleton()->setOffset(step_ / 2);
    unkfunc_dqv_ov005_02130e54()->carrier4_.unkvirt_1c(step_ / 2);
    unkfunc_dqv_ov005_02130e54()->carrier4_.setDisplayEnable(1);
    unkfunc_dqv_ov005_02130e54()->carrier4_.setShadowFlag(0);
    unkfunc_dqv_ov005_02130e54()->unkVirtual_28();
    state_ = 5;
}

THUMB void DqvFieldAction02129e60::execMove(int dirIdx)
{
    if (FieldSystem::getSingleton()->part9_.isLocked() == 1) {
        return;
    }
    dss::Fix32 speed(0x1800);
    dss::Fix32 diagSpeed(0x14cd);
    balloonMove(speed, diagSpeed, dirIdx);
    position_ = positionN_;
}

THUMB int DqvFieldAction02129e60::unkvirt_10()
{
    if (unkfunc_dqv_ov005_02130e54()->isNearCastle() == 1) {
        return 0;
    }
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    return DqvFieldAction::unkvirt_10();
}

THUMB int DqvFieldAction02129e60::unkvirt_14()
{
    return 0;
}
