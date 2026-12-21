// Dragon Quest V: not in DQIV. TownSystem's part 19 (run by DqvPartManager): it runs
// and draws the world image map (DqvTownUnk02148084).
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownUnk02148084.hpp"

THUMB DqvTownPart02129df8::DqvTownPart02129df8()
{
}

THUMB DqvTownPart02129df8::~DqvTownPart02129df8()
{
}

THUMB void DqvTownPart02129df8::initialize()
{
}

THUMB void DqvTownPart02129df8::terminate()
{
}

THUMB void DqvTownPart02129df8::execute()
{
    DqvTownUnk02148084::getSingleton()->execute();
}

THUMB void DqvTownPart02129df8::draw()
{
    DqvTownUnk02148084::getSingleton()->draw();
}
