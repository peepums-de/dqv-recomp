// Dragon Quest V: ov020's only code (Thumb). Main calls 0x0216F200 of
// whichever of ov018, ov019 and ov020 is loaded (DqvGlobal.hpp, ov018's name):
// ov020's returns its buffer, the screen effects' tiles (the overlay is
// nothing else); ov018's and ov019's do nothing. Main also reaches into the
// buffer directly, so it is a global.
#include <globaldefs.h>

unsigned char g_ov020TileBuffer[0xc000];

THUMB void* unkfunc_dqv_ov020_0216f200()
{
    return g_ov020TileBuffer;
}
