#pragma once 
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/UseActionMessage.hpp"


// DQV: UseActionParam's member at 0x428 (not named yet): its constructor and
// destructor are empty functions of their own (main 0x0203CEC0, 0x0203CEC4)
struct DqvUnk0203cec0 {
    DqvUnk0203cec0();
    ~DqvUnk0203cec0();
};

namespace status{
    // DQV's layout (its clear() is 0x02022860): two target arrays, not four
    // (DQIV's bakTargetCharacterStatus_ and originalTargetCharacterStatus_ are gone)
    struct UseActionParam {
        CharacterStatus* actorCharacterStatus_;         // 0x000
        CharacterStatus* targetCharacterStatus_[18];    // 0x004
        int targetResult_[18];                          // 0x04C
        HaveItemSack* actorHaveItemSack_;               // 0x094
        int actionIndex_;                               // 0x098
        int unk_dqv_9c;                                 // 0x09C
        int unk_dqv_a0;                                 // 0x0A0
        int itemIndex_;                                 // 0x0A4
        int itemSortIndex_;                             // 0x0A8
        int targetCount_;                               // 0x0AC
        int damage_;                                    // 0x0B0
        int currentTargetIndex_;                        // 0x0B4
        int unk_dqv_b8;                                 // 0x0B8
        int unk_dqv_bc;                                 // 0x0BC
        int unk_dqv_c0;                                 // 0x0C0 (0x020228ec sets it, at least 0)
        int unk_dqv_c4;                                 // 0x0C4
        UseActionMessage message_[18];                  // 0x0C8
        DqvUnk0203cec0 unk_dqv_428;                     // 0x428 (not cleared)
        int result_;                                    // 0x42C
        int exec_;                                      // 0x430
        UseActionParam() { clear(); };
        void clear();
        void clearMessage();
        void unkfunc_dqv_020228ec(int v);       // unk_dqv_c0 (at least 0)
        void unkfunc_dqv_02022904(int v);       // unk_dqv_c4 (at least 0)
        void setActionIndex(int index);         // DQV
        CharacterStatus* getCurrentTarget() { return targetCharacterStatus_[currentTargetIndex_]; }
        // DQV: DQIV's BaseActionStatus::setEffectValue on the param (unk_dqv_bc the effect,
        // unk_dqv_c0/c4 a player's and a monster's)
        void setEffectValue(int effect, int player, int monster) {
            unk_dqv_bc = effect;
            unkfunc_dqv_020228ec(player);
            unkfunc_dqv_02022904(monster);
        }
    };
} 
