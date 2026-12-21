// Dragon Quest V: from DQIV-DECOMP's src/main/dss/Font.cpp, changed to DQV's (Thumb; five characters always in color 7)
#include "main/dss/Font.hpp"

THUMB DssFont::DssFont()
{
    unk_08 = 0;
    height_ = 0;
}

THUMB void DssFont::load(void* data, int height)
{
    func_02069030(&font_, data);
    unsigned short index = func_02069060(&font_, '%');
    if (index != 0xffff) {
        font_.info_->alterCharIndex_ = index;
    }
    height_ = height;
}

THUMB int DssFont::drawChar(G2dCharCanvas* canvas, int x, int y, int color, unsigned short c)
{
    if (canvas == NULL) {
        unsigned short index = func_02069060(&font_, c);
        if (index == 0xffff) {
            index = font_.info_->alterCharIndex_;
        }
        return func_020690a8(&font_, index)->charWidth_;
    }
    // DQV: these characters are always drawn in color 7
    if (c == 0x246a) {
        color = 7;
    }
    if (c == 0x2474) {
        color = 7;
    }
    if (c == 0x247e) {
        color = 7;
    }
    if (c == 0x2488) {
        color = 7;
    }
    if (c == 0x2492) {
        color = 7;
    }
    return func_02069d94(canvas, &font_, x, y, color, c);
}
