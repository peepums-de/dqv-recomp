#pragma once
#include "main/btl/BattleAutoFeed.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/PartTaskManager.hpp"
#include "main/task/DqvTask.hpp"
#include "main/status/UseActionMacro.hpp"

// DQV: an action's tasks are DqvTasks (src/ov000/btl/*Task.cpp);
// each keeps the action in a static its setup sets (DQIV: a member)
namespace btl {
    struct BeforeMessageTask : DqvTask {
        int message_;                               // 0x08
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam);
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };
}
