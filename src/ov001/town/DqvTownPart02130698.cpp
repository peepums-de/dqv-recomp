// Dragon Quest V: not in DQIV. TownSystem's part 7 (run by DqvPartManager): the
// town's shop list (a TownShopListMap) and its control (data_020dc048, opened
// after the town map).
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownShopListMap.hpp"
#include "main/window/MapControl.hpp"

static TownShopListMap s_shopListMap;

THUMB DqvTownPart02130698::DqvTownPart02130698()
{
}

THUMB DqvTownPart02130698::~DqvTownPart02130698()
{
}

THUMB void DqvTownPart02130698::initialize()
{
    data_020dc048.registShopList(&s_shopListMap);
}

THUMB void DqvTownPart02130698::terminate()
{
    s_shopListMap.cleanup();
}

THUMB void DqvTownPart02130698::execute()
{
    data_020dc048.execute();
    s_shopListMap.execute();
}

THUMB void DqvTownPart02130698::draw()
{
    s_shopListMap.draw();
}
