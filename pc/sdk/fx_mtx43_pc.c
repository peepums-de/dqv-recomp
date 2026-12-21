// Dragon Quest V (PC build): portable C for the ARM assembly functions of
// libs/NitroSDK/src/fx/fx_mtx43.c (their asm bodies are under #ifndef DQ5_PC).
// fx32 values: 0x1000 is 1.0.
#include "../../libs/NitroSDK/src/fx/fx_internal.h"

/* Sets a 4x3 matrix to identity. */
void func_02061f58(Mtx43* m)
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
    m->_30 = 0;
    m->_31 = 0;
    m->_32 = 0;
}

/* Copies a 4x3 matrix into a 4x4 matrix (last column 0, 0, 0, 1). */
void func_02088d68(const Mtx43* src, Mtx44* dst)
{
    dst->_00 = src->_00;
    dst->_01 = src->_01;
    dst->_02 = src->_02;
    dst->_03 = 0;
    dst->_10 = src->_10;
    dst->_11 = src->_11;
    dst->_12 = src->_12;
    dst->_13 = 0;
    dst->_20 = src->_20;
    dst->_21 = src->_21;
    dst->_22 = src->_22;
    dst->_23 = 0;
    dst->_30 = src->_30;
    dst->_31 = src->_31;
    dst->_32 = src->_32;
    dst->_33 = 0x1000;
}

/* Rotation around the X axis (no translation). */
void func_02061fe8(Mtx43* m, s32 sinVal, s32 cosVal)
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
    m->_30 = 0;
    m->_31 = 0;
    m->_32 = 0;
}

/* Rotation around the Y axis (no translation). */
void func_02062008(Mtx43* m, s32 sinVal, s32 cosVal)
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
    m->_30 = 0;
    m->_31 = 0;
    m->_32 = 0;
}

/* Rotation around the Z axis (no translation). */
void func_02062024(Mtx43* m, s32 sinVal, s32 cosVal)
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
    m->_30 = 0;
    m->_31 = 0;
    m->_32 = 0;
}
