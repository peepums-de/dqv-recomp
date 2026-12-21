// Dragon Quest V: DQIV's BaseActionStatus.cpp (what an action does to its
// target: damage, recovery, rebirth, MP, statuses), rewritten.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/status/BaseActionStatus.hpp"
#include "main/status/DqvEquipEffect.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/StatusChange.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/encount/Encount.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"

extern int data_02093f94;                     // 1 at start (ActionData's file)

int status::BaseActionStatus::actionIndex_;
int status::BaseActionStatus::effectValue_;
int status::BaseActionStatus::playerEffectValue_;
int status::BaseActionStatus::monsterEffectValue_;
status::BaseActionFlag status::BaseActionStatus::flag_;
int status::BaseActionStatus::work_;
int status::BaseActionStatus::eventBattle_;
int status::BaseActionStatus::execCallFriend_;
int status::BaseActionStatus::kingSlimeFlag_;
int status::BaseActionStatus::mahokantaMessFlag_;
int status::BaseActionStatus::confusionMessFlag_;
int status::BaseActionStatus::sleepMessFlag_;
int status::BaseActionStatus::spazzMessFlag_;
int status::BaseActionStatus::baikirutoMessFlag_;
int status::BaseActionStatus::manusaMessFlag_;
int status::BaseActionStatus::mahotonMessFlag_;
int status::BaseActionStatus::unk_dqv_18_;
int status::BaseActionStatus::dragoramMessFlag_;
int status::BaseActionStatus::poisonMessFlag_;
int status::BaseActionStatus::unk_dqv_0c_;

THUMB void status::BaseActionStatus::clearWork()
{
    work_ = 0;
}

THUMB void status::BaseActionStatus::setEffectValue(int effect, int player, int monster)
{
    effectValue_ = effect;
    playerEffectValue_ = player;
    monsterEffectValue_ = monster;
}

THUMB int status::BaseActionStatus::getEffectValue(status::CharacterStatus* target)
{
    if (target->characterType_ == PLAYER) {
        return playerEffectValue_;
    }
    if (target->characterType_ == MONSTER) {
        return monsterEffectValue_;
    }
    return 0;
}

THUMB int status::BaseActionStatus::actionTypeDamage(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int ret = 1;
    if (actionIndex_ == 0x52) {
        int damage = target->haveStatusInfo_.getHp() * 80 / 100;
        damage = dss::clamp(damage * target->haveStatusInfo_.actionDefence_.execActionAI(0x18) / 1000 - 1, 0, 0x3ff);
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x28)) {
            damage /= 2;
        }
        playerEffectValue_ = damage;
        monsterEffectValue_ = damage;
    }
    if (actionIndex_ == 0x1c7) {
        int damage = target->haveStatusInfo_.getHp() - 1;
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(damage);
        target->haveStatusInfo_.setDamage(false);
        if (damage != 0) {
            target->setDamageAnimation();
        }
        if (damage == 0) {
            ret = 0;
        }
        return ret;
    }
    if (actionIndex_ == 0x1c4) {
        int damage = target->haveStatusInfo_.getHp() / 2;
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(damage);
        target->haveStatusInfo_.setDamage(false);
        target->setDamageAnimation();
        return 1;
    }
    if (actionIndex_ == 0xb4 && target->characterType_ == MONSTER) {
        target->haveStatusInfo_.haveStatus_.setExp(0);
        target->haveStatusInfo_.haveStatus_.gold_ = 0;
    }
    // Dragoram
    if (actionIndex_ == 0x1c2) {
        int hp = target->haveStatusInfo_.getHp();
        int damage = (dssrand::rand(0x9c) + 100) * hp / 128;
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(damage);
        target->haveStatusInfo_.setDamage(false);
        if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.statusChange_.setup2((status::StatusChange::Status)0x1e, 0);
            target->haveBattleStatus_.newBaseChangeMonsterWithHpMp(0xcc);
        }
        if (damage != 0) {
            return 1;
        }
        return 0;
    }
    // Megante
    if (actionIndex_ == 0x18 || actionIndex_ == 0x1ec) {
        if (target->haveStatusInfo_.haveEquipment_.isEquipItem(0x98)) {
            unk_dqv_0c_ = 0;
            return 0;
        }
        actor->haveStatusInfo_.setKillMyself(true);
        if (dssrand::rand(2) == 0) {
            if (unkfunc_dqv_0203f7d4(actionIndex_, actor, target)) {
                return 1;
            }
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -0x3ff);
            target->haveStatusInfo_.setUseActionEffectValue(0);
            unk_dqv_0c_ = 0;
        } else {
            int hp = target->haveStatusInfo_.getHp();
            short cut = hp * 5 / 100 - 1;
            short damage = dss::clamp<int>((short)(hp - cut), 1, 0x3ff);
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
            target->haveStatusInfo_.setDamage(true);
            target->haveStatusInfo_.setUseActionEffectValue(damage);
            target->haveStatusInfo_.setDamage(false);
            if (!target->haveStatusInfo_.isDeath()) {
                target->setDamageAnimation();
                unk_dqv_0c_ = 1;
            } else {
                unk_dqv_0c_ = 0;
                target->haveStatusInfo_.setUseActionEffectValue(0);
            }
        }
        if (target->characterType_ == MONSTER) {
            target->setDamageAnimation();
        }
        return 1;
    }
    int effect = getEffectValue(target);
    if (effect != 0) {
        if (actionIndex_ == 0xf4 && target->haveBattleStatus_.metal_) {
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1);
            target->haveStatusInfo_.setDamage(true);
            target->haveStatusInfo_.setUseActionEffectValue(1);
            target->haveStatusInfo_.setDamage(false);
            target->setDamageAnimation();
            return 1;
        }
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -effect);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(effect);
        target->haveStatusInfo_.setDamage(false);
        target->setDamageAnimation();
        return 1;
    }
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 0;
}

THUMB int status::BaseActionStatus::actionTypeRecovery(status::CharacterStatus* target)
{
    int ret = 0;
    int hp = target->haveStatusInfo_.getHp();
    if (hp < target->haveStatusInfo_.getHpMax()) {
        int effect = getEffectValue(target);
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, effect);
        target->haveStatusInfo_.setUseActionEffectValue(effect);
        ret = 1;
    } else {
        playerEffectValue_ = ret;
    }
    return ret;
}

THUMB void status::BaseActionStatus::actionTypeInstantDeath(status::CharacterStatus* target)
{
    getEffectValue(target);
    if (actionIndex_ == 0x1ec) {
        status::HaveStatusInfo::setGlbMeganteRing(false);
    }
    if (actionIndex_ == 0x1e0 && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1e4 && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1ce) {
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -4092);
        target->haveStatusInfo_.setUseActionEffectValue(0);
        target->haveStatusInfo_.haveStatus_.setExp(0);
        target->haveStatusInfo_.haveStatus_.gold_ = 0;
        target->setDeathAnimation();
        return;
    }
    if (unkfunc_dqv_0203f7d4(actionIndex_, 0, target) == 0) {
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -4092);
        target->haveStatusInfo_.setUseActionEffectValue(0);
        target->setDeathAnimation();
        if (target->haveStatusInfo_.getHp() != 0) {
            target->clearDeathAnimation();
        }
    }
}

THUMB int status::BaseActionStatus::actionTypeRebirth(status::CharacterStatus* target)
{
    int ret = 0;
    int rebirth = 1;
    int hp = 0x3ff;
    if (target->characterType_ == MONSTER) {
        int call;
        int monster;
        int ownGroup;
        int group = ret;
        monster = target->characterIndex_;
        ownGroup = target->characterGroup_;
        call = btl::BattleMonsterDraw2::getSingleton()->isCallFriend(monster);
        rebirth = 0;
        if (g_monster.getMonsterCountInGroupExist(0) == 0) {
            group = 0;
            rebirth = 1;
        } else if (g_monster.getMonsterCountInGroupExist(1) == 0) {
            group = 1;
            rebirth = 1;
        } else if (g_monster.getMonsterCountInGroupExist(2) == 0) {
            group = 2;
            rebirth = 1;
        } else if (g_monster.getMonsterCountInGroupExist(3) == 0) {
            group = 3;
            rebirth = 1;
        }
        if (call && rebirth) {
            rebirth = 1;
        } else {
            rebirth = 0;
        }
        if (g_monster.getMonsterCountInGroupExist(ownGroup)) {
            int index = g_monster.getMonsterIndexInGroup(ownGroup);
            if (index != monster) {
                target->characterGroup_ = group;
            }
        }
    }
    if (actionIndex_ == 0x3d || actionIndex_ == 0x7f || actionIndex_ == 0x130 || actionIndex_ == 0xe2) {
        if (dssrand::rand(2) != 0) {
            target->haveStatusInfo_.unkfunc_dqv_02010050(true);
            return 0;
        }
        if (target->haveStatusInfo_.isDeath()) {
            if (target->haveStatusInfo_.getHpMax() == 1) {
                hp = 1;
            } else {
                hp = target->haveStatusInfo_.getHpMax() / 2;
            }
        }
    }
    if (actionIndex_ == 0x1d6) {
        if (target->haveStatusInfo_.isDeath()) {
            if (rebirth) {
                target->haveStatusInfo_.setMegazaruRebirth(true);
            }
        } else {
            target->haveStatusInfo_.setMegazaruRebirth(false);
        }
    }
    if (actionIndex_ == 0x1d4) {
        if (target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setMegazaruRebirth(true);
            flag_.flag_ |= 1;
        } else {
            flag_.flag_ |= 2;
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, 0x3ff);
            target->haveStatusInfo_.setUseActionEffectValue(0x3ff);
            ret = 1;
        }
    }
    if (rebirth && target->haveStatusInfo_.isDeath()) {
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, hp);
        target->haveStatusInfo_.setUseActionEffectValue(hp);
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c98();
        target->haveStatusInfo_.unk_dqv_a0 = 1;
        target->haveStatusInfo_.setStatusChangeRelease(true);
        target->haveStatusInfo_.setZaorikuRebirth(true);
        target->setRebirthAnimation();
        ret = 1;
        if (target->characterType_ == MONSTER) {
            if (g_GlobalDQ4.isPartId(5)) {
                for (int i = 0; i < g_monster.getCount(); i++) {
                    if (g_monster.getMonsterStatus(i) == target) {
                        short log = btl::BattleActorManager2::getSingleton()->deathLog_;
                        if (log & (1 << g_monster.getCtrlId(i))) {
                            int cleared = log ^ (1 << g_monster.getCtrlId(i));
                            btl::BattleActorManager2::getSingleton()->deathLog_ = cleared;
                        }
                    }
                }
            }
            int ctrl = btl::BattleMonsterDraw2::getSingleton()->setup(target->characterGroup_, target->characterIndex_, 0);
            btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).startAnimation(0x21);
            btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).setFirstAnimationIndex(0);
            target->haveStatusInfo_.setDrawCtrlId(ctrl);
            target->haveStatusInfo_.haveStatus_.setupMonsterReward();
        }
    }
    if (actionIndex_ == 0x1eb) {
        target->haveStatusInfo_.setStatusChangeRelease(false);
        target->haveStatusInfo_.unkfunc_dqv_02010274(true);
        status::HaveStatusInfo::unkfunc_dqv_02010360(false);
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddMP(status::CharacterStatus* target)
{
    int ret = 0;
    unsigned int mp = target->haveStatusInfo_.getMp();
    if (mp < target->haveStatusInfo_.getMpMax()) {
        int effect = getEffectValue(target);
        int add = dss::clamp(effect, 0, target->haveStatusInfo_.getMpMax() - target->haveStatusInfo_.getMp());
        target->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, add);
        target->haveStatusInfo_.setUseActionEffectValue(add);
        ret = 1;
    }
    if (actionIndex_ == 0x1c6) {
        ret = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeSubMP(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int ret = 0;
    int effect = getEffectValue(target);
    if (target->haveStatusInfo_.getMp() < effect) {
        effect = target->haveStatusInfo_.getMp();
    }
    if (effect > 0) {
        target->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, -effect);
        target->haveStatusInfo_.setUseActionEffectValue(effect);
        ret = 1;
    }
    // Mahosute
    if (actionIndex_ == 0x23) {
        if (target->haveStatusInfo_.getMpMax() != 0) {
            actor->haveStatusInfo_.addMpInBattle(status::HaveStatusInfo::ResultAction, effect);
            actor->haveStatusInfo_.setUseActionEffectValue(effect);
            ret = 1;
        } else {
            ret = 0;
        }
        if (actor == target) {
            ret = 0;
        }
    }
    if (actionIndex_ == 0x1bc) {
        ret = 1;
    }
    if (actionIndex_ == 0x1bd) {
        ret = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeStatusClear(status::CharacterStatus* target)
{
    int ret = 0;
    if (actionIndex_ == 0xf3 || actionIndex_ == 0x139) {
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x21)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x21);
            ret = 1;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x22)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x22);
            ret = 1;
        }
        if (ret == 0) {
            return 0;
        }
    }
    if (actionIndex_ == 0xf5 || actionIndex_ == 0x13e) {
        if (!target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x13)) {
            return 0;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x13)) {
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x13);
        }
    }
    if (actionIndex_ == 0x40 || actionIndex_ == 0x7e) {
        if (!target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x21)
            && !target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x22)) {
            return 0;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x21)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x21);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x22)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x22);
        }
    }
    if (actionIndex_ == 0x41 || actionIndex_ == 0xe9) {
        if (!target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x13)) {
            return 0;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x13)) {
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x13);
        }
    }
    if (actionIndex_ == 0x87) {
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x24)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x24);
            ret = 1;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x25)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x25);
            ret = 1;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x26)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x26);
            ret = 1;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x2d)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x2d);
            ret = 1;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x2e)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x2e);
            ret = 1;
        }
        if (ret == 0) {
            return 0;
        }
    }
    if (actionIndex_ == 0x69 || actionIndex_ == 0xea) {
        unkfunc_dqv_020208e4(target);
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x29);
    }
    if (actionIndex_ == 0xff) {
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x1f)) {
            target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x1f);
            target->haveStatusInfo_.setStatusChangeRelease(true);
        } else {
            return 0;
        }
    }
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

// DQV: monsters call friends (0xB5-0xC3)
THUMB int status::BaseActionStatus::actionTypeCallFriend(status::CharacterStatus* target)
{
    int ret = 0;
    if (actionIndex_ == 0xb5) {
        int monster = target->characterIndex_;
        int group = target->characterGroup_;
        status::initCallMonster();
        ret = status::callDifferentMonster(group, monster);
    }
    if (actionIndex_ == 0xb6) {
        int monster = target->characterIndex_;
        int group = target->characterGroup_;
        status::initCallMonster();
        ret = status::callDifferentMonster(group, monster);
        if (ret) {
            execCallFriend_ = 1;
        }
        target->haveStatusInfo_.statusChange_.setup(0x49, true);
    }
    if (actionIndex_ == 0xb7) {
        int monster = target->characterIndex_;
        int group = target->characterGroup_;
        status::initCallMonster();
        ret = 0;
        while (true) {
            if (!status::callDifferentMonster(group, monster)) {
                break;
            }
            status::setCallMonster(1);
            btl::BattleActorManager2::getSingleton()->checkDeathMonster();
            ret++;
        }
        if (ret) {
            ret = 1;
        } else {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xb8) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x1e);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x1e);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xb9) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x27);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x27);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xba) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x1b);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x1b);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xbb) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x61);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x61);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xbc) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x67);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x67);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xbd) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0x8c);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0x8c);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xbe) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0xb2);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0xb2);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xbf) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0xcf);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0xcf);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xc0) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0xae);
        ret |= status::callDifferentMonster(-1, 0xae);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0xae);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xc1) {
        status::initCallMonster();
        ret = status::callDifferentMonster(-1, 0xb7);
        ret |= status::callDifferentMonster(-1, 0xb7);
        if (ret) {
            int book = status::g_BattleResult.findMonster(0xb7);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, 1);
            }
        }
    }
    if (actionIndex_ == 0xc2) {
        ret = 0;
        int monster = target->characterIndex_;
        int group = target->characterGroup_;
        if (btl::BattleMonsterDraw2::getSingleton()->isCallFriend(monster) && g_monster.getCount() < 12) {
            status::setCallMonster(1);
            status::BaseAction::setCallFriend(1, group, monster);
            ret = 1;
        }
    }
    if (actionIndex_ == 0xc3) {
        ret = 0;
        int group = g_monster.getMonsterGroupForMonsterIndex(0x24);
        if (group == -1) {
            if (g_monster.getMonsterCountInGroupExist(0) == 0) {
                group = 0;
            } else if (g_monster.getMonsterCountInGroupExist(1) == 0) {
                group = 1;
            } else if (g_monster.getMonsterCountInGroupExist(2) == 0) {
                group = 2;
            } else if (g_monster.getMonsterCountInGroupExist(3) == 0) {
                group = 3;
            }
            if (group == -1) {
                return 0;
            }
        }
        if (btl::BattleMonsterDraw2::getSingleton()->isCallFriend(0x24) && g_monster.getCount() < 12) {
            status::setCallMonster(1);
            status::BaseAction::setCallFriend(1, group, 0x24);
            ret = 1;
            int book = status::g_BattleResult.findMonster(0x24);
            if (book != -1) {
                status::g_BattleResult.setEncount(book, ret);
            }
        }
    }
    return ret;
}

// DQV: the target stays, the other walking members go to the back (0xCA, 0x1A3)
THUMB int status::BaseActionStatus::unkfunc_dqv_0201fa1c(status::CharacterStatus* target)
{
    if (actionIndex_ == 0xca || actionIndex_ == 0x1a3) {
        int self = 0;
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (target == status::g_Party.getPlayerStatus(i)) {
                self = i;
                break;
            }
        }
        int order[4] = {-1, -1, -1, -1};
        int n = 0;
        for (int i = 0; i < count; i++) {
            if (!status::g_Party.isInsideCarriage(i) && i != self) {
                order[n] = i;
                n++;
            }
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    }
    return 1;
}

// DQV: every member but the hero takes the party's tactics
THUMB void status::BaseActionStatus::unkfunc_dqv_0201fab0()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    work_ = status::BaseAction::callMonster_[0];
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ != 1) {
            int tactics = work_;
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.battleCommand_ = tactics;
        }
    }
}

THUMB int status::BaseActionStatus::unkfunc_dqv_0201fb04(status::CharacterStatus* target)
{
    characterClearOut(target, (MonsterDrop)0);
    return 1;
}

// DQV: the seeds (a stat grows by playerEffectValue_, up to 255; 999 for HP and MP);
// unk_dqv_18_ tells the stat was at its maximum
THUMB int status::BaseActionStatus::actionTypeAddStrength(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.baseStatus_.strength_ != 0xff) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.baseStatus_.strength_ > 0xff) {
            playerEffectValue_ = 0xff - target->haveStatusInfo_.haveStatus_.baseStatus_.strength_;
        }
        target->haveStatusInfo_.haveStatus_.addStrength(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddAgility(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.getAgility() != 0xff) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.getAgility() > 0xff) {
            playerEffectValue_ = 0xff - target->haveStatusInfo_.haveStatus_.getAgility();
        }
        target->haveStatusInfo_.haveStatus_.AddAgility(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddProtection(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.baseStatus_.protection_ != 0xff) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.baseStatus_.protection_ > 0xff) {
            playerEffectValue_ = 0xff - target->haveStatusInfo_.haveStatus_.baseStatus_.protection_;
        }
        target->haveStatusInfo_.haveStatus_.addProtection(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddWisdom(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.getWisdom() != 0xff) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.getWisdom() > 0xff) {
            playerEffectValue_ = 0xff - target->haveStatusInfo_.haveStatus_.getWisdom();
        }
        target->haveStatusInfo_.haveStatus_.addWisdom(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddHpMax(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.getHpMax() != 999) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.getHpMax() > 999) {
            playerEffectValue_ = 999 - target->haveStatusInfo_.haveStatus_.getHpMax();
        }
        target->haveStatusInfo_.addHpMax((unsigned short)(char)playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeAddMpMax(status::CharacterStatus* target)
{
    int ret = 1;
    unk_dqv_18_ = 0;
    if (!target->haveStatusInfo_.isGrowType()) {
        ret = 0;
    } else if (target->haveStatusInfo_.haveStatus_.getMpMax() != 999 && target->haveStatusInfo_.haveStatus_.getMpMax() != 0) {
        if (playerEffectValue_ + target->haveStatusInfo_.haveStatus_.getMpMax() > 999) {
            playerEffectValue_ = 999 - target->haveStatusInfo_.haveStatus_.getMpMax();
        }
        target->haveStatusInfo_.haveStatus_.addMpMax(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_);
    } else {
        ret = 0;
        unk_dqv_18_ = 1;
    }
    return ret;
}

THUMB void status::BaseActionStatus::actionTypeAstoron(status::CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (target->characterType_ == PLAYER) {
        target->haveStatusInfo_.statusChange_.setTurn(status::StatusChange::StatusAstoron, 3);
    }
    if (target->characterType_ == MONSTER) {
        target->haveStatusInfo_.statusChange_.setTurn(status::StatusChange::StatusAstoron, 4);
    }
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    target->haveStatusInfo_.setAstoron(true);
    btl::BattleMonsterDraw2::getSingleton()->getMonster(target->haveStatusInfo_.getDrawCtrlId()).loadPaletteAnim(1);
}

// DQV: status 0x23 ends
static inline void releaseUnk23(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.unkfunc_dqv_02010154() && target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusUnk23)) {
        target->haveStatusInfo_.unkfunc_dqv_02010130(false);
        target->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusUnk23);
    }
}

// DQV: a defending target stops defending; one with status 0x23 loses it
static inline void releaseDefence(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefence)) {
        target->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusDefence);
        int ctrl = target->haveStatusInfo_.getDrawCtrlId();
        btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).startAnimation(0x10);
        btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).setFirstAnimationIndex(0);
    }
    releaseUnk23(target);
}

THUMB int status::BaseActionStatus::actionTypeSpazz(status::CharacterStatus* target)
{
    releaseDefence(target);
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
        spazzMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusSpazz);
        return 1;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB int status::BaseActionStatus::actionTypeSleep(status::CharacterStatus* target)
{
    releaseDefence(target);
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
        sleepMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusSleep);
    }
    if (!target->haveStatusInfo_.statusChange_.setup(actionIndex_, true)) {
        return 0;
    }
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB void status::BaseActionStatus::actionTypeManusa(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusManusa)) {
        target->haveStatusInfo_.unkfunc_dqv_0200ff1c(true);
        if (actionIndex_ == target->haveStatusInfo_.statusChange_.getActionIndex(status::StatusChange::StatusManusa)) {
            manusaMessFlag_ = 1;
            work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusManusa);
        }
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB int status::BaseActionStatus::actionTypeBaikiruto(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusBaikiruto)) {
        baikirutoMessFlag_ = 1;
        if (actionIndex_ == target->haveStatusInfo_.statusChange_.getActionIndex(status::StatusChange::StatusBaikiruto)) {
            work_ = target->haveStatusInfo_.statusChange_.getAgainDisableMessage(status::StatusChange::StatusBaikiruto);
            return 0;
        }
        work_ = 0xc3ad0;
        if (target->haveStatusInfo_.statusChange_.getActionIndex(status::StatusChange::StatusBaikiruto) != 0x2e && actionIndex_ == 0x2e) {
            work_ = 0xc3b41;
        }
        return 0;
    }
    target->haveStatusInfo_.setAttackChange();
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    return 1;
}

THUMB int status::BaseActionStatus::actionTypeDefenceChange(status::CharacterStatus* target)
{
    if (!target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDefenceChange)) {
        target->haveStatusInfo_.clearDefenceChange();
    }
    short change = target->haveStatusInfo_.setDefenceChange(actionIndex_);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (change) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
        target->haveStatusInfo_.setUseActionEffectValue(abs(change));
        return 1;
    }
    return 0;
}

// DQV: the target resists everything
THUMB void status::BaseActionStatus::unkfunc_dqv_020201e8(status::CharacterStatus* target)
{
    target->haveStatusInfo_.actionDefence_.unk00_ = 1;
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
}

THUMB void status::BaseActionStatus::actionTypeMahosute(status::CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::actionTypeMahokanta(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahokanta)) {
        mahokantaMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusMahokanta);
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

// DQV: Mosyas takes the target's look (the actor's own virtual)
THUMB int status::BaseActionStatus::actionTypeMosyas(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.unkfunc_dqv_0201018c()) {
        return 0;
    }
    actor->haveStatusInfo_.setDisableTextureCache(true);
    actor->unkfunc_dqv_0200bb30(target);
    actor->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    ((status::MonsterStatus*)actor)->mosyasIndex_ = target->haveStatusInfo_.haveStatus_.playerIndex_;
    actor->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    actor->haveStatusInfo_.unkfunc_dqv_020100bc(true);
    return 1;
}

THUMB void status::BaseActionStatus::unkfunc_dqv_020202ec(status::CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
}

THUMB void status::BaseActionStatus::actionTypeMahoton(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMahoton)) {
        mahotonMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusMahoton);
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::actionTypeDragoram(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDragoram)) {
        dragoramMessFlag_ = 1;
        return;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    target->haveBattleStatus_.newBaseChangeMonsterWithHpMp(0xcb);
}

THUMB void status::BaseActionStatus::actionTypeConfusion(status::CharacterStatus* target)
{
    releaseUnk23(target);
    confusionMessFlag_ = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusConfusion)) {
        confusionMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage(status::StatusChange::StatusConfusion);
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::unkfunc_dqv_02020444(status::CharacterStatus* target)
{
    releaseDefence(target);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::actionTypePoison(status::CharacterStatus* target)
{
    poisonMessFlag_ = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
        poisonMessFlag_ = 1;
        work_ = 0xc3b15;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::unkfunc_dqv_0202053c(status::CharacterStatus* target)
{
    target->haveStatusInfo_.unkfunc_dqv_02010130(true);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB int status::BaseActionStatus::actionTypeCurse1(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusCurse1)) {
        return 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB int status::BaseActionStatus::actionTypeCurse2(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusCurse2)) {
        return 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB int status::BaseActionStatus::actionTypeCurse3(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusCurse3)) {
        return 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_02020640(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x2d)) {
        return 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_02020684(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x2e)) {
        return 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
    return 1;
}

THUMB void status::BaseActionStatus::unkfunc_dqv_020206c8(status::CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::unkfunc_dqv_020206f8(status::CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
}

THUMB void status::BaseActionStatus::actionTypeFizzleZone(status::CharacterStatus* target)
{
    unkfunc_dqv_020208e4(target);
    target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusFizzleZone, 0);
    target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
    target->haveStatusInfo_.setUseActionEffectValue(0);
}

THUMB void status::BaseActionStatus::unkfunc_dqv_02020748(status::CharacterStatus* target)
{
    if (target->characterType_ == PLAYER) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        unkfunc_dqv_02020784(1);
    } else {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        unkfunc_dqv_02020784(0);
    }
}

THUMB void status::BaseActionStatus::unkfunc_dqv_02020784(int flag)
{
    data_02093f94 = flag;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_02020790(status::CharacterStatus* target)
{
    if (status::unkfunc_dqv_020218e0()) {
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x2f);
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        return 1;
    }
    return 0;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_020207c4(status::CharacterStatus* target)
{
    if (g_Stage.isEncount()) {
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x2f);
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        return 1;
    }
    return 0;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_02020800(status::CharacterStatus* target)
{
    if (g_Stage.isEncount()) {
        if (target->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x2b)) {
            return 1;
        }
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60((status::StatusChange::Status)0x2c);
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        return 1;
    }
    return 0;
}

// DQV: the target goes to the front (0x19F)
THUMB int status::BaseActionStatus::unkfunc_dqv_02020850(status::CharacterStatus* target)
{
    if (actionIndex_ == 0x19f) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        int order[4] = {-1, -1, -1, -1};
        for (int i = 0; i < count; i++) {
            order[i] = i;
            if (target->haveStatusInfo_.haveStatus_.playerIndex_ == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
                order[0] = i;
                order[i] = 0;
                break;
            }
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
        return 1;
    }
    return 0;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_020208dc()
{
    return 1;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_020208e0()
{
    return 0;
}

// DQV: Mosyas, Dragoram and Astoron end, the other changes go
THUMB void status::BaseActionStatus::unkfunc_dqv_020208e4(status::CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
        target->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusMosyasu);
        target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
        target->setMosyasRelease();
        target->haveStatusInfo_.setStatusChangeRelease(true);
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusDragoram)) {
        target->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusDragoram);
        target->haveBattleStatus_.changeMonsterReverse();
        target->haveStatusInfo_.setStatusChangeRelease(true);
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusAstoron)) {
        target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusAstoron);
        target->haveStatusInfo_.setStatusChangeRelease(true);
        btl::BattleMonsterDraw2::getSingleton()->getMonster(target->haveStatusInfo_.getDrawCtrlId()).loadPaletteAnim(0);
    }
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusBukiminaHikari);
    target->haveStatusInfo_.actionDefence_.unk00_ = 0;
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusMahokite);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusMahokanta);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusDefenceChange);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusFubaha);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusBaikiruto);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusMosyasu);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusMahoton);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusManusa);
    target->haveStatusInfo_.statusChange_.unkfunc_dqv_02012c60(status::StatusChange::StatusDragoram);
}

THUMB int status::BaseActionStatus::actionTypeNone(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int ret = 1;
    char effect = playerEffectValue_;
    if (actionIndex_ == 0x157) {
        ret = 0;
    }
    if (actionIndex_ == 0x125) {
        ret = 0;
    }
    if (actionIndex_ == 0x156) {
        ret = 0;
    }
    if (actionIndex_ == 0x119) {
        ret = 0;
    }
    if (actionIndex_ == 0xbe) {
        ret = 0;
    }
    if (actionIndex_ == 0x1b9 && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1ba) {
        target->haveStatusInfo_.setAllKaishin(true);
    }
    if (actionIndex_ == 0x1c3 && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1c5 && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1ce && target->characterType_ == MONSTER) {
        characterClearOut(target, (MonsterDrop)0);
    }
    if (actionIndex_ == 0x1c8) {
        target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -effect);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(effect);
        target->haveStatusInfo_.setDamage(false);
    }
    if (actionIndex_ == 0x1d4) {
        if (target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, 0x3ff);
            target->haveStatusInfo_.unk_dqv_a0 = 1;
            target->setRebirthAnimation();
            target->haveStatusInfo_.setStatusChangeRelease(true);
        } else {
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, 0x3ff);
        }
    }
    if (actionIndex_ == 0x9e) {
        kingSlimeFlag_ = 1;
    }
    // Megazaru
    if (actionIndex_ == 0x3f) {
        int rebirth = 1;
        if (target == 0) {
            return rebirth;
        }
        if (target->characterType_ == MONSTER) {
            int call = btl::BattleMonsterDraw2::getSingleton()->isCallFriend(target->characterIndex_);
            rebirth = 0;
            if (g_monster.getMonsterCountInGroupExist(0) == 0) {
                rebirth = 1;
            } else if (g_monster.getMonsterCountInGroupExist(1) == 0) {
                rebirth = 1;
            } else if (g_monster.getMonsterCountInGroupExist(2) == 0) {
                rebirth = 1;
            } else if (g_monster.getMonsterCountInGroupExist(3) == 0) {
                rebirth = 1;
            }
            if (call && rebirth) {
                rebirth = 1;
            } else {
                rebirth = 0;
                ret = 0;
            }
        }
        flag_.flag_ |= 4;
        if (target->haveStatusInfo_.isDeath()) {
            flag_.flag_ |= 1;
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.setMegazaruRebirth(true);
        } else {
            flag_.flag_ |= 2;
            target->haveStatusInfo_.setMegazaruRecovery(true);
        }
        if (rebirth) {
            target->haveStatusInfo_.getHp();
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, 0x3ff);
            target->haveStatusInfo_.unk_dqv_a0 = 1;
            if (actor->characterType_ == MONSTER) {
                actor->haveStatusInfo_.haveStatus_.setExp(0);
                actor->haveStatusInfo_.haveStatus_.gold_ = 0;
            }
            ret = 1;
            if (target->characterType_ == MONSTER && target->haveStatusInfo_.isMegazaruRebirth()) {
                int ctrl = btl::BattleMonsterDraw2::getSingleton()->setup(target->characterGroup_, target->characterIndex_, 0);
                btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).startAnimation(0x21);
                btl::BattleMonsterDraw2::getSingleton()->getMonster(ctrl).setFirstAnimationIndex(0);
                target->haveStatusInfo_.setDrawCtrlId(ctrl);
                target->haveStatusInfo_.haveStatus_.setupMonsterReward();
                target->setRebirthAnimation();
            }
        } else if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, 0x3ff);
            ret = 1;
        } else {
            target->haveStatusInfo_.setMosyasExec(true);
        }
    }
    // Riremito
    if (actionIndex_ == 0x82) {
        ret = status::execRiremito();
        if (ret) {
            unkfunc_dqv_02034660();
        }
    }
    // Rura
    if (actionIndex_ == 0x81 || actionIndex_ == 0x11e) {
        ret = status::execRula();
    }
    if (actionIndex_ == 0x13b || actionIndex_ == 0x137) {
        if (status::execRula() == 1) {
            if (data_020d45f8.unk_7c == 0) {
                ret = 0;
            } else {
                ret = 1;
            }
        } else {
            ret = 0;
        }
    }
    // Lanaruta
    if (actionIndex_ == 0x86) {
        if (g_GlobalDQ4.isPartId(4)) {
            ret = status::execLanaruta();
        } else if (g_GlobalDQ4.isPartId(6)) {
            if (!g_Stage.isLanaruta() || g_Stage.isLanarutaDisable() || g_Stage.unk_dqv_ac) {
                ret = 0;
            } else {
                ret = 1;
            }
        }
        if (ret) {
            unkfunc_dqv_02034660();
        }
    }
    if (actionIndex_ == 0x14b) {
        ret = 0;
        if (data_020d4478.getTimeZone() != 4) {
            if (g_GlobalDQ4.isPartId(4)) {
                if (status::execLanaruta() && g_Stage.unkfunc_dqv_02039440()) {
                    ret = 1;
                }
            } else if (g_GlobalDQ4.isPartId(6)) {
                if (!g_Stage.isLanaruta() || g_Stage.isLanarutaDisable() || g_Stage.unk_dqv_ac || !g_Stage.unkfunc_dqv_02039440()) {
                    ret = 0;
                } else {
                    ret = 1;
                }
            }
            if (ret) {
                unkfunc_dqv_02034660();
            }
        }
    }
    // Impas
    if (actionIndex_ == 0x84) {
        if (status::execImpas()) {
            ret = 1;
        } else {
            ret = 0;
        }
    }
    // Toramana
    if (actionIndex_ == 0x85) {
        status::StageStatus::setToramana(1);
    }
    if (actionIndex_ == 0x120 || actionIndex_ == 0x126) {
        ret = 0;
        if (g_GlobalDQ4.isPartId(6) == 1 && data_0209d6cc.getFieldType() == 0) {
            ret = unkfunc_dqv_ov005_02130e54()->player_.carrier2_.canGetOff();
        }
    }
    if (actionIndex_ == 0x88 || actionIndex_ == 0x176) {
        ret = status::unkfunc_dqv_020218ac();
    }
    if (actionIndex_ == 0x8a) {
        if (!g_GlobalDQ4.isPartId(4)) {
            ret = 0;
        } else if (!TownFurnitureManager::getSingleton()->searchFloorItem()) {
            ret = 0;
        }
    }
    if (actionIndex_ == 0x8b) {
        if (g_Stage.isEncount() && encount::Encount::getSingleton()->enable_) {
            if (g_GlobalDQ4.isPartId(4)) {
                if (!TownPlayerManager::getSingleton()->isSaveAndBattleOK()) {
                    ret = 0;
                } else {
                    encount::Encount::getSingleton()->forceEncount();
                    ret = 1;
                }
            } else {
                encount::Encount::getSingleton()->forceEncount();
                ret = 1;
            }
        } else {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xfe) {
        if (target->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
            target->haveStatusInfo_.statusChange_.release(status::StatusChange::StatusMosyasu);
            target->haveStatusInfo_.setStatusChangeInBattle(status::HaveStatusInfo::ResultAction);
            target->setMosyasRelease();
            target->haveStatusInfo_.setStatusChangeRelease(true);
            actor->haveStatusInfo_.setDisableTextureCache(true);
        } else {
            ret = 0;
        }
    }
    if (actionIndex_ == 0x119) {
        ret = 0;
    }
    if (actionIndex_ == 0xdb) {
        ret = 0;
    }
    if (actionIndex_ == 0xdc) {
        ret = 0;
    }
    if ((actionIndex_ == 0x48 || actionIndex_ == 0x1a6) && actor->characterType_ == MONSTER) {
        characterClearOut(actor, (MonsterDrop)0);
        if (actor->haveStatusInfo_.isDeath()) {
            actor->haveStatusInfo_.setDisappearFlag(false);
            actor->haveStatusInfo_.unkfunc_dqv_020102ac(true);
            actor->haveBattleStatus_.escape_ = 1;
            actor->setEscapeAnimation();
        }
        if (actionIndex_ == 0x48) {
            actor->haveStatusInfo_.unkfunc_dqv_0200f4f8(true);
        }
    }
    if (actionIndex_ == 0x19e) {
        work_ = actor->haveStatusInfo_.haveEquipment_.getEquipItem(ITEM_ARMOR, 0);
        actor->haveStatusInfo_.resetEquipment2(ITEM_ARMOR);
    }
    // the actor goes to the front
    if (actionIndex_ == 0x19f) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCarriageOutCount();
        int index[4] = {-1, -1, -1, -1};
        for (int i = 0; i < count; i++) {
            index[i] = i;
        }
        int order[4] = {-1, -1, -1, -1};
        for (int i = 0; i < count; i++) {
            if (actor->haveStatusInfo_.haveStatus_.playerIndex_ == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
                switch (i) {
                case 0:
                    order[0] = index[0];
                    order[1] = index[1];
                    order[2] = index[2];
                    order[3] = index[3];
                    break;
                case 1:
                    order[0] = index[1];
                    order[1] = index[0];
                    order[2] = index[2];
                    order[3] = index[3];
                    break;
                case 2:
                    order[0] = index[2];
                    order[1] = index[0];
                    order[2] = index[1];
                    order[3] = index[3];
                    break;
                case 3:
                    order[0] = index[3];
                    order[1] = index[0];
                    order[2] = index[1];
                    order[3] = index[2];
                    break;
                }
                break;
            }
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    }
    if (actionIndex_ == 0x1aa) {
        target->haveStatusInfo_.statusChange_.setup2(status::StatusChange::StatusSpazz, 1);
    }
    if (actionIndex_ == 0x1a4) {
        int damage = dssrand::rand(3) + 4;
        actor->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        actor->haveStatusInfo_.setDamage(true);
        actor->haveStatusInfo_.setUseActionEffectValue(damage);
        actor->haveStatusInfo_.setDamage(false);
    }
    if (actionIndex_ == 0x1de) {
        int damage = getEffectValue(target);
        actor->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -damage);
        actor->haveStatusInfo_.setDamage(true);
        actor->haveStatusInfo_.setUseActionEffectValue(damage);
        actor->haveStatusInfo_.setDamage(false);
    }
    return ret;
}

THUMB void status::BaseActionStatus::characterClearOut(status::CharacterStatus* chara, status::BaseActionStatus::MonsterDrop drop)
{
    if (drop == GoldExp) {
        chara->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1023);
        chara->haveStatusInfo_.setUseActionEffectValue(0);
    } else if (drop == Gold) {
        chara->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1023);
        chara->haveStatusInfo_.haveStatus_.setExp(0);
        chara->haveStatusInfo_.setUseActionEffectValue(0);
    } else {
        chara->haveStatusInfo_.addHpInBattle(status::HaveStatusInfo::ResultAction, -1023);
        chara->haveStatusInfo_.haveStatus_.setExp(0);
        chara->haveStatusInfo_.haveStatus_.gold_ = 0;
        chara->haveStatusInfo_.setUseActionEffectValue(0);
    }
    if (chara->haveStatusInfo_.isDeath()) {
        chara->haveStatusInfo_.setDisappearFlag(true);
        chara->setDisappearAnimation();
    }
}

THUMB void status::BaseActionStatus::setMonsterChange(int flag)
{
    if (flag) {
        flag_.flag_ |= 0x20;
    } else {
        flag_.flag_ &= ~0x20;
    }
}

THUMB bool status::BaseActionStatus::isMonsterChange()
{
    if (flag_.flag_ & 0x20) {
        return true;
    }
    return false;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_020212a4(int actionIndex)
{
    if (actionIndex == 0x47) {
        return 1;
    }
    return 0;
}

THUMB int status::BaseActionStatus::unkfunc_dqv_020212b0(int actionIndex)
{
    if (actionIndex == 0x47) {
        return 1;
    }
    if (actionIndex == 0x191) {
        return 1;
    }
    if (actionIndex == 0x192) {
        return 1;
    }
    if (actionIndex == 0x1f3) {
        return 1;
    }
    return 0;
}

// DQV's file read eventBattle_ (set by ov000's BattleRoot) in a function its
// linker removed: without a reader the compiler leaves it out of the .bss order.
// Never called; listed in config/eur/dropped.txt.
THUMB int BaseActionStatus_dqvRemoved()
{
    return status::BaseActionStatus::eventBattle_;
}
