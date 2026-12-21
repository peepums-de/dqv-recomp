// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleEffectUnit.cpp, changed to DQV's
// DQV: the effect is an EffectParamData record, read again for each field; no
// wait for the camera's animation (the effect's camera is set with
// setCameraAnimation); a target may sit lower (unk_dqv_114), an action may leave
// out the party; setFaildTarget is gone.
#include "ov003/btl/BattleEffectUnit.hpp"
#include "ov003/btl/BattleCamera.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/data/FileLoader.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/sound/SoundManager.hpp"
#include "nitro/os.hpp"

cmn::CommonEffectResource* btl::BattleEffectUnit::resource_;
btl::BattleEffectStorage* btl::BattleEffectUnit::storage_;

THUMB btl::BattleEffectUnit::BattleEffectUnit()
{
}

THUMB btl::BattleEffectUnit::~BattleEffectUnit()
{
}

THUMB void btl::BattleEffectUnit::setControlData(BattleEffectStorage* storage, cmn::CommonEffectResource* resource)
{
    storage_ = storage;
    resource_ = resource;
}

THUMB void btl::BattleEffectUnit::initialize()
{
    effect_ = -1;
    start_ = 0;
    unk_dqv_114 = 1;
    max_ = 0;
    process_ = 0;
    pass_ = 0;
    frame_ = 0;
    for (int i = 0; i < 12; i++) {
        group_[i] = 0;
    }
}

THUMB void btl::BattleEffectUnit::terminate()
{
    for (int i = 0; i < 12; i++) {
        if (group_[i] != 0 && group_[i]->isEnable()) {
            cleanupEffectGroup(i);
        }
    }
}

THUMB void btl::BattleEffectUnit::setTarget(status::UseActionParam& useActionParam)
{
    if (effect_ < 0) {
        return;
    }

    max_ = 0;
    int all = 1;
    if ((unsigned int)(useActionParam.actionIndex_ - 0x53) <= 2) {
        all = 0;
    }
    if (EffectParamData::get(effect_)->interval != 0 && all == 1) {
        for (int i = 0; i < useActionParam.targetCount_; i++) {
            if ((char)(ActionData::get(useActionParam.actionIndex_)->unk_3d & 7) == 4 &&
                useActionParam.targetCharacterStatus_[i]->characterType_ == PLAYER) {
                continue;
            }
            if (result_[i]) {
                if (useActionParam.targetCharacterStatus_[i]->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                    unk_dqv_114 = 0;
                }
                setEffectPosition(max_, useActionParam.targetCharacterStatus_[i]->haveStatusInfo_.drawCtrlId_, 1);
                max_++;
            }
            else {
                targetPos_[max_] = dss::Fix32Vector3(0, -0x80000, 0);
                max_++;
            }
        }
    }
    else {
        max_ = 1;
        status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
        if (actor->characterType_ == MONSTER) {
            if (useActionParam.targetCharacterStatus_[0]->characterType_ == PLAYER) {
                if (actor->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                    unk_dqv_114 = 0;
                }
                setEffectPosition(0, useActionParam.actorCharacterStatus_->haveStatusInfo_.drawCtrlId_, 1);
            }
            else {
                if (useActionParam.targetCharacterStatus_[0]->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                    unk_dqv_114 = 0;
                }
                setEffectPosition(0, useActionParam.targetCharacterStatus_[0]->haveStatusInfo_.drawCtrlId_, 1);
            }
        }
        else {
            if (useActionParam.targetCharacterStatus_[0]->haveStatusInfo_.unkfunc_dqv_020101fc()) {
                unk_dqv_114 = 0;
            }
            setEffectPosition(0, useActionParam.targetCharacterStatus_[0]->haveStatusInfo_.drawCtrlId_, 1);
        }
    }

    if (EffectParamData::get(effect_)->homing != 0 && max_ == 1) {
        BattleCamera::getSingleton()->setHomingRotateTime(EffectParamData::get(effect_)->homing);
        BattleCamera::getSingleton()->setHomingWaitTime(EffectParamData::get(effect_)->hold);
        BattleCamera::getSingleton()->setHomingTarget(useActionParam.targetCharacterStatus_[0]->haveStatusInfo_.drawCtrlId_);
    }
    if ((char)((EffectParamData::get(effect_)->byte_14 & 6) >> 1) == DISPLAY_RANDOM) {
        shufflePosition();
    }
    unk_dqv_114 = 1;
}

THUMB void btl::BattleEffectUnit::setTarget(status::CharacterStatus* target, int nullType)
{
    if (effect_ < 0 || (char)(EffectParamData::get(effect_)->byte_14 & 1)) {
        return;
    }

    max_ = 1;
    if (target->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        unk_dqv_114 = 0;
    }
    setEffectPosition(0, target->haveStatusInfo_.drawCtrlId_, nullType);
    if (EffectParamData::get(effect_)->homing != 0 && max_ == 1) {
        BattleCamera::getSingleton()->setHomingRotateTime(EffectParamData::get(effect_)->homing);
        BattleCamera::getSingleton()->setHomingWaitTime(EffectParamData::get(effect_)->hold);
        BattleCamera::getSingleton()->setHomingTarget(target->haveStatusInfo_.drawCtrlId_);
    }
    if ((char)((EffectParamData::get(effect_)->byte_14 & 6) >> 1) == DISPLAY_RANDOM) {
        shufflePosition();
    }
    unk_dqv_114 = 1;
}

THUMB void btl::BattleEffectUnit::setSpecialTarget(int drawCtrlId, int nullType)
{
    if (effect_ >= 0) {
        max_ = 1;
        setEffectPosition(0, drawCtrlId, nullType);
    }
}

THUMB void btl::BattleEffectUnit::setup(int effectIndex)
{
    char file[0x80];

    effect_ = effectIndex;
    dss::sprintf_s(file, sizeof(file), "data/effect/effect%03d.lz", EffectParamData::get(effect_)->index);
    if (dss::g_File.isExist(file, 1) == 0) {
        effect_ = -1;
    }
    else {
        for (int i = 0; i < 12; i++) {
            result_[i] = 1;
        }
        start_ = 0;
        frame_ = 0;
        process_ = 0;
        pass_ = 0;
        hit_ = 0;
    }
}

THUMB void btl::BattleEffectUnit::cleanup()
{
    effect_ = -1;
    start_ = 0;
    for (int i = 0; i < 12; i++) {
        group_[i] = 0;
    }
}

THUMB void btl::BattleEffectUnit::setEffectPosition(int index, int drawCtrlId, int nullType)
{
    if (drawCtrlId < 0) {
        drawCtrlId = 0;
    }
    btl::BattleMonster* monster = &btl::BattleMonsterDraw2::getSingleton()->monsters_[drawCtrlId];
    if ((char)((EffectParamData::get(effect_)->byte_14 & 0x78) >> 3) == 0) {
        targetPos_[index] = dss::Fix32Vector3(0, 0, 0);
        if ((char)((EffectParamData::get(effect_)->byte_14 & 6) >> 1) == 3 && (monster->unk_dqv_f6c & 2) && unk_dqv_114 != 0) {
            targetPos_[index].vy.value = 0xc000;
        }
    }
    else if ((char)((EffectParamData::get(effect_)->byte_14 & 0x78) >> 3) <= 3) {
        targetPos_[index] = (dss::Fix32Vector3(*((Position*)monster)->getPosition()) - monster->getNullPosition(1, (char)((EffectParamData::get(effect_)->byte_14 & 0x78) >> 3)));
    }
    else {
        targetPos_[index] = (dss::Fix32Vector3(*((Position*)monster)->getPosition()) - monster->getNullPosition(nullType, (char)((EffectParamData::get(effect_)->byte_14 & 0x78) >> 3)));
    }

    if ((char)(EffectParamData::get(effect_)->byte_15 & 0xf) != 0) {
        int range = (char)(EffectParamData::get(effect_)->byte_15 & 0xf);
        int x = dssrand::rand((char)(EffectParamData::get(effect_)->byte_15 & 0xf) << 8) - (range << 7);
        range = (char)(EffectParamData::get(effect_)->byte_15 & 0xf);
        int y = dssrand::rand((char)(EffectParamData::get(effect_)->byte_15 & 0xf) << 8) - (range << 7);
        targetPos_[index].vx.value += x;
        targetPos_[index].vy.value += y;
    }
    targetPos_[index].vz.value += 0x100;
}

THUMB void btl::BattleEffectUnit::shufflePosition()
{
    if (max_ > 1) {
        for (int i = 0; i < 16; i++) {
            int a = dssrand::rand(max_);
            int b = dssrand::rand(max_);
            dss::Fix32Vector3 temp = targetPos_[a];
            targetPos_[a] = targetPos_[b];
            targetPos_[b] = temp;
        }
    }
}

THUMB void btl::BattleEffectUnit::setupEffectGroup(int index)
{
    char file[0x80];

    dss::sprintf_s(file, sizeof(file), "data/effect/effect%03d.lz", EffectParamData::get(effect_)->index);
    if (dss::g_File.isExist(file, 1) == 0) {
        return;
    }

    cmn::CommonEffectData* data = resource_->getResource(EffectParamData::get(effect_)->index);
    group_[index] = storage_->getContainer();
    BattleEffectGroup* group = group_[index];
    if (resource_->getRefCounter(EffectParamData::get(effect_)->index) == 1) {
        group->addEffect(data, 1);
    }
    else {
        group->addEffect(data, 0);
    }

    if (cmn::CommonEffectData::isSecondEffect(EffectParamData::get(effect_)->index)) {
        cmn::CommonEffectData* data2 = resource_->getResource(EffectParamData::get(effect_)->index + 10000);
        if (resource_->getRefCounter(EffectParamData::get(effect_)->index + 10000) != 0) {
            group->addEffect(data2, 1);
        }
        else {
            group->addEffect(data2, 0);
        }
    }

    group->setPosition(targetPos_[index]);
    group->setDisplayType((char)((EffectParamData::get(effect_)->byte_14 & 6) >> 1), 0);
    group->setDisplayType((char)((EffectParamData::get(effect_)->byte_14 & 6) >> 1), 1);
    group->setScale(dss::Fix32(EffectParamData::get(effect_)->scale));
}

THUMB void btl::BattleEffectUnit::cleanupEffectGroup(int index)
{
    if (resource_->getRefCounter(EffectParamData::get(effect_)->index) == 1) {
        group_[index]->cleanup(1);
    }
    else {
        group_[index]->cleanup(0);
    }
    group_[index] = 0;
    pass_++;
    storage_->restoreContainer();
    resource_->restoreResource(EffectParamData::get(effect_)->index);
    if (cmn::CommonEffectData::isSecondEffect(EffectParamData::get(effect_)->index)) {
        resource_->restoreResource(EffectParamData::get(effect_)->index + 10000);
    }
}

THUMB void btl::BattleEffectUnit::draw()
{
    if (start_ != 0) {
        for (int i = pass_; i < max_; i++) {
            group_[i]->draw();
        }
    }
}

THUMB void btl::BattleEffectUnit::extraDraw()
{
    if (start_ != 0) {
        for (int i = pass_; i < max_; i++) {
            group_[i]->extraDraw();
        }
    }
}

THUMB void btl::BattleEffectUnit::waitStart()
{
    if (effect_ >= 0 && start_ == 0) {
        if (frame_ == 0) {
            if (storage_->getContainerStock() < max_) {
                return;
            }
            if (resource_->getResourceStock() < 2) {
                return;
            }

            start_ = 1;
            if (EffectParamData::get(effect_)->color != 0) {
                if (max_ == 0) {
                    cmn::CommonEffectLocation::getSingleton()->start(EffectParamData::get(effect_)->color, 0);
                }
                else {
                    int interval = EffectParamData::get(effect_)->interval;
                    cmn::CommonEffectLocation::getSingleton()->start(EffectParamData::get(effect_)->color, (max_ - 1) * interval);
                }
            }
            OS_Wait();
            for (int i = 0; i < max_; i++) {
                setupEffectGroup(i);
            }

            if (EffectParamData::get(effect_)->camera != 0 || EffectParamData::get(effect_)->camera2 != 0) {
                int camera = EffectParamData::get(effect_)->camera;
                int camera2 = EffectParamData::get(effect_)->camera2;
                BattleCamera::getSingleton()->setCameraAnimation(camera, camera2, EffectParamData::get(effect_)->wait);
            }

            if (EffectParamData::get(effect_)->homing != 0 && max_ == 1) {
                BattleCamera::getSingleton()->homing_.step_ = 1;
            }
        }
        else {
            frame_++;
        }
    }
}

THUMB void btl::BattleEffectUnit::execute()
{
    waitStart();
    if (start_ == 0) {
        return;
    }
    if (max_ == 0) {
        cleanup();
        return;
    }

#ifdef DQ5_PC
    // an effect with interval or frame 0 (all hits at once) divides by zero:
    // the DS's division routine gives a remainder of 0, x86 traps
    if (PC_DsMod(frame_, EffectParamData::get(effect_)->interval) == 0 && process_ < max_) {
#else
    if (frame_ % EffectParamData::get(effect_)->interval == 0 && process_ < max_) {
#endif
        group_[process_]->start();
        if (result_[process_]) {
            SoundManager::playSe(EffectParamData::get(effect_)->sound, 0);
        }
        process_++;
    }

    int interval = EffectParamData::get(effect_)->interval;
#ifdef DQ5_PC
    if (PC_DsMod(frame_ - hit_ * interval, EffectParamData::get(effect_)->frame) == 0 && hit_ < max_) {
#else
    if ((frame_ - hit_ * interval) % EffectParamData::get(effect_)->frame == 0 && hit_ < max_) {
#endif
        hit_++;
    }

    for (int i = pass_; i < process_; i++) {
        if (group_[i]->isEnable() && group_[i]->isEnd()) {
            cleanupEffectGroup(i);
        }
    }

    if (process_ == max_ && pass_ == max_) {
        interval = EffectParamData::get(effect_)->interval;
        int frame = EffectParamData::get(effect_)->frame;
        if (frame_ >= frame + max_ * interval) {
            cleanup();
        }
    }
    frame_++;
}

THUMB int btl::BattleEffectUnit::getHitFrame()
{
    return EffectParamData::get(effect_)->frame;
}

THUMB bool btl::BattleEffectUnit::isEnable()
{
    return effect_ >= 0;
}

THUMB void btl::BattleEffectUnit::setWaitTime(int wait)
{
    if (wait < 0) {
        wait = 0;
    }
    frame_ = -wait;
}
