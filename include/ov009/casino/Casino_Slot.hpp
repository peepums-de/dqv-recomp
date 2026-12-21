#pragma once
#include <globaldefs.h>
#include "ov009/casino/Casino_SlotMachine.hpp"

// DQV: up to 9 bets of m_coin_unit coins (one a line); no lot drawn, so no
// luck retries or odds tables
struct Casino_Slot {
    int m_slot_tbl_type;                        // 0x00
    int unk_04;                                 // 0x04
    int m_coin_unit;                            // 0x08  DQV: a bet coin's worth
    int m_bet_coin;                             // 0x0C
    int m_result_coin;                          // 0x10
    short m_effect_counter;                     // 0x14
    int m_effect_flag;                          // 0x18
    int unk_1c;                                 // 0x1C
    int m_roll_se_player;                       // 0x20
    Casino_SlotMachine m_slot_machine;          // 0x24

    Casino_Slot();
    ~Casino_Slot();
    static Casino_Slot* getSingleton();
    void setSlotType(int type);
    void resetSlot();
    void addCoin(int& coin);
    void addBets(int& coin, int count);   // DQV: adds count bets (one sound)
    void subCoin(int& coin);
    int getResultAllCoin();
    bool runningSlot();
    void cashCoin(int& coin);
    void cashAllCoin(int& coin);
    int startSlot();
    bool showEffect();
};
