// Dragon Quest V: not in DQIV. TownPlayerAction's action 15
// (include/ov000/town/TownPlayerAction.hpp): on a surface of type 4 the screen
// fades to white and back, a sound plays and a message opens (0x413E, or 0x4140
// when the one member left outside the carriage is alone).
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"

THUMB int DqvTownAction15::setup()
{
    return -1;
}

THUMB void DqvTownAction15::execute()
{
}

THUMB int DqvTownAction15::update()
{
    int ret = -1;
    if (!g_GlobalFade.isFadeEnd()) {
        return ret;
    }
    switch (step_) {
    case 0:
        data_0209d6cc.fadeInWhite(0x1e);
        SoundManager::playSe(0x454, 0);
        unkfunc_dqv_02033ec4();
        step_ = 1;
    case 1: {
        int message = 0x413e;
        status::g_Party.setBattleMode();
        if (status::g_Party.getCarriageOutAliveCount() == 1 && status::g_Party.unkfunc_dqv_0200c984() == 0) {
            message += 2;
        }
        TownWindowSystem::getSingleton()->openMessage(message, 1);
        ret = ACTION_TYPE_WALK;
        break;
    }
    }
    return ret;
}

THUMB void DqvTownAction15::unkfunc_dqv_0212fd94()
{
    data_0209d6cc.fadeOutWhite(0x1e, 1);
    step_ = 0;
}
