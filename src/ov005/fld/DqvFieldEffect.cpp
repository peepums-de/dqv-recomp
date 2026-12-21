// Dragon Quest V: not in DQIV. The base of the world map's effect units (Thumb,
// ov005): an id, a position and whether it runs.
#pragma ipa file
#include "ov005/fld/DqvFieldEffect.hpp"
#include "main/data/DataObject.hpp"

THUMB DqvFieldEffect::DqvFieldEffect()
{
    active_ = 0;
}

THUMB DqvFieldEffect::~DqvFieldEffect()
{
}

THUMB void DqvFieldEffect::start(int id)
{
    active_ = 1;
    id_ = id;
}

THUMB void DqvFieldEffect::stop()
{
    active_ = 0;
}

THUMB void DqvFieldEffect::execute()
{
}

THUMB void DqvFieldEffect::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d9ac;
