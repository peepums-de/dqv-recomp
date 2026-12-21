// Dragon Quest V: not in DQIV. TownSystem's part 9 (run by DqvPartManager): it runs
// the stage singleton (DqvTownUnk02152b9c: time-of-day colours, darkness mask, booby
// traps, the block puzzle, the lights).
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownUnk02152b9c.hpp"

THUMB DqvTownPart0212f530::DqvTownPart0212f530()
{
}

THUMB DqvTownPart0212f530::~DqvTownPart0212f530()
{
}

THUMB void DqvTownPart0212f530::initialize()
{
    DqvTownUnk02152b9c::getSingleton()->initialize();
}

THUMB void DqvTownPart0212f530::terminate()
{
    DqvTownUnk02152b9c::getSingleton()->terminate();
}

THUMB void DqvTownPart0212f530::execute()
{
    DqvTownUnk02152b9c::getSingleton()->execute();
}

THUMB void DqvTownPart0212f530::draw()
{
    DqvTownUnk02152b9c::getSingleton()->draw();
}
