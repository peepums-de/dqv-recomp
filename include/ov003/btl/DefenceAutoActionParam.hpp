#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov003/btl/AutoActionParam.hpp"

namespace btl { 
    // DQV: its virtuals at 0x0213c474- (vtable 0x0213d718), constructor in AutoAction.cpp
    struct DefenceAutoActionParam : btl::AutoActionParam
    {
        DefenceAutoActionParam();
        ~DefenceAutoActionParam();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcCorrectEffectVelue();
        void unkfunc_dqv_0213c5f4();
        void unkfunc_dqv_0213c690();
        void calcCorrectEffectVelueMahokanta();
    };
    
}
