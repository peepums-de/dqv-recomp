#pragma once
#include <globaldefs.h>
#include "main/dss/DssCore.hpp"
#include "GameInfo.hpp"
#include "ov003/btl/BattleRootTask.hpp"
#include "ov003/btl/BattleRound.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"

namespace btl {
    struct BattleRoot {
        // DQV's tasks (the constructor at 0x0212CCEC)
        EncountTask encountTask_;                   // 0x00
        StatusTask statusTask_;                     // 0x08
        FirstAttackTask firstAttackTask_;           // 0x10
        FirstReorderTask firstReorderTask_;         // 0x18
        CommandTask commandTask_;                   // 0x20
        RoundTask roundTask_;                       // 0x28
        RoundEndTask roundEndTask_;                 // 0x34
        BattleEndTask battleEndTask_;               // 0x3C
        ExitTask exitTask_;                         // 0x44
        ExitWaitTask exitWaitTask_;                 // 0x4C
        PartyReorderTask partyReorderTask_;         // 0x54
        DemolitionTask demolitionTask_;             // 0x5C
        TimeReverseTask timeReverseTask_;           // 0x64
        TimeReverseEndTask timeReverseEndTask_;     // 0x70
        EscapeTask escapeTask_;                     // 0x78
        StadiumEndTask stadiumEndTask_;             // 0x80
        StadiumDrawTask stadiumDrawTask_;           // 0x8C
        StadiumResultTask stadiumResultTask_;       // 0x98
        int eventEncount_;                          // 0xA4
        status::PartyStatus* backupPartyStatus_;    // 0xA8
        // DQV: copies of the flags and the battle record, for a battle fought again (restore)
        status::GameFlag backupFlag432c_;           // 0xAC  data_020d432c
        status::GameFlag backupFlag42ac_;           // 0x12C data_020d42ac
        status::GameFlag backupFlag43ac_;           // 0x1AC data_020d43ac
        status::BattleResult backupBattleResult_;   // 0x22C
        int monsterIndex_[4];                       // 0x728 Encount's
        int monsterCount_[4];                       // 0x738
        int enable_;                                // 0x748 execute runs the tasks once set

        BattleRoot();
        ~BattleRoot();
        static BattleRoot* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void setupBattle();
        void cleanupBattle();
        void setupMonster();
        void cleanupMonster();
        void store();
        void restore();
        // DQV (names ours): asked by main's script commands
        int isRoundEndTask();                 // the round's end task runs (not after a wipeout)
        int isRoundAfterCommand();                 // the round runs, after the commands
        int isPrevFirstAttack();                 // the last task was the first attack
        int isPrevEncount();                 // the last task was the encounter
        void setExitTask();                // to the exit task
        int findItemUser(int item);         // a member uses this item (data_020ef2f0.unk_40.unk_10: who)
    };
}

extern btl::BattleRound battleRound_;              // data_ov000_021478bc
extern DqvTaskSwitcher g_BattleTaskSwitcher;       // DQV: the battle's tasks (DQIV: g_PartTaskManager; name ours)
