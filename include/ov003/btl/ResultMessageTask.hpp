#pragma once
#include "main/btl/BattleAutoFeed.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/DqvTask.hpp"

namespace btl {
    struct ResultMessageTask : DqvTask
    {
        int message_;                               // 0x08
        int unk_dqv_0c;                             // 0x0C (not used here; BattleActor2 gives it 0x14 bytes)
        int unk_dqv_10;                             // 0x10
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam);
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };

}
