// Dragon Quest V: not in DQIV. The world map's carrier 2 (Thumb, ov005): part 1's
// trigger for a carried player (move types past the ship), and move type 6, the
// player riding carrier 2 (the manager's getCarrier(2)): it rises over 8 frames,
// flies on DqvFieldAction's helpers at 3.0 / 2.0 times speedRate_, and lands where
// canGetOff lets it. Its statics: DqvFieldAction's collSE_ is this file's.
#pragma ipa file
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldPlayerDoku.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/NormalControl.hpp"

int DqvFieldAction::collSE_;

THUMB int DqvFieldTrigger021292f0::check()
{
    if (unkfunc_dqv_ov005_02130e54()->player_.getMoveType() == 0
     || unkfunc_dqv_ov005_02130e54()->player_.getMoveType() == 1) {
        return 0;
    }
    return 1;
}

THUMB int DqvFieldTrigger021292f0::isEnd()
{
    return 1;
}

THUMB void DqvFieldTrigger021292f0::start()
{
    unkfunc_dqv_020444bc();
}

THUMB int DqvFieldAction02129324::setup()
{
    state_ = 0;
    count_ = 0;
    speedRate_.value = 0x1000;
    return -1;
}

THUMB void DqvFieldAction02129324::execute()
{
    switch (state_) {
    case 3: {
        window::g_NormalControl.execute();
        execMove();
        dss::Fix32Vector3 pos(position_);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setPosition(pos);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setRotate(dirIdx_);
        break;
    }
    case 0: {
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setPosition(position_);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setRotate(dirIdx_);
        if (unkfunc_dqv_ov005_02130e54()->party_.s_moveType == 2) {
            break;
        }
        unkfunc_dqv_ov005_02130e54()->unkVirtual_24();
        count_ = 0;
        unkfunc_dqv_ov005_02130e54()->partyDraw_.partyCharacter_[0].setShadowFlag(0);
        dss::Fix32Vector3 pos(position_);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setPosition(pos);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setRotate(dirIdx_);
        g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)3;
        step_ = 0;
        SoundManager::play(0x11, 5);
        state_ = 1;
        break;
    }
    case 1:
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setPosition(position_);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setRotate(dirIdx_);
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setHigh(step_ * 6 / 8);
        unkfunc_dqv_ov005_02130e54()->setUnk1020(step_ * 12 / 8);
        step_++;
        if (step_ >= 8) {
            state_ = 2;
            step_ = 0;
        }
        break;
    case 4:
        unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setHigh(6 - step_ * 6 / 8);
        unkfunc_dqv_ov005_02130e54()->setUnk1020(12 - step_ * 12 / 8);
        step_++;
        if (step_ >= 8) {
            state_ = 5;
            step_ = 0;
        }
        break;
    case 5:
        unkfunc_dqv_ov005_02130e54()->partyDraw_.partyCharacter_[0].setShadowFlag(1);
        state_ = 6;
        count_ = 0;
        break;
    }
}

THUMB int DqvFieldAction02129324::update()
{
    switch (state_) {
    case 2:
        FieldPlayerDoku::getSingleton()->clear();
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        state_ = 3;
        break;
    case 3:
        if (checkGetOffButton() == 1) {
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
            state_ = 4;
            count_ = 0;
            SoundManager::stopBgm(0x14);
        }
        break;
    case 6:
        if (count_ > 10) {
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
            unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
            unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 0;
            unkfunc_dqv_ov005_02130e54()->unkVirtual_14();
            SoundManager::fieldPlay(7);
            return 0;
        }
        break;
    }
    count_++;
    return -1;
}

THUMB int DqvFieldAction02129324::canGetOff()
{
    if (unkfunc_dqv_ov005_02130e54()->isNearCastle() == 1) {
        return 0;
    }
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    if (unkvirt_10() == 1) {
        fld::FieldStage::getSingleton()->unkfunc_dqv_02133574(blkX, blkY, &fieldCollInfo_);
        setCollLines(blkX, blkY, 1, 1);
        if ((collFlag_[0] == 0 && fieldCollInfo_.collLine[0] > position_.vy)
         || (collFlag_[1] == 0 && fieldCollInfo_.collLine[1] < position_.vx)
         || (collFlag_[2] == 0 && fieldCollInfo_.collLine[2] < position_.vy)
         || (collFlag_[3] == 0 && fieldCollInfo_.collLine[3] > position_.vx)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

THUMB void DqvFieldAction02129324::start()
{
    count_ = 0;
    state_ = 0;
    SoundManager::stopBgm(0x14);
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(6);
    unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 1;
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    unkfunc_dqv_ov005_02130e54()->party_.unkfunc_dqv_0213064c();
    unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setPosition(position_);
    unkfunc_dqv_ov005_02130e54()->getCarrier(2)->setRotate(dirIdx_);
}

THUMB void DqvFieldAction02129324::execMove()
{
    move_ = 0;
    dss::Fix32Vector3 oldPos(position_);
    dss::Fix32 speed = unk_02136364 * speedRate_;
    dss::Fix32 xSpd = unk_0213638c * speedRate_;
    dss::Fix32 ySpd = unk_02136388 * speedRate_;
    move(speed, xSpd, ySpd);
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133574(blkX, blkY, &fieldCollInfo_);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    dss::Fix32Vector3 vec = positionN_ - oldPos;
    unkfunc_dqv_0212b0c8(blkX, blkY);
    if (oldPos != positionN_) {
        dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
        collSE_ = 1;
    } else if (move_ == 1 && collSE_ == 1) {
        collSE_ = 0;
    }
    int id;
    int index = fld::FieldStage::getSingleton()->getSearchSymbolAttach(positionN_, &id);
    if (index >= 0) {
        switch (id + 14) {
        case 14:
        case 0x2d:
        case 0x2e:
        case 0x2f:
            break;
        default: {
            dss::Fix32Vector3 symPos = fld::FieldStage::getSingleton()->getSymbolPosition(index);
            if ((symPos - positionN_) * (positionN_ - position_) > dss::Fix32(0L)) {
                positionN_ = position_;
            }
            break;
        }
        }
    }
    position_ = positionN_;
}

THUMB int DqvFieldAction02129324::unkvirt_10()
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

THUMB int DqvFieldAction02129324::unkvirt_14()
{
    return 0;
}
