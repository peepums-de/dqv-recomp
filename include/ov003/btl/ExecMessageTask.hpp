#pragma once
#include "main/btl/BattleAutoFeed.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/DqvTask.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "ov003/btl/BattleActorEffect.hpp"

namespace btl{
    // DQV: also has DQIV's ExecActionTask::checkCommonExec and its sound effects
    struct ExecMessageTask : DqvTask {
        int message_;                               // 0x08
        int run_;                                   // 0x0C  0: not the first target, nothing shown
        int wait_;                                  // 0x10  1: waits for a monster's animation
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam) { s_useActionParam = useActionParam; }
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
        bool checkCommonExec(status::UseActionParam* param);
    };

    // DQV: an action's sound effects, from its ActionData record
    void playActionSe(status::UseActionParam* param);                       // the action's (ExecMessageTask)
    void playTargetSe(status::UseActionParam* param, int currentTarget);    // a target's (the result animation)
    void playCriticalSe(status::UseActionParam* param);                       // a critical hit's (SpecialMessageTask)
}
