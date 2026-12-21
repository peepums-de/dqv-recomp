#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/DqvTask.hpp"

namespace btl {
    // DQV: a DqvTask (DQIV: a PartTask); BattleActor2's DqvActionEndList runs it after the
    // action's targets: the actor's statuses count down and one wearing off is told
    struct AfterActionTask : DqvTask
    {
        int message_;                               // 0x08
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam) { s_useActionParam = useActionParam; }
        bool isStatusChangeEnable();                // DQV: always (the actions are tested in start)
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
        int isMessageStatusChangeRelease();
    };
}
