#pragma once
#include <globaldefs.h>
#include "main/task/ExecTask.hpp"

// DQV only (names ours): what happens at the end of a round, run by
// BattleRound's task set: poison damage, the healing of three equipped items
// and the end of Astron. Each set of steps is an ExecTaskManager2 run by an
// ExecTask2 that waits for it.
namespace btl {
    // (declared in this order: it gives DQV's order of their vtables)
    struct DqvHealTaskRandom : ExecTask2 {              // item 0xE2 heals 10 to 15 HP
        int index_;
        virtual void setup();
        virtual void cleanup();
    };

    struct DqvPoisonPlayerTask : ExecTask2 {            // a party member takes poison damage
        int index_;                                     // 0x0C  the member
        virtual void setup();
        virtual void cleanup() {}
    };

    struct DqvHealTask30 : ExecTask2 {                  // item 0x6E heals 30 HP
        int index_;
        virtual void setup();
        virtual void cleanup();
    };

    struct DqvPoisonMonsterTask : ExecTask2 {           // a monster takes poison damage
        int index_;                                     // 0x0C  the monster
        virtual void setup();
        virtual void cleanup() {}
    };

    struct DqvPoisonManager : ExecTaskManager2 {
        DqvPoisonPlayerTask playerTasks_[4];            // 0x4C
        DqvPoisonMonsterTask monsterTasks_[12];         // 0x8C
        virtual void setupTasks();
        virtual void cleanupTasks() {}
    };

    struct DqvHealManager30 : ExecTaskManager2 {
        DqvHealTask30 tasks_[4];
        virtual void setupTasks();
        virtual void cleanupTasks();
    };

    struct DqvHealManagerRandom : ExecTaskManager2 {
        DqvHealTaskRandom tasks_[4];
        virtual void setupTasks();
        virtual void cleanupTasks();
    };

    struct DqvHealTask10 : ExecTask2 {                  // item 0xA0 heals 10 HP
        int index_;                                     // 0x0C  the member
        virtual void setup();
        virtual void cleanup();
    };

    struct DqvPoisonRunner : ExecTask2 {
        DqvPoisonManager manager_;                      // 0x0C
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        int isEnable();
    };

    struct DqvHealManager10 : ExecTaskManager2 {
        DqvHealTask10 tasks_[4];                        // 0x4C
        virtual void setupTasks();
        virtual void cleanupTasks();
    };

    struct DqvHealRunner10 : ExecTask2 {
        DqvHealManager10 manager_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        int isEnable();
    };

    struct DqvHealRunner30 : ExecTask2 {
        DqvHealManager30 manager_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        int isEnable();
    };

    struct DqvHealRunnerRandom : ExecTask2 {
        DqvHealManagerRandom manager_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        int isEnable();
    };

    struct DqvAstronEndTask : ExecTask2 {               // monsters whose Astron ends
        virtual void setup();
        virtual void cleanup();
        int isEnable();
    };

    struct DqvRoundEndManager : ExecTaskManager2 {
        DqvPoisonRunner poison_;                        // 0x04C
        DqvHealRunner10 heal10_;                        // 0x1A4
        DqvHealRunner30 heal30_;                        // 0x23C
        DqvHealRunnerRandom healRandom_;                // 0x2D4
        DqvAstronEndTask astronEnd_;                    // 0x36C
        virtual void setupTasks();
        virtual void cleanupTasks();
    };
}
