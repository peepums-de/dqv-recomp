// Dragon Quest V: from DQIV-DECOMP's src/main/status/ActionExec.cpp, changed to DQV's
// (main 0x020212E0-0x02021B4A): DQV adds the weapon checks at the start and
// a damage without the random part, works in hundredths, keeps
// dss::getRandomVariation here (where DQIV had status::getRandomVariation),
// checks the parts by DQV's numbers and drops parupunte and Mosyas.
#include "ov003/btl/BattleMonster.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/status/ActionExec.hpp"
#include "main/status/BaseActionMessage.hpp"
#include "main/status/MonsterStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Random.hpp"
#include "ov003/status/MonsterParty.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownFurniture.hpp"

status::CallMonsterInfo CallMonster;
status::CharacterStatus* callMonsterStatus_[12];

THUMB int status::unkfunc_dqv_020212e0(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == NULL) {
        return 0;
    }
    if (UseAction::func_020220b4(actionIndex)) {
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x11)) {
            return 1;
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x34)) {
            return 1;
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x102)) {
            return 1;
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x103)) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::unkfunc_dqv_02021348(status::CharacterStatus* actor)
{
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x17)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x35)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x36)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x37)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x38)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3b)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x39)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3a)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3b)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3c)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3d)) {
        return 1;
    }
    return 0;
}

THUMB int status::unkfunc_dqv_0202142c(status::CharacterStatus* actor)
{
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x38)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3b)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x39)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3a)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3c)) {
        return 1;
    }
    return 0;
}

THUMB int status::unkfunc_dqv_02021498(status::CharacterStatus* actor)
{
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x17)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x35)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x36)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x37)) {
        return 1;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x3d)) {
        return 1;
    }
    return 0;
}

THUMB int status::getUsuallyAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int attack = actor->haveStatusInfo_.getAttack(0);
    int defence = target->haveStatusInfo_.getDefence(0);
    int damage = (attack - defence / 2) / 2;
    int result = 0;

    if (damage <= 0) {
        result = dssrand::rand(2);
    } else {
        if (target->characterType_ == PLAYER) {
            int x = attack / 12;
            if (damage <= x) {
                result = dssrand::rand(x);
            } else if (damage < 8) {
                result = damage - 1 + dssrand::rand(3);
            } else {
                result = ((damage * 700) / 8 + (dssrand::rand(256) * ((damage * 100) / 4 + 100)) / 256) / 100;
            }
        }
        if (target->characterType_ == MONSTER) {
            if (damage < 8) {
                result = damage - 1 + dssrand::rand(3);
            } else {
                result = ((damage * 700) / 8 + (((damage * 100) / 4 + 100) * dssrand::rand(256)) / 256) / 100;
            }
        }
    }

    if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        result = getKaishinAttackEffectValue(actor, target);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fdc8()) {
        result = getTsukon1AttackEffectValue(actor);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        result = getTsukon2AttackEffectValue(actor);
    }

    return result;
}

THUMB int status::unkfunc_dqv_0202163c(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int attack = actor->haveStatusInfo_.getAttack(0);
    int defence = target->haveStatusInfo_.getDefence(0);
    int damage = (attack - defence / 2) / 2;
    int result = 0;

    if (damage > 0) {
        if (target->characterType_ == PLAYER) {
            int x = attack / 12;
            if (damage <= x) {
                result = dssrand::rand(x);
            } else if (damage < 8) {
                result = damage - 1;
            } else {
                result = (damage * 700) / 8 / 100;
            }
        }
        if (target->characterType_ == MONSTER) {
            if (damage < 8) {
                result = damage - 1 + dssrand::rand(3);
            } else {
                result = (damage * 700) / 8 / 100;
            }
        }
    }

    if (actor->haveStatusInfo_.unkfunc_dqv_0200fd88()) {
        result = getKaishinAttackEffectValue(actor, target);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fdc8()) {
        result = getTsukon1AttackEffectValue(actor);
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_0200fe08()) {
        result = getTsukon2AttackEffectValue(actor);
    }

    return result;
}

THUMB int status::getKaishinAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int attack = actor->haveStatusInfo_.getAttack(0);
    target->haveStatusInfo_.getDefence(0);
    return ((dssrand::rand(11) + 64) * attack) / 64;
}

THUMB int status::getTsukon1AttackEffectValue(status::CharacterStatus* actor)
{
    return dss::getRandomVariation(actor->haveStatusInfo_.getAttack(0), 0, 5);
}

THUMB int status::getTsukon2AttackEffectValue(status::CharacterStatus* actor)
{
    return actor->haveStatusInfo_.getAttack(0) * 5;
}

THUMB int dss::getRandomVariation(int value, int under, int over)
{
    return value * (100 - under + dssrand::rand(under + over + 1)) / 100;
}

THUMB int status::execRula()
{
    if (g_Stage.isRula() == 0) {
        return 0;
    }
    if (g_Stage.isRulaDisable() == 0) {
        return 1;
    }
    return 0;
}

THUMB int status::execRiremito()
{
    if (g_Stage.isRiremito() == 0) {
        return 0;
    }
    if (g_Stage.isRiremitoDisable()) {
        return 0;
    }
    if (data_020d45f8.unk_70 == 0) {
        return 0;
    }
    if (g_GlobalDQ4.isPartId(4)) {
        return 1;
    }
    return 0;
}

THUMB int status::execImpas()
{
    if (g_GlobalDQ4.isPartId(4) == 1) {
        int mapObj = TownPlayerManager::getSingleton()->getInpasMapObj();
        int r = TownFurnitureManager::getSingleton()->checkCoffer(mapObj);
        if (mapObj == 0 || r == 0) {
            return 0;
        }
        int type = TownFurnitureManager::getSingleton()->getCofferType(mapObj);
        if (type == 0x44 || type == 0x33) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::execLanaruta()
{
    if (!g_Stage.isLanaruta()) {
        return 0;
    }
    if (g_Stage.isLanarutaDisable()) {
        return 0;
    }
    if (g_Stage.unk_dqv_ac) {
        return 0;
    }
    if (g_GlobalDQ4.isPartId(4)) {
        if (data_020d45f8.unk_74 == -1) {
            return 0;
        }
        if (data_020d45f8.unk_78 == 0) {
            return 0;
        }
    }
    return 1;
}

THUMB int status::unkfunc_dqv_020218ac()
{
    if (g_GlobalDQ4.isPartId(5)) {
        return 0;
    }
    if (g_GlobalDQ4.isPartId(6)) {
        return 0;
    }
    g_GlobalDQ4.isPartId(4);
    return 1;
}

THUMB int status::unkfunc_dqv_020218e0()
{
    if (g_Stage.isEncount()) {
        return 1;
    }
    return 0;
}

THUMB void status::initCallMonster()
{
    CallMonster.callMonsterIndex_ = 0;
    CallMonster.callMonsterCount_ = 0;
    for (int i = 0; i < 12; i++) {
        callMonsterStatus_[i] = 0;
    }
}

THUMB void status::addCallMonster(status::CharacterStatus* status)
{
    callMonsterStatus_[CallMonster.callMonsterCount_] = status;
    CallMonster.callMonsterCount_ = CallMonster.callMonsterCount_ + 1;
    status->haveStatusInfo_.setCallFriend(1);
    int hpMax = status->haveStatusInfo_.getHpMax();
    unsigned short hp = (unsigned short)(dssrand::rand(25) + 76) * hpMax / 100;
    if (hp == 0) {
        hp = 1;
    }
    status->haveStatusInfo_.setHp(hp);
}

THUMB int status::getCallMonsterCount() {
    return CallMonster.callMonsterCount_;
}

THUMB status::CharacterStatus* status::getCallMonsterStatus(int index) {
    return callMonsterStatus_[index];
}

THUMB void status::setCallMonster(int flag) {
    CallMonster.callMonsterFlag_ = flag;
}

THUMB int status::isCallMonster() {
    return CallMonster.callMonsterFlag_;
}

THUMB int status::callDifferentMonster(int index, int monsterIndex)
{
    CallMonster.callMonsterIndex_ = monsterIndex;
    if (btl::BattleMonsterDraw2::getSingleton()->isCallFriend(monsterIndex) != 0
        && g_monster.getCount() < 0xC) {
        if (index != -1) {
            if (g_monster.getMonsterCountInGroup(index) == 8) {
                return 0;
            }
            if (g_monster.getMonsterCountInGroup(index) == 8) {
                return 0;
            }
            addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(index, monsterIndex, 0)));
            setCallMonster(1);
            return 1;
        } else {
            int found = g_monster.getMonsterGroupForMonsterIndex(monsterIndex);
            if (found != -1) {
                if (g_monster.getMonsterCountInGroup(found) == 8) {
                    return 0;
                }
                addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(found, monsterIndex, 0)));
                setCallMonster(1);
                return 1;
            }
            if (g_monster.getMonsterCountInGroupExist(0) == 0) {
                addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(0, monsterIndex, 0)));
                setCallMonster(1);
                return 1;
            }
            if (g_monster.getMonsterCountInGroupExist(1) == 0) {
                addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(1, monsterIndex, 0)));
                setCallMonster(1);
                return 1;
            }
            if (g_monster.getMonsterCountInGroupExist(2) == 0) {
                addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(2, monsterIndex, 0)));
                setCallMonster(1);
                return 1;
            }
            if (g_monster.getMonsterCountInGroupExist(3) == 0) {
                addCallMonster((status::CharacterStatus*)g_monster.getMonsterStatus(((status::MonsterPartyWithDraw*)&g_monster)->MonsterPartyWithDraw::add(3, monsterIndex, 0)));
                setCallMonster(1);
                return 1;
            }
        }
    }
    return 0;
}

THUMB void status::unkfunc_dqv_02021b14(status::CharacterStatus* actor)
{
    if (actor->haveStatusInfo_.unkfunc_dqv_02010154() && actor->haveStatusInfo_.statusChange_.isEnable((status::StatusChange::Status)0x23)) {
        actor->haveStatusInfo_.unkfunc_dqv_02010130(false);
        actor->haveStatusInfo_.statusChange_.release((status::StatusChange::Status)0x23);
    }
}
