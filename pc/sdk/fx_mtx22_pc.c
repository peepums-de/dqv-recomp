// Dragon Quest V (PC build): portable C for the ARM assembly function of
// libs/NitroSDK/src/fx/fx_mtx22.c (its asm body is under #ifndef DQ5_PC).
#include "../../libs/NitroSDK/src/fx/fx_internal.h"

/* Sets a 2x2 matrix to identity. */
void func_02061b70(UnkMtx22* m)
{
    m->_00 = 0x1000;
    m->_01 = 0;
    m->_10 = 0;
    m->_11 = 0x1000;
}
