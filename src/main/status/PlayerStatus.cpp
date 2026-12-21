// Dragon Quest V: from DQIV-DECOMP's src/main/status/PlayerStatus.cpp, changed to DQV's
// (DQV keeps a character index beside the party index; store() replaces the
// save/load pair (HaveStatusInfo::store); all the walk effects run on encounter
// ground only, every fourth step, the rings and shoes clear their counts when not
// worn; a fourth kind of damaging floor; a walk check the field's damage walk
// calls on the leader; a sixth CharacterStatus virtual)
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/HaveEquipment.hpp"

THUMB status::PlayerStatus::PlayerStatus()
{
    clearWalkDamage(1);
}

THUMB status::PlayerStatus::~PlayerStatus()
{
}

THUMB void status::PlayerStatus::setup(int index)
{
    this->index_ = index;
    if (index >= 0x10) {
        this->charaIndex_ = (index - 0x10) / 3 + 0x10;
    } else {
        this->charaIndex_ = index;
    }
    this->characterType_ = PLAYER;
    this->haveStatusInfo_.setup(index, 1);
    this->haveStatusInfo_.haveBattleStatus_ = &this->haveBattleStatus_;
    this->haveBattleStatus_.setup(PLAYER, 0, this->charaIndex_);
    this->haveBattleStatus_.haveStatusInfo_ = &this->haveStatusInfo_;
    this->arrayIndex_ = index;
}

THUMB void status::PlayerStatus::store()
{
    this->haveStatusInfo_.store();
}

THUMB void status::PlayerStatus::levelup(int level)
{
    if (this->haveStatusInfo_.haveStatus_.isGrowType()) {
        this->haveStatusInfo_.levelup(level);
    }
}

THUMB void status::PlayerStatus::setBestCondition()
{
    this->haveStatusInfo_.haveStatus_.addHp(1000);
    this->haveStatusInfo_.haveStatus_.addMp(1000);
}

THUMB bool status::PlayerStatus::walkDamage(StageDamage damage)
{
    bool result = false;

    if (this->haveStatusInfo_.isDeath()) {
        return result;
    }

    switch (damage) {
    case Barrier:
        if (status::StageStatus::isToramana() == 0) {
            setNearDeath(0xf);
            result = true;
        }
        break;
    case Poison:
        if (status::StageStatus::isToramana() == 0) {
            setNearDeath(1);
            result = true;
        }
        break;
    case StageDamageUnk2:
        if (status::StageStatus::isToramana() == 0) {
            setNearDeath(1);
            result = true;
        }
        break;
    case None:
        break;
    }

    return result;
}

THUMB bool status::PlayerStatus::walkNormal()
{
    bool result = false;

    this->walkCount_++;
    if (this->walkCount_ < 0x10) {
        return result;
    }

    this->walkCount_ = 0;

    if (this->haveStatusInfo_.isDeath()) {
        return result;
    }

    if (g_Stage.isEncount()) {
        if (this->setWalkEffectPoison()) {
            result = true;
        }
        if (this->setWalkEffectZombiMail()) {
            result = true;
        }
        this->setWalkEffectLuckShoes();
        this->setWalkEffectLuckHat();
        if (this->setWalkEffectGoddessRing()) {
            result = true;
        }
        if (this->setWalkEffectLifeRing()) {
            result = true;
        }
    }

    return result;
}

// DQV: called on the leader by the field's damage walk (CommonWalkDamage::checkWalk)
THUMB void status::PlayerStatus::unkfunc_dqv_0200b850()
{
    if (this->walkCount_ == 0 && g_Stage.isEncount()) {
        this->haveStatusInfo_.statusChange_.unkfunc_dqv_02012f48();
    }
}

THUMB bool status::PlayerStatus::setWalkEffectPoison()
{
    bool result = false;

    if (this->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
        if (this->walkCountPoison_ % 4 == 3) {
            this->setNearDeath(1);
            result = true;
        }
        this->walkCountPoison_++;
    }

    return result;
}

THUMB bool status::PlayerStatus::setWalkEffectZombiMail()
{
    bool result = false;

    if (this->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
        if (this->walkCountZombieMail_ % 4 == 3) {
            int damage = this->haveStatusInfo_.haveStatus_.getHpMax() / 6;
            if (damage == 0) {
                damage = 1;
            }
            this->setNearDeath(damage);
            result = true;
        }
        this->walkCountZombieMail_++;
    }

    return result;
}

THUMB void status::PlayerStatus::setWalkEffectLuckShoes()
{
    if (this->haveStatusInfo_.haveEquipment_.isEquipItem(0x93)) {
        if (this->walkCountLuckShoes_ % 4 == 3) {
            this->haveStatusInfo_.addMp(1);
        }
        this->walkCountLuckShoes_++;
    } else {
        this->walkCountLuckShoes_ = 0;
    }
}

THUMB void status::PlayerStatus::setWalkEffectLuckHat()
{
    if (this->haveStatusInfo_.haveEquipment_.isEquipItem(0xa0)) {
        this->haveStatusInfo_.addBaseHp(1);
        this->walkCountLuckHat_++;
    } else {
        this->walkCountLuckHat_ = 0;
    }
}

THUMB bool status::PlayerStatus::setWalkEffectGoddessRing()
{
    bool result = false;

    if (this->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusCurse4)) {
        if (this->walkCountGoddessRing_ % 4 == 3) {
            if (this->haveStatusInfo_.getHp() > 1) {
                this->haveStatusInfo_.addBaseHp(-1);
                result = true;
            }
        }
        this->walkCountGoddessRing_++;
    } else {
        this->walkCountGoddessRing_ = 0;
    }

    return result;
}

THUMB bool status::PlayerStatus::setWalkEffectLifeRing()
{
    bool result = false;

    if (this->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusCurse5)) {
        if (this->walkCountLifeRing_ % 4 == 3) {
            this->haveStatusInfo_.addMp(-1);
            result = true;
        }
        this->walkCountLifeRing_++;
    } else {
        this->walkCountLifeRing_ = 0;
    }

    return result;
}

THUMB void status::PlayerStatus::clearWalkDamage(int flag)
{
    this->walkCount_ = 0;
    this->walkCountBarrier_ = 0;
    if (flag) {
        this->walkCountPoison_ = 0;
        this->walkCountZombieMail_ = 0;
        this->walkCountLuckShoes_ = 0;
        this->walkCountLuckHat_ = 0;
        this->walkCountGoddessRing_ = 0;
        this->walkCountLifeRing_ = 0;
    }
}

THUMB void status::PlayerStatus::setNearDeath(int damage)
{
    int currentHp;
    currentHp = this->haveStatusInfo_.getHp();
    if (currentHp - damage >= 1) {
        this->haveStatusInfo_.addBaseHp(-damage);
    } else {
        this->haveStatusInfo_.addBaseHp(-(currentHp - 1));
    }
}

THUMB void status::PlayerStatus::execStartOfRound()
{
    if (this->haveStatusInfo_.haveStatus_.battleCommand_ != COMMAND_MEIREISASERO) {
        this->haveBattleStatus_.setSelectCommand(status::HaveBattleStatus::AISelect, 0);
    }
}

THUMB void status::PlayerStatus::execOfRound()
{
    this->haveStatusInfo_.statusChange_.execStartOfTurn();
    this->haveStatusInfo_.statusChange_.execEndOfTurn();

    if (this->haveStatusInfo_.statusChange_.getExecMessage1(status::StatusChange::StatusDragoram)) {  // DQV's Dragoram
        this->haveBattleStatus_.changeMonsterReverse();
    }

    if (this->haveStatusInfo_.statusChange_.isRelease()) {
        this->haveStatusInfo_.statusChange_.getReleaseMessage();
    }

    this->haveStatusInfo_.statusChange_.execEndOfRound();
}

THUMB void status::PlayerStatus::print()
{
}

THUMB void status::PlayerStatus::printAction()
{
}

extern "C" ARM bool _ZN6status15CharacterStatus14isDeathDisableEv(status::CharacterStatus* self) {
    return 0;
}

extern "C" ARM void _ZN6status15CharacterStatus16setMosyasReleaseEv(status::CharacterStatus* self) {
}

extern "C" ARM void _ZN6status15CharacterStatus15setMosyasChangeEi(status::CharacterStatus* self, int monsterIndex) {
}

extern "C" ARM void _ZN6status15CharacterStatus20unkfunc_dqv_0200bb30EPS0_(status::CharacterStatus* self, status::CharacterStatus* target) {
}
