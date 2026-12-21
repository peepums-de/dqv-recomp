#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/GameFlag.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"

namespace btl {
    // DQV: 0x16C bytes (AutoAction's arrays); a party member's tactics rate an action
    // at each target, group and in all (src/ov000/btl/AutoActionParam.cpp)
    struct AutoActionParam {
        // vtable                                   // 0x00
        status::CharacterStatus *player_;           // 0x04
        int actionIndex_;                           // 0x08
        int itemIndex_;                             // 0x0C
        int effectValue_;                           // 0x10
        short targetEffectValue_[12];               // 0x14
        int targetCount_;                           // 0x2C
        short targetActionDefence_[12];             // 0x30
        int lastEffectValue_[12];                   // 0x48
        int targetGroupEffectValue_[5];             // 0x78 [4]: all groups
        int targetGroupCount_[5];                   // 0x8C the targets with a value
        int maxGroup_;                              // 0xA0
        int maxIndex_;                              // 0xA4
        short targetHpRate_[12];                    // 0xA8 DQV: the share of a target's HP the action takes, % (AttackAutoActionParam)
        btl::BattleSelectTargetParam battleSelectTargetParam_;    // 0xC0
        // DQV: the actions already used at each group this turn (BattleActorManager2 clears them)
        static status::GameFlag usedActionFlag_[5];
        static int s_turn_;                         // DQV: the turn AutoAction::setup is given
        static int s_unk_dqv_e430_;                 // DQV: 1: Encount 0x7A is 0 (AutoAction::setup)

        AutoActionParam();
        ~AutoActionParam();
        void setup(int actionIndex, int itemIndex, status::CharacterStatus* player);
        void clear();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        void calcActionDefence();
        void calcTargetEffectValue();
        virtual void calcCorrectEffectVelue();
        virtual void calcCorrectEffectVelueException();
        void calcGroupValue();
        void calcAllValue();
        virtual void calcTargetCount();             // DQV: virtual
        void calcSelectGroup();
        void calcSelectIndex();
        int getMaxGroupValue();                     // DQV: -1: none
        // DQV: no value at a target (or at all of them) by its state; the derived classes' exceptions
        void unkfunc_dqv_02135fe0(int actionIndex, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_02136024(int actionIndex, btl::BattleSelectTargetParam* param, btl::BattleSelectTargetParam* check);
        void unkfunc_dqv_02136088(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_021360ec(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_02136150(int actionIndex, btl::BattleSelectTargetParam* check, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_021361b4(int actionIndex, btl::BattleSelectTargetParam* param);     // by MP
        int hasMahotonAction(int index, btl::BattleSelectTargetParam* param);   // a Mahoton action among the target's
        int unkfunc_dqv_02136258(int index, btl::BattleSelectTargetParam* param);   // UseAction::func_02021ea0
        int unkfunc_dqv_02136290(int index, btl::BattleSelectTargetParam* param);   // UseAction::func_02021fe0
        int unkfunc_dqv_021362cc(int index, btl::BattleSelectTargetParam* param);   // actions 0x13-0x16
        int unkfunc_dqv_02136314(int index, btl::BattleSelectTargetParam* param);   // actions 0x26-0x28
        void calcGroupUsedActionFlag(int actionIndex, btl::BattleSelectTargetParam* param);     // usedActionFlag_ by group
        void calcGroupUsedActionFlagOne(int group, int actionIndex, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_021363f8(int actionIndex, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_02136438(int group, int actionIndex, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_0213646c(int actionIndex, status::StatusChange::Status status, btl::BattleSelectTargetParam* param);
        void unkfunc_dqv_021364ac(int actionIndex, status::StatusChange::Status status, int action0, int action1, int action2, btl::BattleSelectTargetParam* param);
    };

}
