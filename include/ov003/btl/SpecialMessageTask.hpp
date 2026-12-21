#pragma once
#include "main/btl/BattleAutoFeed.hpp"
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/param/Param.hpp"
#include "main/task/PartTask.hpp"
#include "main/task/PartTaskManager.hpp"
#include "main/task/DqvTask.hpp"
#include "ov003/btl/BattleEffectUnit.hpp"
#include "ov003/btl/BattleEffectManager.hpp"

namespace btl {
    struct SpecialMessageTask : DqvTask
    {
        int message_;                               // 0x08
        int counter_;                               // 0x0C
        static status::UseActionParam* s_useActionParam;
        static void setup(status::UseActionParam* useActionParam);
        virtual void start();
        virtual void end();
        virtual void update();
        virtual int isEnd();
    };

}


extern int currentTarget_; //currentTarget_
extern int targetCount_; //targetCount_


