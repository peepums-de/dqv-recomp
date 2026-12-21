#pragma once
#include "main/btl/BattleAutoFeed.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/DqvTask.hpp"
#include "ov003/btl/SpecialMessageTask.hpp"

namespace btl {
    struct AfterMessageTask : DqvTask
    {
        int message_;                               // 0x08
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam);
        void cleanup();
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };
}
