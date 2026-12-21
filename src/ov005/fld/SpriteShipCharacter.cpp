// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/SpriteShipCharacter.cpp, changed to DQV's
// (Thumb, ov005): the ships' wave, 32x24 frames (DQIV: the ship itself, 40x40),
// set up with a frame size.
#pragma ipa file
#include "ov001/fld/SpriteShipCharacter.hpp"

THUMB SpriteShipCharacter::SpriteShipCharacter()
{
}

THUMB SpriteShipCharacter::~SpriteShipCharacter()
{
}

THUMB void SpriteShipCharacter::setup(const char* name)
{
    SpriteCharacter::setup(name, 0x20, 0x20, 0);
    frameHeight_ = 0x18;
    frameWidth_ = 0x20;
    unkfunc_0204b33c();
}

THUMB void SpriteShipCharacter::execute()
{
    if (flag_.check(FLAG_ANIM_NEUTRAL)) {
        if (!(allFlag_.flag_ & FLAG_ANIM)) {
            return;
        }
    } else if (!flag_.check(FLAG_ANIM)) {
        return;
    }
    switch (anmIndex_ / 6) {
    case 0:
        setUV(0, 0, 0x20, 0x18);
        break;
    case 1:
        setUV(0x20, 0, 0x40, 0x18);
        break;
    case 2:
        setUV(0x40, 0, 0x60, 0x18);
        break;
    case 3:
        setUV(0x60, 0, 0x80, 0x18);
        break;
    case 4:
        setUV(0, 0x18, 0x20, 0x30);
        break;
    case 5:
        setUV(0x20, 0x18, 0x40, 0x30);
        break;
    case 6:
        setUV(0x40, 0x18, 0x60, 0x30);
        break;
    }
    anmIndex_++;
    anmIndex_ = dss::loop(anmIndex_, 0, 0x2a);
}
