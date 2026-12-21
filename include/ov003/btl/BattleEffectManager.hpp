#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/param/Param.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/cmn/CommonEffectResource.hpp"
#include "ov003/btl/BattleEffectStorage.hpp"
#include "ov003/btl/BattleEffectTransform.hpp"
#include "ov003/btl/BattleEffectUnit.hpp"

namespace btl {
    struct BattleEffectManager {
        // DQV: no effectParam_ (effects are EffectParamData records) and no transform_
        BattleEffectStorage storage_;           // 0x0000
        cmn::CommonEffectResource resource_;    // 0x2F74
        BattleEffectUnit unit_[8];              // 0x37E4
        int wait_;                              // 0x40A4

        BattleEffectManager();
        ~BattleEffectManager();
        static BattleEffectManager* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void extraDraw();
        void draw();
        void setCameraPos();
        int isEnd();
        int isAllEnd();
        int getWeaponEffectID(status::PlayerStatus* player);
        param::EffectParam* getEffectParam(int id);
        int setupEffect(int id);
        int isEndWait();
        int getEffectParamIndex(int id);       // DQV: the EffectParamData record of effect id (DQIV: getEffectParam)

        void setSpecialTarget(int index, int ctrlId, int nullType) { unit_[index].setSpecialTarget(ctrlId, nullType); }
        void setWaitTime(int index, int wait) { unit_[index].setWaitTime(wait); }
    };
}
