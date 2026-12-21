#pragma once
#include <globaldefs.h>
#include "main/status/CharacterStatus.hpp"
#include "GameInfo.hpp"

namespace status{
    struct PlayerStatus : CharacterStatus {
        short index_;
        short charaIndex_;
        short walkCount_;
        short walkCountBarrier_;
        short walkCountPoison_;
        short walkCountZombieMail_;
        short walkCountLuckShoes_;
        short walkCountLuckHat_;
        short walkCountGoddessRing_;
        short walkCountLifeRing_;
        PlayerStatus();
        ~PlayerStatus();
        int getCharaIndex() { return haveStatusInfo_.haveStatus_.charaIndex_; }
        bool isAlive() { return !getHaveStatusInfo().isDeath(); }
        void setup(int index);
        void store();                               // DQV: into the profile (HaveStatusInfo::store)
        void levelup(int level);
        void setBestCondition();
        bool walkDamage(StageDamage damage);
        bool walkNormal();
        void unkfunc_dqv_0200b850();                // DQV: the field's damage walk calls it on the leader
        bool setWalkEffectPoison();
        bool setWalkEffectZombiMail();
        void setWalkEffectLuckShoes();
        void setWalkEffectLuckHat();
        bool setWalkEffectGoddessRing();
        bool setWalkEffectLifeRing();
        void clearWalkDamage(int flag);
        void setNearDeath(int damage);
        void execStartOfRound();
        void execOfRound();
        virtual void print();
        virtual void printAction();

    };
}
