#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"

namespace btl {
    // DQV: in the battle overlay (ov000 0x0212EBE0-0x0212FADC, src/ov000/btl/BattleSecondCheck.cpp).
    // DQIV's personalCheck functions are gone: an action's check is a number in
    // ActionData (fool, human, god by the actor's brains), dispatched here. Most
    // per-character checks are "not under status N" (StatusChange numbers).
    struct BattleSecondCheck {
        static int personalCheck(BattleSelectTargetParam* param);      // the action's check on the actor and the sides
        static int targetCheck(int check, status::CharacterStatus* chara, status::CharacterStatus* actor);  // on one target
        static int groupCheck(BattleSelectTargetParam* param, int count, int okCount, int unreflected);   // on a group or all
        static int randomTargetIndex(BattleSelectTargetParam* param, int count, int index);    // a random index (some checks: not index)
        static int unkfunc_dqv_0212efa4(BattleSelectTargetParam* param);      // personalCheck, another entry (BattleSelectTarget)
        static int targetCheckInGroup(BattleSelectTargetParam* param, int group, int index);
        static int unkfunc_dqv_0212efd4(BattleSelectTargetParam* param);      // personalCheck, another entry
        static int getCheckType(BattleSelectTargetParam* param);      // the action's check number
        static int personalCheckFree();
        static int checkNoMahokanta(status::CharacterStatus* chara);      // not under Mahokanta
        static int checkNoSleep(status::CharacterStatus* chara);      // none, or not asleep
        static int checkFubaha(status::CharacterStatus* chara);      // Fubaha flag and not under Fubaha
        static int checkNoManusa(status::CharacterStatus* chara);      // not under Manusa
        static int checkNoMahoton(status::CharacterStatus* chara);      // not under Mahoton
        static int checkNoMahokite(status::CharacterStatus* chara);      // not under Mahokite
        static int checkNoConfusion(status::CharacterStatus* chara);      // not confused
        static int checkNoPoison(status::CharacterStatus* chara);      // not poisoned (0x21, 0x22)
        static int checkNoPoison2(status::CharacterStatus* chara);      // not under 0x22
        static int checkNoSpazz(status::CharacterStatus* chara);      // not paralysed
        static int checkHasMp(status::CharacterStatus* chara);      // has MP
        static int checkHasDefence(status::CharacterStatus* chara);      // has defence
        static int checkDefenceLow(status::CharacterStatus* chara);      // defence below twice the protection
        static int personalCheckDefenceLow(BattleSelectTargetParam* param);      // the same, of the actor
        static int checkNoBaikiruto(status::CharacterStatus* chara);      // not under Baikiruto
        static int checkHpHalf(status::CharacterStatus* chara);      // HP at most half
        static int personalCheckHpBelowHalf(BattleSelectTargetParam* param);      // the actor's HP below half
        static int unkfunc_dqv_0212f268(status::CharacterStatus* chara);      // the same test as checkHpHalf (check 0x1a)
        static int checkRevivable(status::CharacterStatus* chara, int actorType);  // dead, can be revived
        static int checkNotActor(status::CharacterStatus* chara, status::CharacterStatus* actor);  // not the actor
        static int checkNoRest(status::CharacterStatus* chara);      // not resting
        static int checkDispellable(status::CharacterStatus* chara);      // under a status that can be dispelled
        static int checkNoSpazzGrowType(status::CharacterStatus* chara);      // not paralysed, of a growing type
        static int checkNoBukiminaHikari(status::CharacterStatus* chara);      // not under 0x18
        static int checkCanCast(status::CharacterStatus* chara);      // can cast (not Mahoton, MP, not Mahokanta)
        static int unkfunc_dqv_0212f464(status::CharacterStatus* chara);      // ActionDefence lets 0x26 through
        static int unkfunc_dqv_0212f4a0(status::CharacterStatus* chara);      // ActionDefence lets 0x27 through
        static int unkfunc_dqv_0212f4cc(status::CharacterStatus* chara);
        static int personalCheckNoMahokanta(BattleSelectTargetParam* param);      // the actor not under Mahokanta
        static int personalCheckNoTame(BattleSelectTargetParam* param);      // the actor not charged (0x1C)
        static int personalCheckHpQuarter(BattleSelectTargetParam* param);      // the actor's HP at most a quarter
        static int personalCheckHpThird(BattleSelectTargetParam* param);      // the actor's HP at most a third
        static int personalCheckHpHalf(BattleSelectTargetParam* param);      // the actor's HP at most half
        static int personalCheckNoMp(BattleSelectTargetParam* param);      // the actor has no MP
        static int personalCheckFizzleZone(BattleSelectTargetParam* param);      // no Fizzle Zone on the actor
        static int personalCheckLevelAdvantage(BattleSelectTargetParam* param);      // the party is 5+ levels above the encounter's
        static int personalCheckCarriageTwoAble(BattleSelectTargetParam* param);      // a monster, the wagon there, two members able
        static int personalCheckCarriageLeader(BattleSelectTargetParam* param);      // a monster, the wagon there, the leader not under 0x23
        static int personalCheckNakamayobi(BattleSelectTargetParam* param);      // calling a friend is possible
        static int personalCheckGroupEightAble(BattleSelectTargetParam* param);      // the actor's group is 8, all able
        static int personalCheckOtherSideCanCast(BattleSelectTargetParam* param);      // the other side has MP and can cast
        static int targetCheckAt(BattleSelectTargetParam* param, int index);
        static int unkfunc_dqv_0212fa5c(BattleSelectTargetParam* param, int okCount, int unreflected);   // groupCheck over the sources
        static int okCountTwoThirds(int count, int okCount);
        static int okCountHalf(int count, int okCount);
        static int unkfunc_dqv_0212faa8(BattleSelectTargetParam* param);      // personalCheck, another entry
        static int unkfunc_dqv_0212fab0(BattleSelectTargetParam* param, int count, int okCount, int unreflected);   // groupCheck, another entry
        static int reflectedUnderThird(int count, int unreflected);         // fewer than a third reflect
    };
}

namespace btl { struct BattleMonsterDraw2; }
