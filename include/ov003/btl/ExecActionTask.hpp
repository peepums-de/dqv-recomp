#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/DqvTask.hpp"
#include "main/status/BaseActionStatus.hpp"

namespace btl { struct BattleActorManager2; }
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/ExcelParam.hpp"
#include "ov003/btl/SpecialMessageTask.hpp"
#include "ov003/btl/BattleSelectTargetParam.hpp"
#include "ov015/btl/BattleSelectTarget.hpp"

namespace btl {
    // DQV: runs the action (main's action code: func_0201e0a0 and the two after it)
    struct ExecActionTask : DqvTask {
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam) { s_useActionParam = useActionParam; }
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };

    // DQV: an ExecActionTask that runs the action at the first target only
    struct DqvActionTask02128b7c : ExecActionTask {
        int run_;                                   // 0x08  1: the action ran
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };
}
