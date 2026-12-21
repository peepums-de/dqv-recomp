// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/CommonWalkDamage.cpp, changed to DQV's
// (four damaging floors; holy water and the other walking effects (StatusChange's
// statics 0x2B, 0x2C, 0x2F) change the encounter count; the leader's walk check; a
// floor that sets an effect on the member; a second sound timer; the stride of a
// floor kind)
#include "main/cmn/CommonWalkDamage.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/encount/Encount.hpp"
#include "main/sound/SoundManager.hpp"

int cmn::CommonWalkDamage::topStride_;
int cmn::CommonWalkDamage::partyStride_;
int cmn::CommonWalkDamage::walkCount_;
int cmn::CommonWalkDamage::effectFlag_;
int cmn::CommonWalkDamage::damageFlag_;
int cmn::CommonWalkDamage::encountFlag_;
int cmn::CommonWalkDamage::memberDamage_;
cmn::MembaerDamage cmn::CommonWalkDamage::partyDamage_[4];
signed char cmn::CommonWalkDamage::damage_[82];

THUMB void cmn::CommonWalkDamage::setup()
{
    for (int i = 0; i < 82; i++) {
        damage_[i] = None;
    }
    for (int i = 0; i < 4; i++) {
        partyDamage_[i].type = None;
    }
    memberDamage_ = 0;
    effectFlag_ = 1;
    damageFlag_ = 1;
    encountFlag_ = 1;
    seCounter_ = -1;
    effectWait_ = -1;
    effectOn_ = 0;
}

THUMB void cmn::CommonWalkDamage::clear()
{
    for (int i = 0; i < 82; i++) {
        damage_[i] = None;
    }
    for (int i = 0; i < 4; i++) {
        partyDamage_[i].type = None;
    }
    memberDamage_ = 0;
    seCounter_ = -1;
}

THUMB bool cmn::CommonWalkDamage::checkWalkStride()
{
    bool result = false;
    if (partyDamage_[0].frame % getStride(partyDamage_[0].type) == 0) {
        result = true;
    }

    int type = partyDamage_[0].type;
    damage_[0] = type;
    if (type != None) {
        partyDamage_[0].frame++;
    }

    status::g_Party.setBattleMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 1; i < count; i++) {
        partyDamage_[i].frame++;
        partyDamage_[i].type = damage_[i * partyStride_ - 1];
        if ((damage_[i * partyStride_ - 1] != None && damage_[i * partyStride_] == None) || partyDamage_[i].frame >= getStride(partyDamage_[i].type)) {
            partyDamage_[i].counter = 0;
            partyDamage_[i].frame = 0;
        }
    }

    int total = partyStride_ * status::g_Party.getCarriageOutCount();
    for (int i = 0; i < total; i++) {
        damage_[total - i] = damage_[total - i - 1];
    }

    walkCount_++;
    return result;
}

THUMB int cmn::CommonWalkDamage::getStride(int type)
{
    switch (type) {
    case Barrier:
    case Poison:
    case StageDamageUnk2:
        return topStride_;
    }
    return 8;
}

THUMB void cmn::CommonWalkDamage::checkWalk(dss::Fix32Vector3& pos, dss::Fix32Vector3& prevPos)
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCarriageOutCount();
    int damage = None;

    if (pos != prevPos) {
        if (checkBarrier() == 1) {
            partyDamage_[0].type = Barrier;
            memberDamage_ = 1;
        } else if (checkPoison() == 1) {
            partyDamage_[0].type = Poison;
            memberDamage_ = 1;
        } else if (checkSurface15() == 1) {
            partyDamage_[0].type = StageDamageUnk2;
            memberDamage_ = 1;
        } else if (checkSurface9() == 1) {
            partyDamage_[0].type = 10;
            memberDamage_ = 1;
        } else {
            partyDamage_[0].type = None;
            partyDamage_[0].frame = 0;
        }

        if (encountFlag_ == 1) {
            if (status::StatusChange::status2b_.isEnable()) {
                status::PlayerStatus* hero = status::PartyStatus::unkfunc_dqv_02033e08();
                if (hero->haveStatusInfo_.haveStatus_.level_ < encount::Encount::getSingleton()->tile_.level_ + 5) {
                    encount::Encount::getSingleton()->execWalk();
                }
            } else if (status::StatusChange::status2c_.isEnable()) {
                if (status::StatusChange::status2c_.count_ % 4) {
                    encount::Encount::getSingleton()->execWalk();
                }
            } else if (status::StatusChange::status2f_.isEnable()) {
                encount::Encount::getSingleton()->execWalk();
                encount::Encount::getSingleton()->execWalk();
                encount::Encount::getSingleton()->execWalk();
                encount::Encount::getSingleton()->execWalk();
            } else {
                encount::Encount::getSingleton()->execWalk();
            }
            status::g_Party.getPlayerStatus(0)->unkfunc_dqv_0200b850();
        }
        if (memberDamage_ == 1 && checkWalkStride() == 1 && partyDamage_[0].type != None) {
            partyDamage_[0].counter = 0;
            walkCount_ = 0;
        }
        if (damageFlag_ == 1) {
            for (int i = 0; i < count; i++) {
                if (status::g_Party.getPlayerStatus(i)->walkNormal() == 1 && effectFlag_ == 1) {
                    setPartyMemberColor(status::g_Party.getPlayerIndex(i), 1);
                    partyDamage_[i].counter = 0;
                }
            }
        }
    }

    for (int i = 0; i < count; i++) {
        if (memberDamage_ == 1 && partyDamage_[i].type != None) {
            if (partyDamage_[i].counter == 0) {
                if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 1 && damageFlag_ == 1) {
                    if (status::g_Party.getPlayerStatus(i)->walkDamage((StageDamage)partyDamage_[i].type) == 1 && effectFlag_ == 1) {
                        setPartyMemberColor(status::g_Party.getPlayerIndex(i), partyDamage_[i].type);
                    }
                    if (partyDamage_[i].type == 10) {
                        setMemberEffect(i);
                    }
                }
            }
            damage = partyDamage_[i].type;
        }
        if (partyDamage_[i].counter == 4) {
            status::g_Party.setBattleMode();
            setPartyMemberColor(status::g_Party.getPlayerIndex(i), None);
        }
        partyDamage_[i].counter++;
    }

    if (memberDamage_ == 1 && damage == None && walkCount_ > partyStride_ * (count - 1)) {
        memberDamage_ = 0;
        for (int i = 0; i < count; i++) {
            setPartyMemberColor(status::g_Party.getPlayerIndex(i), None);
        }
        for (int i = 0; i < 82; i++) {
            damage_[i] = None;
        }
        walkCount_ = 0;
    }

    if (seCounter_ != -1) {
        seCounter_++;
        if (seCounter_ >= 12) {
            seCounter_ = -1;
            if (nextSe_ == 1) {
                if (nextSeType_ == 0) {
                    SoundManager::playSe(0x13c, 0);
                } else if (nextSeType_ == 1) {
                    SoundManager::playSe(0x13b, 0);
                } else if (nextSeType_ == 2) {
                    SoundManager::playSe(0x13c, 0);
                } else if (nextSeType_ == 10) {
                    SoundManager::playSub(0x72, 0);
                }
                nextSe_ = 0;
                seCounter_ = 0;
            }
        }
    }

    if (effectWait_ != -1) {
        effectWait_++;
        if (effectWait_ >= 12) {
            effectWait_ = -1;
            if (effectOn_ == 1) {
                SoundManager::playSub(0x72, 0);
                effectOn_ = 0;
                effectWait_ = 0;
            }
        }
    }
}

THUMB int cmn::CommonWalkDamage::checkSurface9()
{
    return 0;
}

THUMB bool cmn::CommonWalkDamage::isPlaySe()
{
    if (seCounter_ == -1) {
        seCounter_ = 0;
        return true;
    }
    return false;
}

THUMB void cmn::CommonWalkDamage::setNextSe(int type)
{
    if (type == None) {
        return;
    }
    if (seCounter_ > 0) {
        nextSe_ = 1;
        nextSeType_ = type;
    }
}

THUMB int cmn::CommonWalkDamage::checkSurface15()
{
    return 0;
}

THUMB void cmn::CommonWalkDamage::setMemberEffect(int index)
{
}

THUMB void cmn::CommonWalkDamage::unkfunc_dqv_02015b08()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        setPartyMemberColor(status::g_Party.getPlayerIndex(i), None);
    }
}
