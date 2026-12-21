// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleActorAnimation.cpp, changed to DQV's
// DQV: no event battles (Velorinman) and no monster change set-up; the sound effects
// are DqvActionSound's; a monster under Mosyas animates as the monster it copies;
// the damage number is a function of its own (showMonsterDamageNumber) and sits higher
// over some monsters; the slimes merge on action 0x9E (DQIV 0xE5).
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/ExecMessageTask.hpp"
#include "ov003/status/MonsterParty.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/MonsterData.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/ScreenPosition.hpp"
#include "main/encount/Encount.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/object/GameMonster.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/BaseActionStatus.hpp"


// DQV: the lowest the damage number goes (over a monster with bit 1 of
// BattleMonster +0xF6C, over the others)
static int s_numberMinY[2] = { 0x10, 0x20 };

THUMB int btl::BattleActorAnimation::setExecAnimation(status::UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (!checkExecAnimation(useActionParam)) {
        return 0;
    }

    loadMosyasTexture(useActionParam);
    if (checkNormalAnimation(useActionParam)) {
        int ctrlId = useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
        int animIndex = useActionParam->actorCharacterStatus_->haveBattleStatus_.getActionAnimation();

        if (status::BaseActionStatus::unkfunc_dqv_020212b0(actionIndex) && actionIndex != 71) {
            actionIndex = 71;
            animIndex = 0;
        }

        if ((unsigned int)(actionIndex - 0x9f) <= 1) {
            if (useActionParam->actorCharacterStatus_->damageSound_ != status::CharacterStatus::TsukonSe) {
                actionIndex = 71;
                animIndex = 0;
            }
        }

        if (useActionParam->actorCharacterStatus_->haveStatusInfo_.unkfunc_dqv_020101fc()) {
            int monsterIndex = ((status::MonsterStatus*)useActionParam->actorCharacterStatus_)->unk_dqv_518;
            switch (actionIndex) {
            case 0x33:
            case 0x36:
            case 0x39:
                actionIndex -= 1;
                break;
            case 0x34:
            case 0x37:
            case 0x3a:
                actionIndex -= 2;
                break;
            }
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startMonsterAnimation(monsterIndex, actionIndex);
        }
        else {
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(actionIndex, animIndex);
        }
        return BattleAutoFeed::getMessageSpeed();
    }

    int action = useActionParam->actionIndex_;

    if (useActionParam->result_ != 0) {
        if (actor->isEscapeAnimation()) {
            useActionParam->actorCharacterStatus_->clearEscapeAnimation();
            int ctrlId = useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
            int animIndex = useActionParam->actorCharacterStatus_->haveBattleStatus_.getActionAnimation();
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(action, animIndex);
            SoundManager::playSe(408, 0);
        }
    }

    if (actor->isDisappearAnimation()) {
        actor->clearDisappearAnimation();
        int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 31);
    }

    if (actor->haveStatusInfo_.isKillMyself()) {
        int ctrlId = useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
        int animIndex = useActionParam->actorCharacterStatus_->haveBattleStatus_.getActionAnimation();
        BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
        mgr->monsters_[ctrlId].startAnimation(action, animIndex);
        mgr = btl::BattleMonsterDraw2::getSingleton();
        mgr->monsters_[ctrlId].setTransOfEnd();
    }

    if (actor->haveStatusInfo_.unkfunc_dqv_0200ff88()) {
        return BattleAutoFeed::getMessageSpeed();
    }
    return 0;
}

THUMB int btl::BattleActorAnimation::checkExecAnimation(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return 0;
    }
    if (actor->characterType_ != MONSTER) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        return 0;
    }

    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0x1de) {
        return 0;
    }
    if (actionIndex == 0x3f || actionIndex == 0x18) {
        int monsterIndex = actor->haveStatusInfo_.unkfunc_dqv_020101fc() ? ((status::MonsterStatus*)actor)->unk_dqv_518 : actor->characterIndex_;
        if (monsterIndex == 0x2a) {
            return 1;
        }
        if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
            return 0;
        }
    }
    return 1;
}

THUMB int btl::BattleActorAnimation::checkNormalAnimation(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[0];

    if (actor->haveStatusInfo_.isDeath()) {
        if (useActionParam->actionIndex_ == 0x1b9) {
            return 1;
        }
        if (actor->haveStatusInfo_.isSelfImmolation()) {
            return 1;
        }
        if (actor->haveStatusInfo_.isSelfImmolation()) {
            return 1;
        }
        if (actor->haveStatusInfo_.isDamageMyself()) {
            return 1;
        }
        if (actor->haveStatusInfo_.isMahokantaCounter()) {
            return 1;
        }
        if (actor->haveStatusInfo_.isExecuteMeganteRing()) {
            return 1;
        }
        if (actor->isDisappearAnimation()) {
            return 1;
        }
    }

    if (actor->haveStatusInfo_.isKillMyself()) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200ff88()) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fec8() && actor->characterType_ != target->characterType_) {
        return 0;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0201056c() == 1) {
        return 1;
    }

    if (actor->haveStatusInfo_.isAstoron()) {
        for (int i = 0; i < useActionParam->targetCount_; i++) {
            useActionParam->targetCharacterStatus_[i]->haveStatusInfo_.setAstoron(false);
        }
        return 1;
    }

    if (useActionParam->actionIndex_ == 0x195 || useActionParam->actionIndex_ == 0x1ad) {
        return 1;
    }
    return 0;
}

THUMB void btl::BattleActorAnimation::setResultAnimation(status::UseActionParam* useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[currentTarget];
    int actionIndex = useActionParam->actionIndex_;

    if (!checkResultAnimation(useActionParam, currentTarget)) {
        return;
    }

    if (!checkNormalAnimation(useActionParam)) {
        if (actor->haveStatusInfo_.isSleepAttack()) {
            if (target->haveStatusInfo_.effectValue_ > 0) {
                int ctrlId = target->haveStatusInfo_.drawCtrlId_;
                SoundManager::playSe(402, 0);
                if (target->haveStatusInfo_.isDeath()) {
                    BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
                    mgr->monsters_[ctrlId].startAnimation(0, 34);
                    if (target->isDeathDisable()) {
                        mgr = btl::BattleMonsterDraw2::getSingleton();
                        mgr->monsters_[ctrlId].startAnimation(0, 35);
                    }
                }
                else {
                    btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 35);
                }
                showMonsterDamageNumber(target);
            }
            else {
                SoundManager::playSe(405, 0);
            }
        }
        if (!actor->haveStatusInfo_.isKillMyself()) {
            return;
        }
    }

    if (status::UseAction::getDamageType(useActionParam->actionIndex_) == status::UseAction::DamageTypeDamage &&
        target->isDamageAnimation() && target->characterType_ == MONSTER) {
        showMonsterDamageNumber(target);
    }

    playTargetSe(useActionParam, currentTarget);
    int animate = 1;
    if (useActionParam->actionIndex_ == 0x1b9) {
        animate = 0;
    }
    setResultAnimationMonster(actor, target, currentTarget, animate);
    setMosyasChange(actor);
    gattaiSlime(actor, actionIndex);
}

// DQV: the damage number over a monster
THUMB void btl::BattleActorAnimation::showMonsterDamageNumber(status::CharacterStatus* target)
{
    int partyIndex;
    int effectValue = target->haveStatusInfo_.effectValue_;

    if (effectValue > 0) {
        int monsterIndex = target->haveStatusInfo_.unkfunc_dqv_020101fc() ? ((status::MonsterStatus*)target)->unk_dqv_518 : target->characterIndex_;
        short* tai = MonsterTaiData[monsterIndex];

        for (int i = 0; i < g_monster.getCount(); i++) {
            int ctrlId = g_monster.getMonsterStatus(i)->haveStatusInfo_.drawCtrlId_;
            if (ctrlId == target->haveStatusInfo_.drawCtrlId_) {
                partyIndex = i;
                break;
            }
        }

        dss::Vector2<int>* position = getScreenPosition(partyIndex);
        int x = position->vx;
        int y = position->vy;
        y -= status::HaveEquipment::getAbsoluteValue(tai[1] - tai[3]);
        int ctrlId = target->haveStatusInfo_.drawCtrlId_;
        if (btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].unk_dqv_f6c & 2) {
            if (y <= s_numberMinY[0]) {
                y = s_numberMinY[0];
            }
        }
        else if (y <= s_numberMinY[1]) {
            y = s_numberMinY[1];
        }
        showHoppingNumber(x, y, effectValue, 0);
    }
}

THUMB int btl::BattleActorAnimation::checkResultAnimation(status::UseActionParam* useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;

    if (useActionParam->targetCharacterStatus_[currentTarget] == 0) {
        return 0;
    }
    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return 0;
    }
    if (status::UseAction::getActionType(useActionParam->actionIndex_) == status::UseAction::ActionTypeMagic ||
        useActionParam->actionIndex_ == 0x19d) {
        if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
            return 0;
        }
    }
    if (ActionData::get(useActionParam->actionIndex_)->useMP != 0) {
        if (actor->haveStatusInfo_.unkfunc_dqv_020100a8()) {
            return 0;
        }
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200f524()) {
        return 0;
    }
    if (useActionParam->actionIndex_ != 0x1de) {
        return 1;
    }
    return 0;
}

THUMB void btl::BattleActorAnimation::setResultAnimationMonster(status::CharacterStatus* actor, status::CharacterStatus* target, int currentTarget, int animate)
{
    setCallFriend(actor);
    setCallFriend(target);

    if (!actor->haveStatusInfo_.unkfunc_dqv_0201056c() && animate
        && !actor->haveStatusInfo_.isSelfImmolation()
        && !actor->haveStatusInfo_.isDamageMyself()
        && !actor->haveStatusInfo_.isMahokantaCounter()
        && !actor->haveStatusInfo_.isExecuteMeganteRing()) {
        if (actor->isDisappearAnimation()) {
            actor->clearDisappearAnimation();
            int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 31);
        }
        return;
    }

    if (target->characterType_ == MONSTER) {
        int ctrlId = target->haveStatusInfo_.drawCtrlId_;

        if (target->isDamageAnimation()) {
            target->clearDamageAnimation();
            if (target->haveStatusInfo_.isDeath()) {
                BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
                mgr->monsters_[ctrlId].startAnimation(0, 34);
                if (target->isDeathDisable()) {
                    mgr = btl::BattleMonsterDraw2::getSingleton();
                    mgr->monsters_[ctrlId].startAnimation(0, 35);
                }
            }
            else {
                btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 35);
            }
        }

        if (target->isDeathAnimation()) {
            target->clearDeathAnimation();
            if (target->haveStatusInfo_.isImmidiateDeath()) {
                target->haveStatusInfo_.setImmidiateDeath(false);
            }
            BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].startAnimation(0, 34);
            if (target->isDeathDisable()) {
                mgr = btl::BattleMonsterDraw2::getSingleton();
                mgr->monsters_[ctrlId].startAnimation(0, 35);
            }
        }

        if (target->isDisappearAnimation()) {
            target->clearDisappearAnimation();
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 31);
        }

        if (target->isRebirthAnimation()) {
            target->clearRebirthAnimation();
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 32);
        }

        if (target->isEscapeAnimation()) {
            SoundManager::playSe(408, 0);
        }
    }
}

THUMB void btl::BattleActorAnimation::setAfterAnimation(status::CharacterStatus* actor, status::CharacterStatus* target, int targetCount, int currentIndex)
{
    if (actor == 0) {
        return;
    }
    if (currentIndex != targetCount - 1) {
        return;
    }
    if (!actor->haveStatusInfo_.isSelfImmolation()) {
        return;
    }
    actor->haveStatusInfo_.setSelfImmolation(false);
    if (actor->characterType_ == MONSTER) {
        int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].startAnimation(0, 31);
    }
}

// DQV: action 0x2F loads the target's texture (a monster copying a member)
THUMB void btl::BattleActorAnimation::loadMosyasTexture(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    int actionIndex = useActionParam->actionIndex_;

    if (actor != 0 && target != 0 && actor->characterType_ == MONSTER && actionIndex == 0x2f) {
        GameMonster::setupTexture(target->haveStatusInfo_.haveStatus_.unk_1b);
    }
}

THUMB void btl::BattleActorAnimation::setMosyasChange(status::CharacterStatus* actor)
{
    if (actor != 0 && actor->characterType_ == MONSTER && actor->haveStatusInfo_.unkfunc_dqv_020100e8()) {
        actor->haveStatusInfo_.unkfunc_dqv_020100bc(false);

        int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
        int group = actor->characterGroup_;
        dss::Fix32Vector3 pos = *btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].monsterDraw_.getPosition();

        btl::BattleMonsterDraw2::getSingleton()->cleanup(ctrlId);
        int newCtrlId = btl::BattleMonsterDraw2::getSingleton()->setup(group, ((status::MonsterStatus*)actor)->unk_dqv_518, 1);
        actor->haveStatusInfo_.setDrawCtrlId(newCtrlId);
        btl::BattleMonsterDraw2::getSingleton()->changeArrayCtrl(ctrlId, newCtrlId);
        btl::BattleMonsterDraw2::getSingleton()->setArrayPosition(newCtrlId, 0);
        actor->haveStatusInfo_.setDisableTextureCache(false);
    }
}

THUMB void btl::BattleActorAnimation::setMosyasReverse(status::CharacterStatus* actor)
{
    if (actor->haveStatusInfo_.isMosyasRelease()) {
        int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
        int group = actor->characterGroup_;
        dss::Fix32Vector3 pos = *btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].monsterDraw_.getPosition();

        btl::BattleMonsterDraw2::getSingleton()->cleanup(ctrlId);
        int newCtrlId = btl::BattleMonsterDraw2::getSingleton()->setup(group, actor->characterIndex_, 1);
        actor->haveStatusInfo_.setDrawCtrlId(newCtrlId);
        btl::BattleMonsterDraw2::getSingleton()->changeArrayCtrl(ctrlId, newCtrlId);
        btl::BattleMonsterDraw2::getSingleton()->setArrayPosition(newCtrlId, 0);
        actor->haveStatusInfo_.setMosyasRelease(false);
        if (!actor->haveStatusInfo_.isDisableTextureCache()) {
            GameMonster::cleanupTexture(((status::MonsterStatus*)actor)->unk_dqv_518);
        }
        actor->haveStatusInfo_.setDisableTextureCache(false);
    }
}

THUMB void btl::BattleActorAnimation::setCallFriend(status::CharacterStatus* chara)
{
    if (chara == 0) {
        return;
    }
    if (!chara->haveStatusInfo_.isCallFriend()) {
        return;
    }
    chara->haveStatusInfo_.setCallFriend(false);
    btl::BattleMonsterDraw2::getSingleton()->startAnimationWithLoop(chara->haveStatusInfo_.drawCtrlId_, 32, 1);
}

THUMB void btl::BattleActorAnimation::gattaiSlimeStart(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == 0) {
        return;
    }
    if (!actor->haveStatusInfo_.unkfunc_dqv_0201056c()) {
        return;
    }
    if (actionIndex != 0x9e) {
        return;
    }

    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        int ctrlId = g_monster.getMonsterStatus(i)->haveStatusInfo_.drawCtrlId_;
        if (actor == g_monster.getMonsterStatus(i)) {
            actor->haveStatusInfo_.setMonsterChange(true);
            BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].startGattai();
            dss::Fix32Vector3 pos(0, 0, 0);
            mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].setPosition(pos);
            SoundManager::playSe(705, 0);
            GameMonster::setupTexture(107);
            int found = status::g_BattleResult.findMonster(107);
            if (found != -1) {
                status::g_BattleResult.setEncount(found, 1);
            }
        }
        else {
            dss::Fix32Vector3 pos(0, -0x30, 0);
            BattleMonsterDraw2* mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].setPosition(pos);
            mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].disappearGattaiSlime();
            mgr = btl::BattleMonsterDraw2::getSingleton();
            mgr->monsters_[ctrlId].setTransOfEnd();
            actor->haveStatusInfo_.setMonsterChange(true);
        }
    }
}

THUMB void btl::BattleActorAnimation::gattaiSlime(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == 0 || !actor->haveStatusInfo_.unkfunc_dqv_0201056c() || actionIndex != 0x9e) {
        return;
    }
    if (actor->haveStatusInfo_.isMonsterChange()) {
            actor->haveBattleStatus_.newBaseChangeMonster(107);
            actor->haveStatusInfo_.setMonsterChange(false);

            int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
            int group = actor->characterGroup_;
            dss::Fix32Vector3 pos = *btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].monsterDraw_.getPosition();

            btl::BattleMonsterDraw2::getSingleton()->cleanup(ctrlId);

            for (int i = 0; i < g_monster.getCount(); i++) {
                if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
                    if (g_monster.getMonsterStatus(i) != actor) {
                        g_monster.getMonsterStatus(i)->haveStatusInfo_.setDisappearFlag(true);
                        g_monster.getMonsterStatus(i)->haveStatusInfo_.setDeath();
                        g_monster.getMonsterStatus(i)->haveStatusInfo_.setDrawCtrlId(-1);
                    }
                }
            }

            actor->characterIndex_ = 107;
            unsigned short hp = actor->haveStatusInfo_.getHpMax() * (unsigned short)(dssrand::rand(25) + 76) / 100;
            if (hp == 0) {
                hp = 1;
            }
            actor->haveStatusInfo_.setHp(hp);
            actor->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();

            encount::Encount::getSingleton()->monsterIndex_[0] = 107;
            encount::Encount::getSingleton()->monsterIndex_[1] = 0;
            encount::Encount::getSingleton()->monsterIndex_[2] = 0;
            encount::Encount::getSingleton()->monsterIndex_[3] = 0;
            encount::Encount::getSingleton()->monsterCount_[0] = 1;
            encount::Encount::getSingleton()->monsterCount_[1] = 0;
            encount::Encount::getSingleton()->monsterCount_[2] = 0;
            encount::Encount::getSingleton()->monsterCount_[3] = 0;

            ctrlId = btl::BattleMonsterDraw2::getSingleton()->setup(group, actor->haveBattleStatus_.index_, 1);
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setPosition(pos);
            actor->haveStatusInfo_.setDrawCtrlId(ctrlId);
            GameMonster::cleanupTexture(107);
    }
}
