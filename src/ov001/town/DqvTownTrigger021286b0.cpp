// Dragon Quest V: not in DQIV. A town trigger (part 1's list, TownSystem's
// unk_1ac): g_cmnPartyInfo's request 0x13 puts the player at the map's origin,
// turns the camera and lets the map be drawn farther away until A, B, L or R
// takes the player back (DqvGameStart's 0xA9 to unk_ec) at the usual distance.
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/window/NormalControl.hpp"


THUMB int DqvTownTrigger021286b0::check()
{
    if (g_cmnPartyInfo.unk_a0 == 0x13) {
        dss::Fix32Vector3 pos(0, 0, 0);
        TownPlayerManager::getSingleton()->setPosition(pos);
        dss::Vector3<short> angle(s_cameraAngle[2], s_cameraAngle[0], s_cameraAngle[1]);
        TownCamera::getSingleton()->setDefaultAngle(angle);
        TownPlayerManager::getSingleton()->setLock(1);
        TownPlayerManager::getSingleton()->unkVirtual_28();
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        TownStageManager::getSingleton()->setClipDistance(s_clipFar);
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger021286b0::isEnd()
{
    window::g_NormalControl.checkCamera();
    if (dss::g_Pad.edge() & 1 || dss::g_Pad.edge() & 2 || dss::g_Pad.edge() & 0x800 || dss::g_Pad.edge() & 0x400) {
        data_020a10f8.setExtraLinkTown(0xa9, &g_cmnPartyInfo.unk_ec, g_cmnPartyInfo.unk_f8);
        TownStageManager::getSingleton()->setClipDistance(s_clipDefault);
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger021286b0::start()
{
    unkfunc_dqv_0204461c();
}

short DqvTownTrigger021286b0::s_cameraAngle[3] = {0, 0, -819};
const dss::Fix32 DqvTownTrigger021286b0::s_clipFar(0x44000);
const dss::Fix32 DqvTownTrigger021286b0::s_clipDefault(0x3c000);
