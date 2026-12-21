#pragma once
#include <globaldefs.h>
#include "main/task/ExecTask.hpp"

// DQV only (names ours): a monster that called for help this turn brings a
// friend into a free group (BaseAction's call-friend state). BattleRound runs
// g_DqvCallFriendManager.
namespace btl {
    struct DqvCallFriendTask : ExecTask2 {
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
    };

    struct DqvCallFriendManager : ExecTaskManager2 {
        DqvCallFriendTask task_;                        // 0x4C
        virtual void setupTasks();
        virtual void cleanupTasks();
    };

    extern DqvCallFriendManager g_DqvCallFriendManager;
}
