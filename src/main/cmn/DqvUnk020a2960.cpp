// Dragon Quest V (no DQIV counterpart; the names are ours): a singleton
// holding one MenuSprite (see the header)
#include "main/cmn/DqvUnk020a2960.hpp"

THUMB DqvUnk020a2960* DqvUnk020a2960::getSingleton()
{
    static DqvUnk020a2960 instance;
    return &instance;
}

THUMB DqvUnk020a2960::DqvUnk020a2960()
{
}

THUMB DqvUnk020a2960::~DqvUnk020a2960()
{
}

THUMB void DqvUnk020a2960::unload()
{
    if (sprite_.isLoaded()) {
        sprite_.unload();
    }
}

THUMB void DqvUnk020a2960::draw()
{
    if (sprite_.isLoaded()) {
        sprite_.draw();
    }
}
