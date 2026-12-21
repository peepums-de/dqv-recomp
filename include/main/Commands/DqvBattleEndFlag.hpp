#pragma once
#include <globaldefs.h>

// DQV: up to two flags a script's battle sets as it ends (data_020d4950;
// src/main/Commands/DqvBattleEndFlag.cpp, main 0x02034F7C-0x02035034): the
// victory's entry (0) is set on a victory and cleared on a defeat, the
// defeat's (1) the other way round. The battle (BattleActorManager2) runs
// execute at its end.
struct DqvBattleEndFlag {
    struct Entry {
        short flag_;                            // 0x00  the flag's number
        signed char type_;                      // 0x02  which flags (cmd_dqv_0202e1e0's)
        signed char result_;                    // 0x03  0 victory, 1 defeat
    };
    int active_;                                // 0x00
    int mask_;                                  // 0x04  bit 0: the victory's entry, bit 1: the defeat's
    Entry entry_[2];                            // 0x08

    DqvBattleEndFlag();
    void set(int type, int flag, int result);
    void execute();
};

extern DqvBattleEndFlag data_020d4950;
