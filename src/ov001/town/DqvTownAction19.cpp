// Dragon Quest V: not in DQIV. TownPlayerAction's action 19: riding a minecart on rails
// (include/ov000/town/TownPlayerAction.hpp). The cart runs from rail point to rail point;
// points can shake the camera, throw a switch, raise dust or sparks, jump the cart over a
// gap, and the last point of a line can lead to another map, where the ride goes on.
#pragma ipa file
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on  // (TownPlayerManager's inline virtuals, generated here, are Thumb)
#include "ov000/town/TownPlayerManager.hpp"

static const dss::Fix32 s_speed(0x200);
static const dss::Fix32 s_endSpeed(0x266);
static const dss::Fix32 s_unk_02150714(0x333);
static const dss::Fix32 s_jumpSpeed(0xc);
static const dss::Fix32 s_jumpLength(0x4000);
static const dss::Fix32 s_unk_02150708(0x168f);

THUMB int DqvTownAction19::setup()
{
    state_ = 0;
    frame_ = 0;
    index_ = 0;
    prevIndex_ = 0;
    uid_ = 0;
    unk_d38 = 0;
    switchState_ = 0;
    objUid_ = 0x1f5;
    moveUid_ = 0;
    moveIndex_ = 0;
    movePrev_ = 0;
    unk_d38 = 0;
    seBrake_ = 0;
    seRoll_ = 0;
    seRun_ = 0;
    unk_da8 = 0;
    unk_dac = 0;
    unk_04.unkfunc_dqv_0212b204();
    if (g_cmnPartyInfo.unk_a0 == 0x12) {
        TownPlayerManager::getSingleton()->setRemote(1);
        uid_ = g_cmnPartyInfo.unk_e4[1];
        unkfunc_dqv_0212a8d8();
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        unk_da8 = 1;
        if (unk_04.getRecord(index_)->flag_.check(0x80) == 1) {
            int id = unkfunc_dqv_0212a63c();
            dss::Fix32Vector3 pos = position_;
            pos.vy.value += 0x5dc;
            riseupId_ = TownRiseupManager::getSingleton()->setupSprite(id, pos, 2, 0);
            unk_dac = 1;
        } else if (unk_04.getRecord(index_)->flag_.check(0x400) == 1) {
            unk_dac = 1;
        }
        return ACTION_TYPE_DQV_19;
    }
    return -1;
}

THUMB void DqvTownAction19::execute()
{
    dss::Fix32 speed(8);
    dss::Fix32Vector3 oldPos = position_;
    dss::Fix32 unused;
    switch (state_) {
    case 0:
        break;
    case 1:
        gMoveToTarget.execute();
        break;
    case 2: {
        gMoveToTarget.execute();
        position_.vy += TownPlayerAction::collR;
        TownStageManager::getSingleton()->characterColl(oldPos, position_, TownPlayerAction::collR, &position_, 2);
        TownStageManager::getSingleton()->setMapUidPosFX32(uid_, position_);
        unk_04.unkfunc_dqv_0212b8d8(uid_)->setPos(position_);
        if (unk_04.records_[index_].flag_.check(0x80) == 1) {
            dss::Fix32Vector3 pos = position_;
            if (!TownRiseupManager::getSingleton()->isUsed(riseupId_)) {
                int id = unkfunc_dqv_0212a63c();
                riseupId_ = TownRiseupManager::getSingleton()->setupSpriteNear(id, pos, 0, 0);
            }
            if (reverse_ == 1) {
                pos.vy.value += 0x7d0;
            }
            TownRiseupManager::getSingleton()->setRiseupPosition(riseupId_, pos);
        }
        break;
    }
    case 3: {
        gMoveToTarget.execute();
        int frames = frames_;
        int frame = frame_;
        if (frame <= frames) {
            position_.vy += speed * -1 * 4 * frame * frame + speed * 4 * frames * frame;
        } else if (frame == frames + 1) {
            SoundManager::playSe(0x49a, 0);
        }
        break;
    }
    case 4:
        gMoveToTarget.execute();
        position_ += dir_ * -1 * frame_ * frame_;
        TownStageManager::getSingleton()->setMapUidPosFX32(uid_, position_);
        break;
    case 5:
        position_ += dir_ * frame_ * frame_;
        TownStageManager::getSingleton()->setMapUidPosFX32(uid_, position_);
        break;
    case 8: {
        gMoveToTarget.execute();
        TownStageManager::getSingleton()->setMapUidPosFX32(uid_, position_);
        unk_04.unkfunc_dqv_0212b8d8(uid_)->setPos(position_);
        dss::Fix32Vector3 rot(0, 0, 0);
        rot.vy.value = TownPlayerManager::getSingleton()->party_.getMemberDirIdx(1) + 0x4000;
        TownStageManager::getSingleton()->setMapUidRot(objUid_, rot);
        TownPlayerManager* manager = TownPlayerManager::getSingleton();
        TownStageManager::getSingleton()->setMapUidPosFX32(objUid_, manager->party_.getMemberPosition(1));
        break;
    }
    }
}

THUMB void DqvTownAction19::unkVirtual_0c()
{
    if (seRoll_ == 1) {
        SoundManager::stopSeWithIndex(0x47b, 0);
    }
    if (seBrake_ == 1) {
        SoundManager::stopSeWithIndex(0x47d, 0);
    }
    if (seRun_ == 1) {
        SoundManager::stopSeWithIndex(0x47a, 0);
    }
}

THUMB void DqvTownAction19::unkfunc_dqv_0212a340()
{
    if (unk_04.records_[index_].flag_.check(1) == 1) {
        state_ = 6;
        TownCamera::getSingleton()->setCameraLock(1);
        TownCamera::getSingleton()->setShake(2, 4);
        SoundManager::playSe(0x47c, 0);
        frame_ = 0;
    }
    if (unk_04.getRecord(index_)->flag_.check(0x80) == 1) {
        int id = unkfunc_dqv_0212a63c();
        dss::Fix32Vector3 pos = position_;
        pos.vy.value += 0x5dc;
        riseupId_ = TownRiseupManager::getSingleton()->setupSprite(id, pos, 2, 0);
        if (seRoll_ == 0) {
            SoundManager::playSe(0x47b, 0);
            seRoll_ = 1;
        }
    } else if (unk_04.getRecord(index_)->flag_.check(0x400) == 1) {
        if (seRoll_ == 0) {
            SoundManager::playSe(0x47b, 0);
            seRoll_ = 1;
        }
    } else if (seRoll_ == 1) {
        SoundManager::stopSeWithIndex(0x47b, 0);
        seRoll_ = 0;
    }
    if (unk_04.records_[prevIndex_].flag_.check(2) == 1) {
        jump_ = 1;
    }
    switch (switchState_) {
    case 0:
        if (unk_04.getRecord(prevIndex_)->flag_.check(4) == 1
            && data_020f0b2c.isUid(unk_04.getRecord(prevIndex_)->uid_)) {
            unk_04.getRecord(prevIndex_)->unkfunc_dqv_0212b1c4();
            switchState_ = 1;
        }
        break;
    case 1:
        data_020f0b2c.change(1);
        switchState_ = 2;
        break;
    case 2:
        if (unk_04.getRecord(prevIndex_)->flag_.check(4) == 1) {
            unk_04.getRecord(prevIndex_)->unkfunc_dqv_0212b1c4();
            switchState_ = 0;
        }
        break;
    }
    if (unk_04.records_[index_].flag_.check(8) == 1) {
        dust_++;
        if (dust_ >= 2) {
            switch ((short)((dirIdx_ + (dirIdx_ > 0 ? 0x1000 : -0x1000)) / 0x2000)) {
            case 0:
                dust_ = 0x3a0;
                break;
            case 2:
                dust_ = 0x3a1;
                break;
            case 4:
            case -4:
                dust_ = 0x39f;
                break;
            case -2:
                dust_ = 0x3a2;
                break;
            case 3:
                dust_ = 0x3a4;
                break;
            case -1:
                dust_ = 0x3a3;
                break;
            case -3:
            case 1:
                break;
            }
            TownRiseupManager::getSingleton()->setupSpriteNear(dust_, position_, 0, 0);
            dust_ = 0;
        }
    }
}

THUMB int DqvTownAction19::unkfunc_dqv_0212a63c()
{
    int id = 0x39f;
    reverse_ = 0;
    switch ((short)((dirIdx_ + (dirIdx_ > 0 ? 0x1000 : -0x1000)) / 0x2000)) {
    case 4:
    case -4:
        id = 0x3a0;
        reverse_ = 1;
        break;
    case -2:
        id = 0x3a1;
        break;
    case 0:
        id = 0x39f;
        break;
    case 2:
        id = 0x3a2;
        break;
    case -3:
        id = 0x3a3;
        reverse_ = 1;
        break;
    case 1:
        id = 0x3a4;
        break;
    case -1:
    case 3:
        break;
    }
    return id + 0xd;
}

THUMB int DqvTownAction19::unkfunc_dqv_0212a6d0()
{
    if (jump_ == 1) {
        dss::Fix32Vector3 target;
        unk_04.unkfunc_dqv_0212b798(unk_04.unkfunc_dqv_0212b640(index_, prevIndex_), position_, target);
        dir_ = target - position_;
        dir_.normalize();
        target = position_ + dir_ * s_jumpLength;
        gMoveToTarget.setAction(position_, target, s_speed, 0, 1, 9);
        dir_ *= s_jumpSpeed;
        state_ = 4;
        jump_ = 0;
        frame_ = 0;
        return 1;
    }
    return 0;
}

THUMB void DqvTownAction19::unkfunc_dqv_0212a7b0(int uid, int index, int prev)
{
    int next = unk_04.unkfunc_dqv_0212b640(index, prev);
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 target;
    pos = unk_04.unkfunc_dqv_0212b8d8(uid)->pos_;
    unk_04.unkfunc_dqv_0212b798(next, pos, target);
    movePrev_ = index;
    moveIndex_ = next;
    moveUid_ = uid;
    unk_d3c.setActionMove(pos, target);
    unk_d3c.setMoveSpeed(s_speed);
    unk_d8c = pos;
    unk_d38 = 1;
}

THUMB void DqvTownAction19::unkfunc_dqv_0212a844()
{
    unk_d3c.execMove(unk_d8c);
    TownStageManager::getSingleton()->setMapUidPosFX32(moveUid_, unk_d8c);
    unk_04.unkfunc_dqv_0212b8d8(moveUid_)->setPos(unk_d8c);
    if (unk_d3c.moveUpdate() == 1) {
        if (unk_04.unkfunc_dqv_0212b640(moveIndex_, movePrev_) != 999) {
            unkfunc_dqv_0212a7b0(moveUid_, moveIndex_, movePrev_);
        } else {
            unk_d38 = 0;
            moveUid_ = 0;
            SoundManager::stopSeWithIndex(0x47a, 0);
        }
    }
}

THUMB void DqvTownAction19::unkfunc_dqv_0212a8d8()
{
    state_ = 2;
    dss::Fix32Vector3 target;
    index_ = unk_04.unkfunc_dqv_0212b910(position_);
    int next = unk_04.unkfunc_dqv_0212b640(index_, 999);
    unk_04.unkfunc_dqv_0212b798(next, position_, target);
    gMoveToTarget.setAction(position_, target, s_speed, 0, 1, 3);
    prevIndex_ = index_;
    index_ = next;
    if (unk_04.records_[index_].flag_.check(8) == 1) {
        dust_++;
    }
}

THUMB void DqvTownAction19::unkfunc_dqv_0212a980(int index, dss::Fix32 speed)
{
    prevIndex_ = index_;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 rot;
    unk_04.unkfunc_dqv_0212b798(index, position_, target);
    index_ = index;
    gMoveToTarget.setAction(position_, target, speed, 0, 1, 3);
    if (unk_04.records_[index_].next_ == 999) {
        rot.vy.value = dirIdx_;
        TownStageManager::getSingleton()->setMapUidRot(uid_, rot);
        unk_04.unkfunc_dqv_0212b8d8(uid_)->setRotY(dirIdx_);
    }
}

THUMB void DqvTownAction19::unkfunc_dqv_0212aa34()
{
    dss::Fix32Vector3 rot;
    dirIdx_ = (dirIdx_ + (dirIdx_ < 0 ? -0x1000 : 0x1000)) / 0x2000;
    dirIdx_ = dirIdx_ * 0x2000;
    rot.vy.value = dirIdx_;
    TownStageManager::getSingleton()->setMapUidRot(uid_, rot);
    unk_04.unkfunc_dqv_0212b8d8(uid_)->setRotY(dirIdx_);
    if (unk_04.getRecord(index_)->mapNo_ != 0) {
        data_020a10f8.setExtraExitTown(unk_04.getRecord(index_)->mapNo_, unk_04.getRecord(index_)->exit_ + 0x130000);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0x12);
        g_cmnPartyInfo.unk_e4[1] = uid_;
        TownPlayerManager::getSingleton()->setRemote(0);
        unk_04.unkfunc_dqv_0212b8d8(uid_)->setMapNo(unk_04.records_[index_].mapNo_);
        return;
    }
    dss::Fix32Vector3 pos = unk_04.unkfunc_dqv_0212b8d8(uid_)->pos_;
    unkfunc_dqv_0212af30();
    state_ = 3;
    frame_ = 0;
}

THUMB int DqvTownAction19::update()
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 target;
    switch (state_) {
    case 0:
        break;
    case 1:
        if (gMoveToTarget.update() == 2) {
            unkfunc_dqv_0212a8d8();
            if (seRun_ == 0) {
                SoundManager::playSe(0x47a, 0);
                seRun_ = 1;
            }
        }
        break;
    case 2:
        if (unk_da8 == 1) {
            if (seRun_ == 0) {
                SoundManager::playSe(0x47a, 0);
                seRun_ = 1;
            }
            unk_da8 = 0;
        }
        if (unk_dac == 1) {
            if (seRoll_ == 0) {
                SoundManager::playSe(0x47b, 0);
                seRoll_ = 1;
            }
            unk_dac = 0;
        }
        if (gMoveToTarget.update() == 3 && unkfunc_dqv_0212a6d0() != 1) {
            int next = unk_04.unkfunc_dqv_0212b640(index_, prevIndex_);
            if (next != 999) {
                unkfunc_dqv_0212a980(next, s_speed);
                if (seRun_ == 0) {
                    SoundManager::playSe(0x47a, 0);
                    seRun_ = 1;
                }
                unkfunc_dqv_0212a340();
            } else {
                unkfunc_dqv_0212aa34();
            }
        }
        break;
    case 3:
        if (gMoveToTarget.update() == 9) {
            TownPlayerManager::getSingleton()->unkVirtual_1c();
            state_ = 9;
        }
        break;
    case 4:
        if (gMoveToTarget.update() == 9) {
            int index = index_;
            index_ = prevIndex_;
            prevIndex_ = index;
            int next = unk_04.unkfunc_dqv_0212b640(index_, prevIndex_);
            if (next != 999) {
                unkfunc_dqv_0212a980(next, s_speed);
            }
            state_ = 2;
        }
        break;
    case 5:
        break;
    case 6:
        if (frame_ > 0x18) {
            TownCamera::getSingleton()->setCameraLock(0);
            SoundManager::playSe(0x47d, 0);
            seBrake_ = 1;
            state_ = 7;
            TownPlayerManager::getSingleton()->setStepLength(s_speed);
            dss::Fix32 speed(0x19a);
            TownPlayerManager::getSingleton()->party_.unkfunc_dqv_020361d0(0, speed, speed, speed, speed);
            speed.value = 0x1000;
            TownPlayerManager::getSingleton()->party_.unkfunc_dqv_020361d0(1, speed, speed, speed, speed);
            TownPlayerManager::getSingleton()->setFormation(1, 3, dss::Fix32(0L));
        }
        break;
    case 7: {
        int index = index_;
        index_ = prevIndex_;
        prevIndex_ = index;
        int next = unk_04.unkfunc_dqv_0212b640(index_, prevIndex_);
        if (next != 999) {
            unkfunc_dqv_0212a980(next, s_speed / 2);
        }
        state_ = 8;
        TownStageManager::getSingleton()->eventAnim(1, 0);
        break;
    }
    case 8:
        if (gMoveToTarget.update() == 3) {
            int next = unk_04.unkfunc_dqv_0212b640(index_, prevIndex_);
            if (next != 999) {
                unkfunc_dqv_0212a980(next, s_endSpeed);
                if (unk_04.getRecord(index_)->mapNo_ != 0) {
                    data_020a10f8.setExtraExitTown(unk_04.getRecord(index_)->mapNo_, unk_04.getRecord(index_)->exit_ + 0x130000);
                    g_cmnPartyInfo.unk_e4[1] = uid_;
                    TownPlayerManager::getSingleton()->setRemote(0);
                    unk_04.unkfunc_dqv_0212b8d8(uid_)->setMapNo(unk_04.records_[index_].mapNo_);
                }
            } else {
                SoundManager::stopSeWithIndex(0x47d, 0);
            }
        }
        break;
    case 9:
        if (!TownPlayerManager::getSingleton()->unkVirtual_20()) {
            uid_ = 0;
            TownPlayerManager::getSingleton()->setRemote(0);
            return ACTION_TYPE_WALK;
        }
        break;
    }
    frame_++;
    return -1;
}
