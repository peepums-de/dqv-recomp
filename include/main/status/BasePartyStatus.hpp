#pragma once
#include <globaldefs.h>
#include "main/status/HaveItemSack.hpp"
#include "main/profile/Profile.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/StoryStatus.hpp"

namespace status{
    struct BasePartyStatus {
        // DQV's order (g_Party's offsets). DQV's has no vtable: neither its
        // constructor (0x02032FEC) nor PartyStatus's stores one.
        int unk_00;                         // 0x00
        int unk_04;                         // 0x04  1 from the constructor
        int unk_08;                         // 0x08
        int battleMonsterCount_;            // 0x0C
        int battleExp_;                     // 0x10
        int battleGold_;                    // 0x14
        int basha_;                         // 0x18
        unsigned int gold_;                 // 0x1C
        unsigned int unk_20;                // 0x20
        unsigned int unk_24;                // 0x24
        unsigned int unk_28;                // 0x28
        HaveItemSack haveItemSack_;         // 0x2C (dsd: data_0209d80c), 0x44C bytes
        BasePartyStatus();                      // DQV 0x02032FEC
        int isBasha() { return basha_; }
        ~BasePartyStatus() {}
        bool isCarriageEnter();
        void setGold(int gold);                 // DQV 0x0203305C
        static unsigned int getClampValue(unsigned int value, unsigned int min, unsigned int max);
        static unsigned int getMin(unsigned int a, unsigned int b);
        static unsigned int getMax(unsigned int a, unsigned int b);
        void addGold(int gold);
        void setBankMoney(unsigned int money);
        void addBankMoney(unsigned int money);
        void setCasinoCoin(unsigned int coins); // DQV 0x020330C8: unk_24 (the slot machines)
        void addCasinoCoin(int coin);
        void setMedalCoin(unsigned int coin);
        void addMedalCoin(unsigned int coin);
        void setPlayerMedalCoin(unsigned int coin);
        void addPlayerMedalCoin(unsigned int coin);
        int isFirstMedalCoin();
        void unkfunc_dqv_020330b0(unsigned int v);   // DQV: sets unk_20
        void unkfunc_dqv_020330e0(unsigned int v);   // DQV: sets unk_28
        HaveItemSack* getHaveItemSack() { return &haveItemSack_; }
        void setSaveData(profile::PROFILE_PARTY* data);
        void setLoadData(profile::PROFILE_PARTY *data);
        int getBattleExp();
        int getBattleGold();
    };
}