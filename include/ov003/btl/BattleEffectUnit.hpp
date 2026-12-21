#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/param/Param.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/cmn/CommonEffectResource.hpp"
#include "ov003/btl/BattleEffectStorage.hpp"

namespace btl {
    struct BattleEffectUnit {
        // DQV's layout: the effect is an EffectParamData record (-1: none); no
        // cameraWait_ (no wait for the camera's animation), a flag at the end
        int effect_;                            // 0x000
        dss::Fix32Vector3 targetPos_[12];       // 0x004
        int result_[12];                        // 0x094
        BattleEffectGroup* group_[12];          // 0x0C4
        int hit_;                               // 0x0F4
        int pass_;                              // 0x0F8
        int start_;                             // 0x0FC
        int frame_;                             // 0x100
        int max_;                               // 0x104
        int process_;                           // 0x108
        int target_;                            // 0x10C
        int type_;                              // 0x110
        int unk_dqv_114;                        // 0x114 0: the target sits lower (setEffectPosition)

        static cmn::CommonEffectResource* resource_;
        static BattleEffectStorage* storage_;

        BattleEffectUnit();
        ~BattleEffectUnit();
        static void setControlData(BattleEffectStorage* storage, cmn::CommonEffectResource* resource);
        void initialize();
        void terminate();
        void setTarget(status::UseActionParam& useActionParam, int flag);
        void setTarget(status::UseActionParam& useActionParam);     // DQV: no flag
        void setTarget(status::CharacterStatus* target, int nullType);
        void setSpecialTarget(int drawCtrlId, int nullType);
        void setup(param::EffectParam* effect);
        void setup(int effectIndex);            // DQV: an EffectParamData record
        void cleanup();
        void setEffectPosition(int index, int drawCtrlId, int nullType);
        void shufflePosition();
        void setupEffectGroup(int index);
        void cleanupEffectGroup(int index);
        void draw();
        void extraDraw();
        void waitStart();
        void execute();
        int getHitFrame();
        bool isEnable();
        void setWaitTime(int wait);
        void setFaildTarget(int index, int flag);
    };
}
