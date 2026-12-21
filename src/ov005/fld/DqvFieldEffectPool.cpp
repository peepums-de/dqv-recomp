// Dragon Quest V: not in DQIV. The world map effect manager's 16 units (Thumb,
// ov005): get hands out the first not running, count_ counts those out.
#pragma ipa file
#include "ov005/fld/DqvFieldEffect.hpp"

THUMB DqvFieldEffectPool::DqvFieldEffectPool()
{
}

THUMB DqvFieldEffectPool::~DqvFieldEffectPool()
{
}

THUMB void DqvFieldEffectPool::clear()
{
    count_ = 0;
    for (unsigned int i = 0; i < 16; i++) {
        unit_[i].active_ = 0;
    }
}

THUMB void DqvFieldEffectPool::unkfunc_dqv_021350d4()
{
}

THUMB DqvFieldEffectScreen* DqvFieldEffectPool::get(int pool)
{
    if (pool == 0) {
        count_++;
        for (unsigned int i = 0; i < 16; i++) {
            if (unit_[i].active_ == 0) {
                return &unit_[i];
            }
        }
    }
    return NULL;
}

THUMB void DqvFieldEffectPool::release(int pool)
{
    if (pool == 0) {
        count_--;
    }
}
