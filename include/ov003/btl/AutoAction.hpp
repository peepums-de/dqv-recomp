#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/PlayerStatus.hpp"
#include "ov003/btl/DefenceAutoActionParam.hpp"
#include "ov003/btl/RecoveryAutoActionParam.hpp"
#include "ov003/btl/AttackAutoActionParam.hpp"
#include "ov003/btl/AssistAutoActionParam.hpp"
#include "ov003/btl/AutoActionParam.hpp"
namespace btl {
    // DQV: a party member's (or a monster's) tactics; 0xB63C bytes, one at
    // data_ov000_021485d8 (src/ov000/btl/AutoAction.cpp)
    struct AutoAction
    {
        status::CharacterStatus *player_;           // 0x0000
        int attackCount_;                           // 0x0004
        int recoveryCount_;                         // 0x0008
        int defenceCount_;                          // 0x000C
        int assistCount_;                           // 0x0010
        int attackMaxIndex_;                        // 0x0014
        int recoveryMaxIndex_;                      // 0x0018
        int defenceMaxIndex_;                       // 0x001C
        int assistMaxIndex_;                        // 0x0020
        AttackAutoActionParam attackActionParam_[32];       // 0x0024
        RecoveryAutoActionParam recoveryActionParam_[32];   // 0x2DA4
        DefenceAutoActionParam defenceActionParam_[32];     // 0x5B24
        AssistAutoActionParam assistActionParam_[32];       // 0x88A4
        int monsterLevel_;                          // 0xB624
        int playerLevel_;                           // 0xB628
        int turn_;                                  // 0xB62C DQV: the battle turn setup is given
        int commandCount_;                          // 0xB630 DQV: the turns under tactics 6
        int selectAction_;                          // 0xB634 DQV: the action set (0: none yet)
        int selectGroup_;                           // 0xB638
        AutoAction();
        ~AutoAction();
        void clear();
        void setup(status::CharacterStatus* player, int turn, int flag);    // DQV: flag 0 marks the action used at its group
        void selectAction();
        void selectMaxAction();
        void setMosyasAction();                     // DQV: a Mosyas copy picks any action
        void setLevelDifference();
        void setSelectAction();
        void add(int actionIndex, int itemIndex);
        int validAction(int actionIndex);
        void setSelectAttackAction(int force);
        void setSelectRecoveryAction();
        void setSelectAssistAction();               // DQV
        void setAssistAction();                     // DQV
        void setSelectDefenceAction();
        void setDefendAction();                     // DQV: defends when HP is low
        void setDefenceAction();
        void setRecoveryAction();
        void setRebirthAction();
        void setAntiSpazzAction();
        void setCurePoisonAction();                // DQV: action 0x40 (RecoveryAutoActionParam::countPoison)
        void setCurePoison2Action();                // DQV: action 0x40 (countPoison2)
        void setAction(int actionIndex, int itemIndex, int groupIndex, int targetIndex);
        void setCommandAction();                    // DQV: tactics 6, by HaveStatusInfo 0x428
        void setCommandDefence();
        void setCommandConfusion();
        void setCommandAttack(int rate);
        void setCommandAction42();
    };
    
}
