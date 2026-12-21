// Dragon Quest V: not in DQIV. The world map's screen effects (Thumb, ov005): the
// trigger that waits for a running effect to end, and part 2, which runs
// ScreenEffectManager (data_020c33b4) and, while an effect covers the screen,
// stops drawing the stage, the player and the upper screen's maps.
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/part/DqvPartManager.hpp"

THUMB int DqvFieldTrigger02128974::check()
{
    if (data_020c33b4.active_ != 0) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger02128974::isEnd()
{
    if (data_020c33b4.isEnd()) {
        data_020c33b4.stopEffect();
        return 1;
    }
    return 0;
}

THUMB void DqvFieldTrigger02128974::start()
{
    unkfunc_dqv_020443d4();
}

THUMB DqvFieldPart021289b0::DqvFieldPart021289b0()
{
}

THUMB DqvFieldPart021289b0::~DqvFieldPart021289b0()
{
}

THUMB void DqvFieldPart021289b0::initialize()
{
    data_020c33b4.initialize();
}

THUMB void DqvFieldPart021289b0::terminate()
{
    data_020c33b4.terminate();
}

THUMB void DqvFieldPart021289b0::execute()
{
    data_020c33b4.execute();
}

THUMB void DqvFieldPart021289b0::draw()
{
    if (data_020c33b4.isEffectDrawing()) {
        DqvPartManager::getSingleton()->setDrawEnable(6, 0);
        DqvPartManager::getSingleton()->setDrawEnable(7, 0);
        DqvPartManager::getSingleton()->setDrawEnable(10, 0);
        DqvPartManager::getSingleton()->setDrawEnable(1, 0);
    }
    data_020c33b4.draw();
}
