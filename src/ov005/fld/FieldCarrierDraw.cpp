// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldCarrierDraw.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the carriers' base only. DQV's base
// keeps no carrier_ pointer and passes SpriteCharacter's calls on through 17
// virtuals; DQIV's ship and balloon are not in this file (the ship has a file
// of its own, the balloon is gone).
#pragma ipa file
#include "ov001/fld/FieldCarrierDraw.hpp"

THUMB FieldCarrirerDraw::FieldCarrirerDraw()
{
}

THUMB FieldCarrirerDraw::~FieldCarrirerDraw()
{
}

THUMB void FieldCarrirerDraw::unkvirt_18(int a, int b)
{
}

THUMB void FieldCarrirerDraw::unkvirt_1c(int a)
{
}

THUMB void FieldCarrirerDraw::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
}

THUMB dss::Fix32Vector3* FieldCarrirerDraw::getPosition()
{
    return &position_;
}

THUMB void FieldCarrirerDraw::setHigh(int high)
{
}

THUMB void FieldCarrirerDraw::setAlpha(unsigned char alpha)
{
}
