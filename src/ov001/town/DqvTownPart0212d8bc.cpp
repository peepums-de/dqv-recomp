// Dragon Quest V: not in DQIV. TownSystem's part 3 (run by DqvPartManager): the
// screen effects (ScreenEffectManager data_020c33b4; while one starts, the
// scene's parts stop drawing), and two of the town's triggers.
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/DqvTownUnk0214e56c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/part/DqvPartManager.hpp"

THUMB int DqvTownTrigger0212d84c::check()
{
    if (unkfunc_dqv_0214e56c()->end_ == 0 || unkfunc_dqv_02128074()->done_ == 0) {
        BillboardCharacter::setAllCharaAnim(0);
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0212d84c::start()
{
    unkfunc_dqv_02044a14();
}

THUMB int DqvTownTrigger0212d84c::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger0212d880::check()
{
    if (data_020c33b4.active_) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger0212d880::isEnd()
{
    if (data_020c33b4.isEnd()) {
        data_020c33b4.stopEffect();
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0212d880::start()
{
    unkfunc_dqv_020445fc();
}

THUMB DqvTownPart0212d8bc::DqvTownPart0212d8bc()
{
}

THUMB DqvTownPart0212d8bc::~DqvTownPart0212d8bc()
{
}

THUMB void DqvTownPart0212d8bc::initialize()
{
    data_020c33b4.initialize();
}

THUMB void DqvTownPart0212d8bc::terminate()
{
    data_020c33b4.terminate();
}

THUMB void DqvTownPart0212d8bc::execute()
{
    if (data_020c33b4.isEffectStarted()) {
        DqvPartManager::getSingleton()->setDrawEnable(2, 0);
        DqvPartManager::getSingleton()->setDrawEnable(3, 0);
        DqvPartManager::getSingleton()->setDrawEnable(4, 0);
        DqvPartManager::getSingleton()->setDrawEnable(5, 0);
        DqvPartManager::getSingleton()->setDrawEnable(6, 0);
        DqvPartManager::getSingleton()->setDrawEnable(7, 0);
        DqvPartManager::getSingleton()->setDrawEnable(8, 0);
        DqvPartManager::getSingleton()->setDrawEnable(9, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xd, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xa, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xb, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xe, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xf, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0xc, 0);
        DqvPartManager::getSingleton()->setDrawEnable(0x11, 0);
    }
    data_020c33b4.execute();
}

THUMB void DqvTownPart0212d8bc::draw()
{
    data_020c33b4.draw();
}
