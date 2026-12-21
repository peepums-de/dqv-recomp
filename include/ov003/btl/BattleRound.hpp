#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov003/btl/BattleTurn.hpp"
#include "ov003/btl/BattleActor2.hpp"
#include "ov003/btl/BattleRoundEnd.hpp"

namespace btl {
    // DQV: 0x590 bytes; the constructor and destructor are the compiler's
    // (in BattleRoot.cpp, which defines battleRound_)
    struct BattleRound {
        BattleTurn battleTurn_[32];             // 0x000
        int currentBattleTurn_;                 // 0x200
        int currentBattleTurnID_;               // 0x204
        int countBattleTurn_;                   // 0x208
        int turnEndFlag_;                       // 0x20C
        int secondPass_;                        // 0x210  DQV: the actors were picked again once this round
        int state_;                             // 0x214  DQV: 0 a called friend, 1 the turns, 2 the round's end, 3 done
        DqvRoundEndManager roundEnd_;           // 0x218  DQV

        BattleRound();
        void initialize();
        void terminate();
        int isEnd();
        int isTurnEnd();                        // DQV: DQIV's isEnd, for one turn
        int getTurnEndFlag();             // DQV: turnEndFlag_ (the turn's action is over)
        int selectAgain();                      // DQV: 0x0212DD00
        BattleActor2* add(status::CharacterStatus* chara);
        int execMeganteRing();
        int execMegazaruRing();
        BattleTurn* getCurrentTurn() { return &battleTurn_[currentBattleTurn_]; }
    };
}
