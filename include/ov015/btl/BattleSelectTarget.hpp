#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"

// DQV: in the battle overlay (ov000 0x0212FADC-0x0213173C, src/ov000/btl/BattleSelectTarget.cpp).
// The per-brain checks are BattleSecondCheck's dispatch (by ActionData's fool, human, god).
namespace btl {
    struct BattleSelectTarget
    {
        static status::CharacterStatus * specialTarget_[8];     // data_ov000_021485ac
        static void setTarget(status::UseActionParam* param, BattleSelectTargetParam::CallTargetSelect select);
        static int setTargetSet(status::UseActionParam* actionParam,btl::BattleSelectTargetParam::CallTargetSelect callTarget);
        static void setTargetPlayer(btl::BattleSelectTargetParam* param);
        static void setTargetPlayerWithDeath(btl::BattleSelectTargetParam* param);
        static void setTargetPlayerAll(btl::BattleSelectTargetParam* param);
        static void setTargetPlayerAllWithDeath(btl::BattleSelectTargetParam* param);
        static void setTargetMonster(btl::BattleSelectTargetParam* param);
        static void setTargetMonsterWithDeath(btl::BattleSelectTargetParam* param);
        static void setTargetStadiumEnemy(BattleSelectTargetParam* param);
        static void unkfunc_dqv_0212fff8(BattleSelectTargetParam* param, int playerCount, int monsterCount);  // both sides
        static int setTargetBoth(int actionIndex, btl::BattleSelectTargetParam* param);
        static int setTargetNone(status::CharacterStatus* chara, BattleSelectTargetParam* param);
        static int setTargetMyself(status::CharacterStatus* chara, BattleSelectTargetParam* param);
        static int setTargetFriend(status::CharacterStatus* chara, int action, BattleSelectTargetParam* param);
        static int unkfunc_dqv_0213042c(BattleSelectTargetParam* param);       // the chosen member again
        static int unkfunc_dqv_021304e8(status::CharacterStatus* chara, int action);   // the area, by the weapon for 0x47
        static int unkfunc_dqv_02130544(status::CharacterStatus* chara, int action);   // the group chosen last
        static int setTargetEnemy(status::CharacterStatus* chara, int action, BattleSelectTargetParam* param);
        static int setTargetOne(btl::BattleSelectTargetParam* param);
        static int unkfunc_dqv_02130604(BattleSelectTargetParam* param);       // the turn's target again
        static int unkfunc_dqv_021306bc(BattleSelectTargetParam* param);       // the turn's group again
        static int unkfunc_dqv_02130790(BattleSelectTargetParam* param);       // all again
        static int unkfunc_dqv_02130868(int action);                            // ActionData +0x3B bit 3: allowed in the arena
        static int unkfunc_dqv_021308a8(BattleSelectTargetParam* param);       // one target by the checks
        static int setTargetGroup(btl::BattleSelectTargetParam* param);
        static int setTargetAllWithCarriage(btl::BattleSelectTargetParam* param);
        static int setTargetAll(btl::BattleSelectTargetParam* param);
        static void unkfunc_dqv_02130e24(BattleSelectTargetParam* param);      // no target: the actor chooses again
        static void setTargetSpecial(status::UseActionParam* param);
        static void setTargetSpecialToPlayer(status::UseActionParam* param);
        static void setTargetSpecialToMonster(status::UseActionParam* param);
        static int unkfunc_dqv_0213118c(int targetCount);                       // not under status 0x12 (Astoron)
        static int unkfunc_dqv_0213120c(int targetCount);                       // not asleep (0x14)
        static int setTargetSpecialToMonsterNoSpazz2(int targetCount);
        static int setTargetSpecialToMonsterNoConfusion2(int targetCount);
        static int setTargetSpecialToMonsterNearDeath2(int targetCount);
        static int setTargetSpecialToMonsterHpMin2(int targetCount);
        static void setTargetSpecialToParam2(status::UseActionParam* param);
        static int setTargetCrossFire(status::UseActionParam* param);
        static void setActorAction(status::UseActionParam* param,BattleSelectTargetParam::CallTargetSelect select);
    };

}
