// Dragon Quest V: not in DQIV. One of the town's parts (TownSystem's
// part18_): it runs unkfunc_dqv_02045638's object, as the world map's
// FieldSystem does.
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB DqvTownPart0212e640::DqvTownPart0212e640()
{
}

THUMB DqvTownPart0212e640::~DqvTownPart0212e640()
{
}

THUMB void DqvTownPart0212e640::initialize()
{
    unkfunc_dqv_02045638()->unkfunc_dqv_0204568c();
}

THUMB void DqvTownPart0212e640::terminate()
{
    unkfunc_dqv_02045638()->unkfunc_dqv_02045c4c();
}

THUMB void DqvTownPart0212e640::execute()
{
    unkfunc_dqv_02045638()->unkfunc_dqv_02045c64();
}

THUMB void DqvTownPart0212e640::draw()
{
    unkfunc_dqv_02045638()->unkfunc_dqv_02045ce0();
}
