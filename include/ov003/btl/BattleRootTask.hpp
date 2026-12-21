#pragma once
#include "main/menu/MenuAPI.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/task/DqvTask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/task/ExecTask.hpp"

// DQV: the battle's tasks are DqvTasks (DQIV: task::PartTask), switched by
// BattleRoot's DqvTaskSwitcher (g_BattleTaskSwitcher). Their ids:
//   0 Encount, 1 Status, 2 FirstAttack, 3 Command, 4 Round, 5 RoundEnd,
//   6 BattleEnd, 7 Exit, 8 ExitWait, 9 Demolition, 0xD TimeReverse,
//   0xE TimeReverseEnd, 0xF Escape, 0x11 PartyReorder, 0x13 StadiumEnd,
//   0x14 StadiumDraw, 0x15 StadiumResult
// DQIV's crusing and event tasks are gone.
namespace btl {
    struct EncountTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct StatusTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct FirstReorderTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct BattleEndTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct StadiumEndTask : DqvTask {
        int messageCount_;                          // 0x08
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct StadiumDrawTask : DqvTask {
        int messageCount_;                          // 0x08
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct ExitTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct StadiumResultTask : DqvTask {
        int messageCount_;                          // 0x08
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct CommandTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct EscapeTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct TimeReverseEndTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct TimeReverseTask : DqvTask {
        int counter_;                               // 0x08
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct DemolitionTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct ExitWaitTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct PartyReorderTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct FirstAttackTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct RoundTask : DqvTask {
        int waitFlag_;                              // 0x08
        virtual void start();
        virtual void end();
        virtual void update();
    };

    struct RoundEndTask : DqvTask {
        virtual void start();
        virtual void end();
        virtual void update();
    };

}
