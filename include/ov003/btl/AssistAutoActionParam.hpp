#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov003/btl/AutoActionParam.hpp"

namespace btl {
    // DQV: the assist actions' own class (DQIV used AutoActionParam): its virtuals at
    // 0x0213c168- (vtable 0x0213d6f8), constructor in AutoAction.cpp
    struct AssistAutoActionParam : btl::AutoActionParam
    {
        AssistAutoActionParam();
        ~AssistAutoActionParam();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcCorrectEffectVelue();
        void unkfunc_dqv_0213c274();
        void unkfunc_dqv_0213c2e8();
        void unkfunc_dqv_0213c344(btl::BattleSelectTargetParam* players, btl::BattleSelectTargetParam* monsters);  // action 0x2E: by the party member
        void calcCorrectEffectVelueMahokanta();
    };
}
