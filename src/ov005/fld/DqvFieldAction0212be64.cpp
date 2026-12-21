// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldPlayer.cpp, changed to
// DQV's (Thumb, ov005). Three of the world map player's move types, cut out of
// DQIV's FieldPlayer: 2, a move by gMoveToTarget (with an effect every 24 pixels);
// 1, the ship (DQIV's shipExec and checkGetDownShip; DQV has two ships, getting off
// takes 16 frames against a shore); 0, the walk (walkExec, walkCollision,
// checkShip, playerSearch). The helpers and statics are DqvFieldAction's
// (DqvFieldAction.cpp).
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/fld/FieldSymbolManager.hpp"
#include "ov001/fld/FieldPlayerDoku.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/StageLink.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageStatus.hpp"

#ifndef NONMATCHING
#endif

THUMB int DqvFieldAction0212be64::setup()
{
    unk_18 = -1;
    unk_1c.set(0, 0, 0);
    unk_10 = 0;
    return -1;
}

THUMB void DqvFieldAction0212be64::execute()
{
    gMoveToTarget.execute();
    switch (gMoveToTarget.nextAction_) {
    case 1:
    case 2:
        if (position_ == gMoveToTarget.target_) {
            unkfunc_dqv_ov005_02130e54()->partyDraw_.partyCharacter_[0].setShadowFlag(1);
        }
        break;
    case 0:
        for (int i = 0; i < unkfunc_dqv_ov005_02130e54()->partyDraw_.countReal_; i++) {
            DqvFieldUnk02130e54* mgr = unkfunc_dqv_ov005_02130e54();
            if ((gMoveToTarget.moveVec_ * 2).lengthsq() > (gMoveToTarget.startPos_ - mgr->party_.getMemberPosition(i)).lengthsq()) {
                unkfunc_dqv_ov005_02130e54()->partyDraw_.partyCharacter_[i].setShadowFlag(0);
            }
        }
        break;
    }
    if (gMoveToTarget.nextAction_ == 0) {
        if (unk_1c.vy.value == 0) {
            if (g_VramTransfer.unk_08 >= 0x1000) {
                unk_14 = 1;
            } else {
                unk_14 = 0;
            }
        }
        if (g_cmnPartyInfo.rideOnType_ != cmn::RIDE_ON_SHIP_IKADA && unk_14 != 0) {
            if (unk_1c.vy.value % 0x18000 == 0) {
                DqvFieldUnk02134da0::getSingleton()->startEffect(0x39e, dss::Fix32Vector3(unk_1c));
            }
            unk_1c.vy.value -= 0x2000;
        }
    }
}

THUMB int DqvFieldAction0212be64::update()
{
    int ret = gMoveToTarget.update();
    unkfunc_dqv_ov005_02130e54()->flagMapLink_ = 1;
    switch (ret) {
    case 1:
        if (unk_10 == 10) {
            unkfunc_dqv_ov005_02130e54()->party_.setBashaArray(g_Stage.isBashaEnable());
            unkfunc_dqv_ov005_02130e54()->party_.unkfunc_dqv_02035d18(g_cmnPartyInfo.position_, g_cmnPartyInfo.dirIdx_);
            unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_02131e24(1);
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
            FieldSystem::getSingleton()->cameraLock_ = 0;
            unkfunc_dqv_ov005_02130e54()->flagMapLink_ = 1;
            unkfunc_dqv_ov005_02130e54()->unk_1018 = 0;
            return 0;
        }
        unk_10++;
        break;
    case 0:
        g_cmnPartyInfo.unkfunc_dqv_020154f4(3);
        data_020a10f8.setRuraLink();
        g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        break;
    case 2:
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0xb);
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        unkfunc_dqv_ov005_02130e54()->flagMapLink_ = 0;
        break;
    }
    return -1;
}

THUMB int DqvFieldAction0212be64::unkfunc_dqv_0212c0c4(int kind)
{
    dss::Fix32 rise(0x64000);
    dss::Fix32 rise2(0xc8000);
    dss::Fix32 ofs(0x7000);
    dss::Fix32 speed(0x3000);
    dss::Fix32 speed2(0x4000);
    static const dss::Fix32 s_unk(0x3c000);
    dss::Fix32Vector3 target;
    switch (kind) {
    case 0:
        target = position_;
        target.vy -= rise2;
        gMoveToTarget.setAction(position_, target, speed2, 1, 0, 0);
        FieldSystem::getSingleton()->setLookAtPos(position_);
        unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 1;
        unkfunc_dqv_ov005_02130e54()->setUnkFf4(position_);
        SoundManager::playSe(0x23b, 0);
        break;
    case 1:
        if ((StageLink::getFieldSymbolIndex() & 0xfff) != 0x5c) {
            position_.vy += ofs;
        }
        target = position_;
        position_.vy -= rise;
        unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
        gMoveToTarget.setAction(position_, target, speed, 1, 0, 1);
        FieldSystem::getSingleton()->setLookAtPos(target);
        unkfunc_dqv_ov005_02130e54()->party_.setBashaArray(0);
        unkfunc_dqv_ov005_02130e54()->unk_ff4 = target;
        unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_02131e24(0);
        break;
    case 2:
        target = position_;
        position_.vy -= rise;
        unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
        gMoveToTarget.setAction(position_, target, speed, 0, 0, 2);
        FieldSystem::getSingleton()->setLookAtPos(target);
        unkfunc_dqv_ov005_02130e54()->party_.setBashaArray(0);
        unkfunc_dqv_ov005_02130e54()->unk_ff4 = target;
        unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_02131e24(0);
        SoundManager::playSe(0x23b, 0);
        break;
    }
    unkfunc_dqv_ov005_02130e54()->unk_1018 = 1;
    FieldSystem::getSingleton()->cameraLock_ = 1;
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    unkfunc_dqv_ov005_02130e54()->flagMapLink_ = 1;
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(2);
    return -1;
}

THUMB int DqvFieldAction0212be64::unkvirt_14()
{
    return 0;
}

THUMB int DqvFieldAction0212c354::setup()
{
    state_ = 0;
    if (g_cmnPartyInfo.rideOnType_ == cmn::RIDE_ON_SHIP_IKADA) {
        unkfunc_dqv_ov005_02130e54()->setShipRide(g_cmnPartyInfo.unk_94[0], 1);
        unkfunc_dqv_ov005_02130e54()->partyDraw_.setDrawNone();
        unkfunc_dqv_ov005_02130e54()->setShipPos(g_cmnPartyInfo.unk_94[0], position_);
        state_ = 3;
        return 1;
    }
    return -1;
}

THUMB void DqvFieldAction0212c354::execute()
{
    switch (state_) {
    case 1:
    case 2:
        gMoveToTarget.execute();
        break;
    case 3:
        sail();
        break;
    }
}

THUMB void DqvFieldAction0212c354::boardShip()
{
    dss::Fix32Vector3 shipPos(*unkfunc_dqv_ov005_02130e54()->getShipPos(g_cmnPartyInfo.unk_94[0]));
    unkfunc_dqv_ov005_02130e54()->party_.unk_34 = 1;
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    gMoveToTarget.setAction(position_, shipPos, Speed, 1, 0, 3);
    dss::Fix32Vector3 vec = shipPos - position_;
    dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
    unk_18 = 0;
    SoundManager::stopBgm(0x14);
    state_ = 1;
}

THUMB void DqvFieldAction0212c354::rideShip()
{
    state_ = 3;
    dss::Fix32Vector3 pos(unkfunc_dqv_ov005_02130e54()->getPosition());
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(1);
    unkfunc_dqv_ov005_02130e54()->setShipPos(1, pos);
    unkfunc_dqv_ov005_02130e54()->partyDraw_.setDrawNone();
    unkfunc_dqv_ov005_02130e54()->setShipRide(1, 1);
    fld::FieldStage::getSingleton()->unk_2878 = 1;
    g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_SHIP_IKADA;
    g_cmnPartyInfo.unk_94[0] = 1;
}

// The manager of the first call goes into a local: that keeps the ship's offset
// (ship * 0xF4) after the call, where DQV computes it (docs/DECOMP.md).
THUMB void DqvFieldAction0212c354::sail()
{
    int ship = g_cmnPartyInfo.unk_94[0];
    move(Speed, xSpeed, ySpeed);
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_021334e0(blkX, blkY, &fieldCollInfo_);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    setCollLines(blkX, blkY, 1, 1);
    dss::Fix32Vector3 next(positionN_);
    dss::Fix32Vector3 vec(0, 0, 0);
    switch (dirIdx_) {
    case DIR_8_RD:
    case DIR_8_DD:
    case DIR_8_LD:
        vec.vy.value = 0x1000;
        next += vec * 24;
        break;
    case DIR_8_UU:
    case DIR_8_RU:
    case DIR_8_LU:
        vec.vy.value = -0x1000;
        next += vec * 4;
        break;
    }
    if (fld::FieldStage::getSingleton()->getFieldData()->unkfunc_dqv_0212f628(next, 0) != -1) {
        positionN_ = position_;
    }
    FieldPlayerInfo fldPlayerInfo = { position_, positionN_, dirIdx_ };
    FieldActionCalculate::playerFixMove(&fldPlayerInfo, &fieldCollInfo_, blkX, blkY, Speed);
    positionN_ = fldPlayerInfo.nextPos;
    FieldPlayerDoku::getSingleton()->setBlockAttr(blockType_[8]);
    unk_14 = 0;
    if (position_ != positionN_) {
        unk_14 = 1;
    }
    FieldPlayerDoku::getSingleton()->checkDokuDamage(position_, positionN_);
    position_ = positionN_;
    DqvFieldUnk02130e54* mgr = unkfunc_dqv_ov005_02130e54();
    mgr->ship_[ship].setPosition(position_);
    unkfunc_dqv_ov005_02130e54()->ship_[ship].setRotate(dirIdx_);
    data_020d4608[ship] = position_;
}


THUMB int DqvFieldAction0212c354::update()
{
    int ship = g_cmnPartyInfo.unk_94[0];
    int ret = -1;
    switch (state_) {
    case 1:
        unkfunc_dqv_ov005_02130e54()->flagMapLink_ = 1;
        if (gMoveToTarget.update() == 3) {
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
            unkfunc_dqv_ov005_02130e54()->partyDraw_.setDrawNone();
            g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_SHIP_IKADA;
            state_ = 3;
            unkfunc_dqv_ov005_02130e54()->ship_[ship].ride_ = 1;
            fld::FieldStage::getSingleton()->fieldData.pause_ = 0;
            unkfunc_dqv_02045638()->unk_08 = 0;
            SoundManager::play(9, 5);
            unk_14 = 0;
        }
        break;
    case 2:
        if (gMoveToTarget.update() == 0) {
            g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
            unkfunc_dqv_ov005_02130e54()->party_.setBashaArray(1);
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
            fld::FieldStage::getSingleton()->fieldData.pause_ = 0;
            unkfunc_dqv_02045638()->unk_08 = 0;
            SoundManager::fieldPlay(7);
            ret = 0;
        }
        break;
    case 3:
        if (checkGetDownShip(position_.vx.value / 0x10000, position_.vy.value / 0x10000, dirIdx_) == 1) {
            unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
            state_ = 2;
            unkfunc_dqv_ov005_02130e54()->partyDraw_.resetDrawCount();
            unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
            unkfunc_dqv_ov005_02130e54()->setShipPos(ship, position_);
            fld::FieldStage::getSingleton()->fieldData.pause_ = 1;
            unkfunc_dqv_02045638()->unk_08 = 1;
            unkfunc_dqv_ov005_02130e54()->ship_[ship].ride_ = 0;
            unkfunc_dqv_ov005_02130e54()->party_.setBashaArray(0);
            SoundManager::stopBgm(0x14);
        }
        break;
    }
    return ret;
}

THUMB int DqvFieldAction0212c354::unkvirt_14()
{
    return 0;
}

THUMB int DqvFieldAction0212c354::checkGetDownShip(int blkX, int blkY, int dirIdx)
{
    int ship = g_cmnPartyInfo.unk_94[0];
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133668(blkX, blkY, &fieldCollInfo_);
    dss::Fix32Vector3 dir = FieldActionCalculate::getVector3ByDir8(dirIdx);
    int targetBlkX = (positionN_.vx.value + dir.vx.value * 10) / 0x10000;
    int targetBlkY;
    if (dir.vy <= 0L) {
        targetBlkY = (positionN_.vy.value + dir.vy.value * 10) / 0x10000;
    } else {
        targetBlkY = (positionN_.vy.value + dir.vy.value * 7) / 0x10000;
    }
    if (blockType_[dirIdx] != 7) {
        unk_18 = 0;
        return 0;
    }
    if (dirIdx % 2 != 0) {
        unk_18 = 0;
        return 0;
    }
    if (fieldCollInfo_.blockColl[dirIdx] == 1) {
        dss::Fix32Vector3 target(positionN_);
        if (dir.vx < 0L) {
            target.vx.value = targetBlkX * 0x10000 - dir.vx.value * 9;
        } else if (dir.vx > 0L) {
            target.vx.value = dir.vx.value * 9 + targetBlkX * 0x10000;
        }
        if (dir.vy < 0L) {
            target.vy.value = targetBlkY * 0x10000 - dir.vy.value * 9;
        } else if (dir.vy > 0L) {
            target.vy.value = dir.vy.value * 9 + targetBlkY * 0x10000;
        }
        int x = target.vx.value / 0x10000;
        int y = target.vy.value / 0x10000;
        if (fld::FieldStage::getSingleton()->getBlockAttr2(x + 1, y) == 8) {
            if (x + 2 != blkX) {
                target.vx = (long)((x + 1) * 16 - 9);
            }
        } else if (fld::FieldStage::getSingleton()->getBlockAttr2(x - 1, y) == 8) {
            if (x - 2 != blkX) {
                target.vx = (long)(x * 16 + 9);
            }
        }
        if (fld::FieldStage::getSingleton()->getBlockAttr2(x, y + 1) == 8) {
            if (y + 2 != blkY) {
                target.vy = (long)((y + 1) * 16 - 9);
            }
        } else if (fld::FieldStage::getSingleton()->getBlockAttr2(x, y - 1) == 8) {
            if (y - 2 != blkY) {
                target.vy = (long)(y * 16 + 9);
            }
        }
        int attr = FieldActionCalculate::unkfunc_dqv_0212e0e0(target);
        dss::Fix32Vector3 vec = target - position_;
        vec.vz = 0L;
        if ((target - position_).lengthsq() > unk_02136360 * unk_02136360) {
            unk_18 = 0;
            return 0;
        }
        if (attr == 1) {
            gMoveToTarget.setAction(position_, target, Speed, 1, 0, 0);
            dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
            unkfunc_dqv_ov005_02130e54()->setShipRotate(ship, dirIdx_);
            if (dir_ == -1 || dir_ != prevDir_) {
                unk_18 = 0;
            } else {
                unk_18++;
            }
            if (unk_18 <= 15) {
                return 0;
            }
            return 1;
        }
    }
    unk_18 = 0;
    return 0;
}

THUMB dss::Fix32Vector3* DqvFieldAction0212c354::getShipPosition(int carrier)
{
    switch (state_) {
    case 1:
    case 2:
        return unkfunc_dqv_ov005_02130e54()->ship_[carrier].getPosition();
    case 3:
        if (carrier == g_cmnPartyInfo.unk_94[0]) {
            return &position_;
        }
        unkfunc_dqv_ov005_02130e54()->ship_[carrier].getPosition();
    }
    return unkfunc_dqv_ov005_02130e54()->ship_[carrier].getPosition();
}

THUMB int DqvFieldAction0212cc50::setup()
{
    unk_10 = 0;
    return -1;
}

THUMB void DqvFieldAction0212cc50::execute()
{
    move_ = 0;
    dss::Fix32Vector3 oldPos(position_);
    move(Speed, xSpeed, ySpeed);
    walkCollision();
    dss::Fix32Vector3 vec = positionN_ - oldPos;
    if (move_ == 1) {
        unk_10 = 1;
    }
    if (oldPos != positionN_) {
        dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
        collSE_ = 1;
    } else if (move_ == 1 && collSE_ == 1) {
        collSE_ = 0;
    }
    FieldPlayerDoku::getSingleton()->checkDokuDamage(position_, positionN_);
    position_ = positionN_;
}

THUMB void DqvFieldAction0212cc50::walkCollision()
{
    int blkX = position_.vx.value / 0x10000;
    int blkY = position_.vy.value / 0x10000;
    blockType_[8] = fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133668(blkX, blkY, &fieldCollInfo_);
    fld::FieldStage::getSingleton()->unkfunc_dqv_02133478(blkX, blkY, blockType_);
    unkfunc_dqv_0212b2e4(blkX, blkY);
    FieldPlayerDoku::getSingleton()->setBlockAttr(blockType_[8]);
}

THUMB int DqvFieldAction0212cc50::update()
{
    if (checkShip() == 1) {
        unkfunc_dqv_ov005_02130e54()->player_.ship_.boardShip();
        return 1;
    }
    return -1;
}

THUMB int DqvFieldAction0212cc50::unkvirt_14()
{
    dss::Fix32Vector3 unk_3c;
    dss::Fix32Vector3 unk_30;
    dss::Fix32Vector3 searchPos;
    searchPos = position_ + FieldActionCalculate::getVector3ByDir8(dirIdx_) * 20;
    int kanbanId = fld::FieldStage::getSingleton()->searchKanban(searchPos.vx.value, searchPos.vy.value, NULL);
    if (kanbanId != -1) {
        int below = 0;
        if (position_.vy < searchPos.vy) {
            below = 1;
        }
        if (FieldSymbolManager::getSingleton()->checkSymbol(kanbanId, below) == true) {
            return 1;
        }
    }
    return 0;
}

THUMB int DqvFieldAction0212cc50::checkShip()
{
    int ships[2] = { 0, 1 };
    if (unk_10 == 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        if (data_020d4718.unkfunc_dqv_0203268c(ships[i]) != 0) {
            dss::Fix32Vector3 vec;
            dss::Fix32Vector3 unk_64;
            dss::Fix32Vector3 shipPos(*unkfunc_dqv_ov005_02130e54()->ship_[i].getPosition());
            dss::Fix32 length[4];
            int blkX = shipPos.vx.value / 0x10000;
            int blkY = shipPos.vy.value / 0x10000;
            vec = shipPos - positionN_;
            if (searchObject(shipPos, shipSearchR) == true) {
                vec.vz = 0L;
                vec.normalize();
                dss::Fix32Vector3 playerDir = FieldActionCalculate::getVector3ByDir8(dirIdx_);
                if (vec * playerDir <= dss::Fix32(0xb50)) {
                    return 0;
                }
                if (fld::FieldStage::getSingleton()->getBlockAttr2(blkX, blkY) == 7) {
                    length[0] = shipPos.vy.value - (blkY << 16);
                    length[1] = ((blkX + 1) << 16) - shipPos.vx.value;
                    length[2] = ((blkY + 1) << 16) - shipPos.vy.value;
                    length[3] = shipPos.vx.value - (blkX << 16);
                    int temp = 0;
                    for (int j = 0; j < 4; j++) {
                        if (length[temp] > length[j]) {
                            temp = j;
                        }
                    }
                    switch (temp) {
                    case 0:
                        shipPos.vy.value = (blkY << 16) - 1000;
                        break;
                    case 1:
                        shipPos.vx.value = ((blkX + 1) << 16) + 1000;
                        break;
                    case 2:
                        shipPos.vy.value = ((blkY + 1) << 16) + 1000;
                        break;
                    case 3:
                        shipPos.vx.value = (blkX << 16) - 1000;
                        break;
                    }
                }
                g_cmnPartyInfo.unk_94[0] = i;
                FieldPlayerDoku::getSingleton()->clear();
                fld::FieldStage::getSingleton()->fieldData.pause_ = 1;
                unkfunc_dqv_02045638()->unk_08 = 1;
                return 1;
            }
        }
    }
    return 0;
}

