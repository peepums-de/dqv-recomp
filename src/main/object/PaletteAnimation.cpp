// Dragon Quest V: from DQIV-DECOMP's src/main/object/DSSAObjectWithCamera.cpp, its
// PaletteAnimation part (a file of its own in DQV)
#pragma ipa file
#include "main/object/DSSAObject.hpp"

ARM PaletteAnimation::PaletteAnimation()
{
    frame16_ = 0;
    frame256_ = 0;
}

ARM void PaletteAnimation::setup(void* data)
{
    PaletteAnimationHeader* header = (PaletteAnimationHeader*)data;
    header_ = *header++;
    if (header_.mode_ == 0) {
        frame16_ = (PaletteFrame16*)header;
    } else {
        frame256_ = (PaletteFrame256*)header;
    }
}

ARM int PaletteAnimation::getWait(int frame)
{
    if (header_.mode_ == 0) {
        return frame16_[frame].wait_;
    }
    return frame256_[frame].wait_;
}

ARM unsigned short* PaletteAnimation::getColor(int frame)
{
    if (header_.mode_ == 0) {
        return frame16_[frame].color_;
    }
    return frame256_[frame].color_;
}

ARM int PaletteAnimation::getColorCount()
{
    if (header_.mode_ == 0) {
        return 16;
    }
    return 256;
}

ARM int PaletteAnimation::getFrameCount()
{
    return header_.frameCount_;
}
