// PC build: the game's DS Protect check (func_02007e74, encrypted ARM code in
// the retail ROM that the decomp leaves out). It reports a copied or
// flash-cart game; src/main/cmn/UnkFunc02086df0.cpp counts its reports and
// src/main/global/DqvGlobal.cpp takes items away once they add up. The
// owner's ROM is checked by its SHA-1 at launch: never a copy here.
#include <nitro/types.h>

extern "C" s32 func_02007e74(s32 size)
{
    (void)size;
    return 0;  // nothing found
}
