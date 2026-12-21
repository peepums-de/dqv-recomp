// Dragon Quest V: not in DQIV. TownPlayerAction's action 14: Riremito in town
// (include/ov000/town/TownPlayerAction.hpp). ScreenEffectManager's effect 6 runs,
// then the party goes out to the world map by the town's exit (data_020d45f8).
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"

THUMB int DqvTownAction14::setup()
{
    return -1;
}

THUMB void DqvTownAction14::execute()
{
    update();
}

THUMB int DqvTownAction14::update()
{
    if (isEnd() == 1) {
        TownPlayerManager::getSingleton()->setRemote(0);
        int mapNo = data_020d45f8.unk_6c;
        if (data_020d45f8.unk_70 == 999) {
            dss::Fix32Vector3 pos(0, 0, 0);
            int ship = 0;
            switch (mapNo) {
            case 0x1a:
                ship = 1;
                pos.vy.value = 0xa000;
                break;
            case 0x2e:
            case 0x2f:
                ship = 1;
                break;
            }
            if (ship == 1) {
                if (data_020d4718.unkfunc_dqv_0203268c(0) == 1) {
                    g_cmnPartyInfo.unk_94[0] = 0;
                } else {
                    g_cmnPartyInfo.unk_94[0] = 1;
                }
                g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_SHIP_IKADA;
            }
            data_020a10f8.setExtraExitField(mapNo, &pos);
        } else {
            if (data_020d45f8.unk_70 == 0x65) {
                mapNo = 0x10064;
            } else if (data_020d45f8.unk_70 == 0x70) {
                mapNo = 0x10068;
            }
            data_020a10f8.setExtraExitTown(data_020d45f8.unk_70, mapNo);
        }
        return ACTION_TYPE_WALK;
    }
    return -1;
}

THUMB int DqvTownAction14::isEnd()
{
    return data_020c33b4.isEnd();
}

THUMB void DqvTownAction14::unkfunc_dqv_0212faa0()
{
    TownPlayerManager::getSingleton()->setRemote(1);
    unk_04 = 0;
    data_020c33b4.startEffect(6);
    g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_NONE;
}
