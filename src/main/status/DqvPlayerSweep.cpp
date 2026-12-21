// Dragon Quest V: a global task (0x020F3520) that moves the player over a 5x5 grid of
// spots round the map's centre, one every 10 frames once a fade has ended (DQV's, not in
// DQIV; looks like a debug aid)
#include "main/global/Global.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/status/DqvPhaseTask.hpp"

DqvPlayerSweep data_020f3520;

THUMB DqvPlayerSweep::DqvPlayerSweep()
{
    active_ = 0;
}

THUMB void DqvPlayerSweep::onUpdate()
{
    if (active_ && g_GlobalFade.isFadeEnd()) {
        if (wait_ == 0) {
            int spot = spot_;
            dss::Fix32Vector3 pos;
            pos.vx.value = ((spot % 5) * 4 - 10) << 12;
            pos.vy.value = 1 << 12;
            pos.vz.value = ((spot / 5) * 4 - 10) << 12;
            TownPlayerManager::getSingleton()->setPosition(pos);
        }
        if (wait_ == 10) {
            spot_++;
            if (spot_ == 25) {
                spot_ = 0;
                setPhase(1);
            } else {
                wait_ = 0;
                setPhase(2);
            }
        } else {
            wait_++;
        }
    }
}

THUMB void DqvPlayerSweep::start()
{
    active_ = 1;
    wait_ = 0;
    spot_ = 0;
    setPhase(2);
}
