#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov003/btl/AutoActionParam.hpp"
#include "main/status/UseAction.hpp"

namespace btl { 
    // DQV: its virtuals at 0x0213b62c- (vtable 0x0213d6b8), constructor in AutoAction.cpp
    struct AttackAutoActionParam : btl::AutoActionParam
    {
        AttackAutoActionParam();
        ~AttackAutoActionParam();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcCorrectEffectVelue();
        virtual void calcCorrectEffectVelueException();
        virtual void calcTargetCount();
        void calcCorrectEffectVelueMahokanta();
        void calcCorrectEffectVelueMahosute();
        // DQV: AutoAction::setup sets them by the tactics: the attack's and the other actions' rates (%)
        static int s_actionRate_;                   // 100
        static int s_attackRate_;                   // 120
        static int s_rateEnable_;
    };
}
