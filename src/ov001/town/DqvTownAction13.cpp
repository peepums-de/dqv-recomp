// Dragon Quest V: not in DQIV. TownPlayerAction's action 13: Ranaruta in town
// (include/ov000/town/TownPlayerAction.hpp; the world map's is ov005's
// DqvFieldAction02128370). ScreenEffectManager's effect 5 runs, and day and night
// swap when it ends.
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB int DqvTownAction13::setup()
{
    unk_04 = 0;
    started_ = 0;
    return -1;
}

THUMB void DqvTownAction13::execute()
{
    update();
}

THUMB int DqvTownAction13::update()
{
    if (isEnd() == 1) {
        TownPlayerManager::getSingleton()->setRemote(0);
        if (started_ == 1) {
            data_020a10f8.setRanaLink();
            g_cmnPartyInfo.unkfunc_dqv_020154f4(0xd);
            if (g_cmnPartyInfo.unk_a0 == 0xd) {
                TownPlayerManager::getSingleton()->setRemote(1);
                g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
                if (data_020d4478.getTimeZone() == 4) {
                    data_020d4478.unkfunc_dqv_02031ed8(2);
                } else {
                    data_020d4478.unkfunc_dqv_02031ed8(4);
                }
            }
        }
        g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
        return ACTION_TYPE_WALK;
    }
    return -1;
}

THUMB void DqvTownAction13::unkfunc_dqv_0212f96c()
{
    TownPlayerManager::getSingleton()->setRemote(1);
    data_020c33b4.startEffect(5);
    if (data_020d4478.getTimeZone() == 4) {
        data_020c33b4.effect5_.isNight_ = 1;
    } else {
        data_020c33b4.effect5_.isNight_ = 0;
    }
    unk_04 = 0;
    started_ = 1;
}

THUMB int DqvTownAction13::isEnd()
{
    return data_020c33b4.isEnd();
}
