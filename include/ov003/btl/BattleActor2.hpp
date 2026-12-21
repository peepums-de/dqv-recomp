#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/DqvTask.hpp"
#include "ov003/btl/BeforeMessageTask.hpp"
#include "ov003/btl/ExecActionTask.hpp"
#include "ov003/btl/ExecMessageTask.hpp"
#include "ov003/btl/SpecialMessageTask.hpp"
#include "ov003/btl/ResultMessageTask.hpp"
#include "ov003/btl/AfterMessageTask.hpp"
#include "ov003/btl/AfterActionTask.hpp"

namespace btl {
    struct BattleSelectTargetParam;

    // DQV: the last task of an action at a target (0x0213c7c0, not decompiled yet)
    struct DqvActionTask0213c7c0 : DqvTask {
        static status::UseActionParam* s_useActionParam;    // data_ov000_0216ebe0
        static void setup(status::UseActionParam* useActionParam) { s_useActionParam = useActionParam; }
        virtual void start();
        virtual void end();
        virtual void update();
    };

    // DQV: the task after the targets
    struct DqvActionEndList : DqvTaskList {
        AfterActionTask task_;                    // 0x8C
        virtual void initialize();
        virtual void terminate();
    };

    // DQV: an action's tasks at one target, in order (src/ov000/btl/DqvActionRunner.cpp)
    struct DqvActionTaskList : DqvTaskList {
        BeforeMessageTask before_;                      // 0x8C
        DqvActionTask02128b7c execAction_;              // 0x98
        ExecMessageTask execMessage_;                   // 0xA4
        SpecialMessageTask special_;                    // 0xB8
        ResultMessageTask result_;                      // 0xC8
        AfterMessageTask after_;                        // 0xDC
        DqvActionTask0213c7c0 last_;                    // 0xE8
        virtual void initialize();
        virtual void terminate();
    };

    // DQV: runs one target's tasks (0xFC bytes)
    struct DqvActionRunner : DqvTask {
        DqvActionTaskList list_;                        // 0x08
        int end_;                                       // 0xF8
        DqvActionRunner();
        ~DqvActionRunner();
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };

    // DQV: one runner per target; a follow-up action (UseActionParam 0x9C) starts again
    struct DqvActionRunnerList : DqvTaskList {
        status::UseActionParam* useActionParam_;        // 0x8C
        DqvActionRunner runners_[16];                   // 0x90
        void setup(status::UseActionParam* useActionParam);
        void finishAction();                    // the action's end: an item used up is lost
        virtual void initialize();
        virtual void terminate();
        virtual void onLastTask(int index);
    };

    // DQV: 0x1530 bytes (the constructor at 0x021319D8, BattleActorManager2's 20)
    struct BattleActor2 {
        status::CharacterStatus *characterStatus_;      // 0x000
        status::HaveBattleStatus *haveBattleStatus_;    // 0x004
        status::UseActionParam useActionParam_;         // 0x008
        DqvActionRunnerList actionList_;                // 0x43C
        DqvActionEndList endList_;                      // 0x148C
        int agility_;                                   // 0x1524
        int listIndex_;                                 // 0x1528 which list runs (2: both done)
        int end_;                                       // 0x152C 1: the action has ended (isEnd)
        BattleActor2();
        ~BattleActor2();
        void setup(status::CharacterStatus* chara);
        void setup();
        void execute();
        int isEnd();
        void reattack();
        void meganteRing();                             // DQV: action 0x1EC
        void megazaruRing();                            // DQV: action 0x1EB
        void setAction();                               // DQV: also DQIV's setTarget
        int isActionEnable();

        // DQV: target choices of an action (static; DqvActionRunnerList calls them too)
        static void setupStartTurnAction(status::UseActionParam* useActionParam, int first);   // Dragoram, confusion
        static void setupAutoAction(status::UseActionParam* useActionParam, int flag);    // a party member's tactics
        static void setupMosyasAutoAction(status::UseActionParam* useActionParam);              // a Mosyas copy of a party member
        static void setupMosyasTargets(status::UseActionParam* useActionParam);              // the targets of a monster drawn as a party member
        static void setTargetSelf(BattleSelectTargetParam* param);
        static void setTargetMonsterSide(int actionIndex, BattleSelectTargetParam* param);
        static void setTargetPartySide(int actionIndex, BattleSelectTargetParam* param);
        static void setTargetEveryone(BattleSelectTargetParam* param);
        static void setTargetRandomMonster(BattleSelectTargetParam* param);
        static void setTargetRandomPlayer(BattleSelectTargetParam* param);
        static void setTargetMonsterGroup(BattleSelectTargetParam* param);
        static void setTargetPlayers(BattleSelectTargetParam* param);
        static void setTargetMonsters(BattleSelectTargetParam* param);
        static void setTargetPlayers2(BattleSelectTargetParam* param);
    };
}
