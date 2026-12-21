// Dragon Quest V (PC build): portable C for the ARM assembly functions of
// libs/NitroSDK/src/fx/fx_mtx33.c (their asm bodies are under #ifndef DQ5_PC).
// fx32 values: 0x1000 is 1.0.
#include "../../libs/NitroSDK/src/fx/fx_internal.h"

/* Sets a 3x3 matrix to identity. */
void func_02061b88(Mtx33* m)
{
    m->_00 = 0x1000;
    m->_01 = 0;
    m->_02 = 0;
    m->_10 = 0;
    m->_11 = 0x1000;
    m->_12 = 0;
    m->_20 = 0;
    m->_21 = 0;
    m->_22 = 0x1000;
}

/* Rotation around the X axis. */
void func_02061c6c(Mtx33* m, s32 sinVal, s32 cosVal)
{
    m->_00 = 0x1000;
    m->_01 = 0;
    m->_02 = 0;
    m->_10 = 0;
    m->_11 = cosVal;
    m->_12 = sinVal;
    m->_20 = 0;
    m->_21 = -sinVal;
    m->_22 = cosVal;
}

/* Rotation around the Y axis. */
void func_02061c88(Mtx33* m, s32 sinVal, s32 cosVal)
{
    m->_00 = cosVal;
    m->_01 = 0;
    m->_02 = -sinVal;
    m->_10 = 0;
    m->_11 = 0x1000;
    m->_12 = 0;
    m->_20 = sinVal;
    m->_21 = 0;
    m->_22 = cosVal;
}

/* Rotation around the Z axis. */
void func_02061ca4(Mtx33* m, s32 sinVal, s32 cosVal)
{
    m->_00 = cosVal;
    m->_01 = sinVal;
    m->_02 = 0;
    m->_10 = -sinVal;
    m->_11 = cosVal;
    m->_12 = 0;
    m->_20 = 0;
    m->_21 = 0;
    m->_22 = 0x1000;
}
