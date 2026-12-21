// Dragon Quest V (PC build): portable C for the ARM assembly functions of
// libs/NitroSDK/src/fx/fx_mtx44.c (their asm bodies are under #ifndef DQ5_PC).
// fx32 values: 0x1000 is 1.0.
#include "../../libs/NitroSDK/src/fx/fx_internal.h"

/* Sets a 4x4 matrix to identity. */
void func_02062740(Mtx44* m)
{
    m->_00 = 0x1000;
    m->_01 = 0;
    m->_02 = 0;
    m->_03 = 0;
    m->_10 = 0;
    m->_11 = 0x1000;
    m->_12 = 0;
    m->_13 = 0;
    m->_20 = 0;
    m->_21 = 0;
    m->_22 = 0x1000;
    m->_23 = 0;
    m->_30 = 0;
    m->_31 = 0;
    m->_32 = 0;
    m->_33 = 0x1000;
}

/* Copies a 4x4 matrix into a 4x3 matrix (drops the last column). */
void func_0206276c(const Mtx44* src, Mtx43* dst)
{
    dst->_00 = src->_00;
    dst->_01 = src->_01;
    dst->_02 = src->_02;
    dst->_10 = src->_10;
    dst->_11 = src->_11;
    dst->_12 = src->_12;
    dst->_20 = src->_20;
    dst->_21 = src->_21;
    dst->_22 = src->_22;
    dst->_30 = src->_30;
    dst->_31 = src->_31;
    dst->_32 = src->_32;
}
