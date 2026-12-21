// Dragon Quest V: not in DQIV. The town's characters part (TownSystem's
// member, run by DqvPartManager): it forwards to TownCharacterManager and,
// when the town ends, puts DisplayCharacter's sleeping offsets back to their
// defaults (scripts change them). A file of its own: its float constants
// come before its vtable (and `#pragma ipa file` lays them out last first).
#pragma ipa file
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "main/object/DisplayCharacter.hpp"

THUMB DqvTownPart0213140c::DqvTownPart0213140c()
{
}

THUMB DqvTownPart0213140c::~DqvTownPart0213140c()
{
}

THUMB void DqvTownPart0213140c::initialize()
{
    TownCharacterManager::getSingleton()->initialize();
}

THUMB void DqvTownPart0213140c::terminate()
{
    DisplayCharacter::sleepBodyOffset_ = dss::Fix32(0.27f);
    DisplayCharacter::sleepHeadOffset_ = dss::Fix32(0.173f);
    DisplayCharacter::sleepHeight_ = dss::Fix32(0.194f);
    TownCharacterManager::getSingleton()->terminate();
}

THUMB void DqvTownPart0213140c::execute()
{
    TownCharacterManager::getSingleton()->execute();
}

THUMB void DqvTownPart0213140c::draw()
{
    TownCharacterManager::getSingleton()->draw();
}
