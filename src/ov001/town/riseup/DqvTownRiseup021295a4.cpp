// Dragon Quest V: not in DQIV. A rising 3D effect (a cmn::CommonEffectCubic), the riseup
// manager's type 2 (include/ov000/town/riseup/TownRiseup.hpp).
#include "ov000/town/riseup/TownRiseup.hpp"

THUMB DqvTownRiseup021295a4::DqvTownRiseup021295a4()
{
}

THUMB DqvTownRiseup021295a4::~DqvTownRiseup021295a4()
{
}

THUMB void DqvTownRiseup021295a4::setup(int type)
{
    TownRiseupBase::setup(type);
    effect_.setDisplayType(2);
    effect_.setPosition(position_);
    effect_.start();
}

THUMB void DqvTownRiseup021295a4::setResource(void* resource)
{
    effect_.setup((cmn::CommonEffectData*)resource, 1);
}

THUMB void DqvTownRiseup021295a4::execute()
{
}

THUMB void DqvTownRiseup021295a4::draw()
{
    if (enable_ != 0) {
        effect_.draw();
        if (effect_.isEnd()) {
            enable_ = 0;
        }
    }
}

THUMB void DqvTownRiseup021295a4::cleanup()
{
    TownRiseupBase::cleanup();
    effect_.cleanup(1);
}

THUMB void DqvTownRiseup021295a4::setPosition(dss::Fix32Vector3 pos)
{
    position_ = pos;
    effect_.setPosition(position_);
}

THUMB bool DqvTownRiseup021295a4::isFinish()
{
    if (effect_.isEnd()) {
        return true;
    }
    if (enable_ == 0) {
        return true;
    }
    return false;
}
