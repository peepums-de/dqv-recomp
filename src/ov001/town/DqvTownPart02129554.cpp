// Dragon Quest V: not in DQIV. TownSystem's part 20 (run by DqvPartManager): it
// forwards to the specialty marks (DqvTownUnk021296d0).
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownUnk021296d0.hpp"

THUMB DqvTownPart02129554::DqvTownPart02129554()
{
}

THUMB DqvTownPart02129554::~DqvTownPart02129554()
{
}

THUMB void DqvTownPart02129554::initialize()
{
    DqvTownUnk021296d0::getSingleton()->initialize();
}

THUMB void DqvTownPart02129554::terminate()
{
    DqvTownUnk021296d0::getSingleton()->terminate();
}

THUMB void DqvTownPart02129554::execute()
{
    DqvTownUnk021296d0::getSingleton()->execute();
}

THUMB void DqvTownPart02129554::draw()
{
    DqvTownUnk021296d0::getSingleton()->draw();
}
