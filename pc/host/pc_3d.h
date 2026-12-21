// PC host: the 3D engine (gx.cpp)
#pragma once
#include "pc_host.h"

namespace pc3d {
// a line of the DS's own 3D picture (256 pixels): DS colour (15 bits) in the
// low half, alpha 0-31 in bits 24-31 (0: no pixel); null: no 3D this frame
const u32* ds_line(int y);
void frame();  // at the frame boundary: draws the swapped frame
unsigned ds_texture();  // the DS's own 3D picture (256x192, RGBA, DS line 0 in row 0)
void set_hd_size(int w, int h);
// whether the DS picture's lines are read back from the GPU for ds2d (on by
// default; the Thor turns it off for frames whose 2D engines are not drawn)
void want_lines(bool on);
}  // namespace pc3d
