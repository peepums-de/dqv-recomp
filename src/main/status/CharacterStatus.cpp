// Dragon Quest V: from DQIV-DECOMP's src/main/status/CharacterStatus.cpp, changed to DQV's
// (no menu flag reads, no multi-damage animations; an attack check beside the
// action check; the added damage can be cleared; print and printAction are
// ARM, after the rest)
#include "main/status/CharacterStatus.hpp"

THUMB status::CharacterStatus::CharacterStatus()
{
    this->characterIndex_ = -1;
    this->menuStatusFlag_.flag_ = 0;
    this->damageAnimation_ = NoAnim;
    this->damageAnimationMulti_ = NoAnim;
    this->damageAnimationFlag_.flag_ = 0;
    this->type_.flag_ = 0;
}

THUMB status::CharacterStatus::~CharacterStatus()
{
}

THUMB int status::CharacterStatus::isActionEnable()
{
    return this->haveStatusInfo_.isActionEnable();
}

THUMB int status::CharacterStatus::isAttackEnable()
{
    return this->haveStatusInfo_.isAttackEnable();
}

THUMB void status::CharacterStatus::setup(CharacterType type, int group, int index)
{
    if (type == MONSTER) {
        this->haveStatusInfo_.setup(index, 0);
        this->haveStatusInfo_.haveBattleStatus_ = &this->haveBattleStatus_;
        this->haveBattleStatus_.setup(MONSTER, group, index);
        this->haveBattleStatus_.haveStatusInfo_ = &this->haveStatusInfo_;
    }
    this->menuStatusFlag_.flag_ = 0;
}

THUMB void status::CharacterStatus::setMenuStatusFlag(status::HaveStatusInfo::DiffStatus status)
{
    this->menuStatusFlag_.flag_ = 0;
    this->menuStatusFlag_.flag_ |= 1 << status;
}

THUMB void status::CharacterStatus::setNoneAnimation()
{
    this->damageAnimationFlag_.flag_ = 0;
    this->damageAnimation_ = NoAnim;
    this->damageAnimationMulti_ = NoAnim;
}

THUMB void status::CharacterStatus::setDamageAnimation()
{
    this->damageAnimationFlag_.flag_ |= 1;
}

THUMB void status::CharacterStatus::clearDamageAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~1;
}

THUMB bool status::CharacterStatus::isDamageAnimation()
{
    return (this->damageAnimationFlag_.flag_ & 1);
}

THUMB void status::CharacterStatus::setAddDamageAnimation()
{
    this->damageAnimationFlag_.flag_ |= 0x100;
}

THUMB void status::CharacterStatus::clearAddDamageAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~0x100;
}

THUMB void status::CharacterStatus::setDeathAnimation()
{
    this->damageAnimationFlag_.flag_ |= 2;
}

THUMB void status::CharacterStatus::clearDeathAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~2;
}

THUMB bool status::CharacterStatus::isDeathAnimation()
{
    if (this->damageAnimationFlag_.flag_ & 2) {
        return 1;
    }
    return 0;
}

THUMB void status::CharacterStatus::setDisappearAnimation()
{
    this->damageAnimationFlag_.flag_ |= 4;
}

THUMB void status::CharacterStatus::clearDisappearAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~4;
}

THUMB bool status::CharacterStatus::isDisappearAnimation()
{
    if (this->damageAnimationFlag_.flag_ & 4) {
        return 1;
    }
    return 0;
}

THUMB void status::CharacterStatus::setEscapeAnimation()
{
    this->damageAnimationFlag_.flag_ |= 0x80;
}

THUMB void status::CharacterStatus::clearEscapeAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~0x80;
}

THUMB bool status::CharacterStatus::isEscapeAnimation()
{
    if (this->damageAnimationFlag_.flag_ & 0x80) {
        return 1;
    }
    return 0;
}

THUMB void status::CharacterStatus::setRebirthAnimation()
{
    this->damageAnimationFlag_.flag_ |= 0x200;
}

THUMB void status::CharacterStatus::clearRebirthAnimation()
{
    this->damageAnimationFlag_.flag_ &= ~0x200;
}

THUMB bool status::CharacterStatus::isRebirthAnimation()
{
    if (this->damageAnimationFlag_.flag_ & 0x200) {
        return 1;
    }
    return 0;
}

ARM void status::CharacterStatus::printAction()
{
}

ARM void status::CharacterStatus::print()
{
}
