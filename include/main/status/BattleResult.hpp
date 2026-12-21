#pragma once
#include "main/dss/DssUtils.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/status/BaseStatus.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"


namespace status{
    struct BattleResult {
        struct Result {
            unsigned short monsterCount_;
            unsigned short itemCount_;
            unsigned char level_;
        };
        Result result_[202];                    // 0x000 (DQV: 202; DQIV: 210)
        dss::FlagArray<202> encountFlag_;       // 0x4bc
        int playerVictory_;                     // 0x4d8
        int playerDemolition_;                  // 0x4dc
        int playerDemolitionMessage_;           // 0x4e0
        int disablePlayerDemolition_;           // 0x4e4
        int battleTurnCount_;                   // 0x4e8
        int battleExecute_;                     // 0x4ec
        int playerFirstAttack_;                 // 0x4f0
        int monsterFirstAttack_;                // 0x4f4
        int unk_4f8;                            // 0x4f8 DQV
        BattleResult();
        ~BattleResult();
        void initialize();
        void setMonsterCount(unsigned int monsterIndex, unsigned short count);
        void addMonsterCount(unsigned int monsterIndex);
        unsigned short getMonsterCount(unsigned int monsterIndex);
        unsigned int getMaxExp(unsigned int monsterIndex);
        unsigned int getMaxGold(unsigned int monsterIndex);
        void setItemCount(unsigned int monsterIndex, unsigned short count);
        void addItemCount(unsigned int  monsterIndex);
        unsigned short getItemCount(unsigned int monsterIndex);
        int getItemIndex(unsigned int monsterIndex);    // DQV: one argument
        void setLevel(unsigned int monsterIndex, unsigned short level);
        void regenesisLevel(unsigned int monsterIndex, unsigned char level);
        unsigned char getLevel(unsigned int monsterIndex);
        unsigned int getExpTotal(unsigned int monsterIndex);
        unsigned int getGoldTotal(unsigned int monsterIndex);
        void setEncount(unsigned int monsterIndex, int flag);
        bool isEncount(unsigned int monsterIndex);
        int getEncountCount();
        unsigned int getAllMonsterTotalExp();
        int getMonsterNo(unsigned int monsterIndex);    // DQV: the book entry's monster
        int getBookUnk02(unsigned int monsterIndex);    // DQV
        int findMonster(int monsterNo);                 // DQV: the book entry of a monster (-1: none)
        void setDisablePlayerDemolition(int flag);
        int isDisablePlayerDemolition();
    };

    extern BattleResult g_BattleResult;            //data_020ec664
}

