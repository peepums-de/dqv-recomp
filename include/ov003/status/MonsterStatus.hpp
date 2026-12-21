#pragma once
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/CharacterStatus.hpp"

namespace status{
    // DQV: 0x524 bytes (MonsterParty's constructor)
    struct MonsterStatus : status::CharacterStatus {
        int              ctrlId_;        // 0x508
        int              sortIndex_;     // 0x50C
        dss::Flag        eventFlag_;     // 0x510 (its constructor clears it)
        int              mosyasIndex_;   // 0x514
        int              unk_dqv_518;    // 0x518 DQV: a monster drawn in its place (BattleMonsterMask)
        CharacterStatus* mosyasTarget_;  // 0x51C
        int              unk_dqv_520;    // 0x520 DQV: cleared by the constructor and setup
        MonsterStatus();
        int getSortIndex() { return sortIndex_; }
        ~MonsterStatus();
        void setup(int monsterGroup, int monsterIndex, int sortIndex);
        void cleanup();
        bool isEnable();
        bool isBattleEnable();
        bool isBeingEnable();
        int getDropItem();
        unsigned short getHaveDropItem();
        virtual void print();
        virtual void printAction();
        void naturalRecovery();
        void setStartStatus();
        void execStartOfRound();
        virtual bool isDeathDisable();
        virtual void setMosyasChange(int monsterIndex);
        virtual void unkfunc_dqv_0200bb30(CharacterStatus* target);    // DQV: Mosyas into a party member
        virtual void setMosyasRelease();
        static int unkfunc_dqv_02129b08(int monsterIndex, int kind);   // DQV: by the monster's +0x20, a rate per kind
        void unkfunc_dqv_02129d50(bool flag);   // DQV: bit 0 of unk_dqv_520
        bool unkfunc_dqv_02129d70();
        void unkfunc_dqv_02129d80(int monsterIndex);    // DQV: becomes another monster, keeps HP and MP
    };
}