#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov003/btl/AutoActionParam.hpp"

namespace btl {
    // DQV: its virtuals at 0x0213bb64- (vtable 0x0213d6d8), constructor in AutoAction.cpp
    struct RecoveryAutoActionParam : btl::AutoActionParam
    {
        RecoveryAutoActionParam();
        ~RecoveryAutoActionParam();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcCorrectEffectVelue();
        virtual void calcCorrectEffectVelueException();
        virtual void calcTargetCount();
        int isMemberHpDown(int percent);
        int isMemberDeath();
        int getMemberSpazz();
        int countPoison();             // DQV: AutoAction picks action 0x40 then
        int countPoison2();             // DQV: the same
    };
     
}
