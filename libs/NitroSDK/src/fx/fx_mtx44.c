// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/fx/fx_mtx44.c, with the projections
// DQV's newer SDK has (MTX_PerspectiveW, MTX_OrthoW)
#include "fx_internal.h"

/* Sets a 4x4 matrix to identity. */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_02062740(register Mtx44* m) {
    mov     r2, #0x1000
    mov     r3, #0
    stmia   r0!, {r2, r3}
    mov     r1, #0
    stmia   r0!, {r1, r3}
    stmia   r0!, {r1, r2, r3}
    stmia   r0!, {r1, r3}
    stmia   r0!, {r1, r2, r3}
    stmia   r0!, {r1, r3}
    stmia   r0!, {r1, r2}
    bx      lr
}
#endif

/* Copies a 4x4 matrix into a 4x3 matrix (drops the last column). */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_0206276c(register const Mtx44* src, register Mtx43* dst) {
    ldmia   r0!, {r2-r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2-r3, r12}
    ldmia   r0!, {r2-r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2-r3, r12}
    ldmia   r0!, {r2-r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2-r3, r12}
    ldmia   r0!, {r2-r3, r12}
    add     r0, r0, #4
    stmia   r1!, {r2-r3, r12}
    bx      lr
}
#endif

void func_020627a0(const Mtx44* a, const Mtx44* b, Mtx44* ab) {
    Mtx44  tmp;
    Mtx44* m;
    s32    xa, ya, za, wa;
    s32    xb, yb, zb, wb;

    if (ab == b) {
        m = &tmp;
    } else {
        m = ab;
    }

    xa = a->_00;
    ya = a->_01;
    za = a->_02;
    wa = a->_03;

    m->_00 = (s32)(((s64)xa * b->_00 + (s64)ya * b->_10 + (s64)za * b->_20 + (s64)wa * b->_30) >> 12);
    m->_01 = (s32)(((s64)xa * b->_01 + (s64)ya * b->_11 + (s64)za * b->_21 + (s64)wa * b->_31) >> 12);
    m->_03 = (s32)(((s64)xa * b->_03 + (s64)ya * b->_13 + (s64)za * b->_23 + (s64)wa * b->_33) >> 12);

    xb = b->_02;
    yb = b->_12;
    zb = b->_22;
    wb = b->_32;

    m->_02 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);

    xa = a->_10;
    ya = a->_11;
    za = a->_12;
    wa = a->_13;

    m->_12 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);
    m->_11 = (s32)(((s64)xa * b->_01 + (s64)ya * b->_11 + (s64)za * b->_21 + (s64)wa * b->_31) >> 12);
    m->_13 = (s32)(((s64)xa * b->_03 + (s64)ya * b->_13 + (s64)za * b->_23 + (s64)wa * b->_33) >> 12);

    xb = b->_00;
    yb = b->_10;
    zb = b->_20;
    wb = b->_30;

    m->_10 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);

    xa = a->_20;
    ya = a->_21;
    za = a->_22;
    wa = a->_23;

    m->_20 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);
    m->_21 = (s32)(((s64)xa * b->_01 + (s64)ya * b->_11 + (s64)za * b->_21 + (s64)wa * b->_31) >> 12);
    m->_23 = (s32)(((s64)xa * b->_03 + (s64)ya * b->_13 + (s64)za * b->_23 + (s64)wa * b->_33) >> 12);

    xb = b->_02;
    yb = b->_12;
    zb = b->_22;
    wb = b->_32;

    m->_22 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);

    xa = a->_30;
    ya = a->_31;
    za = a->_32;
    wa = a->_33;

    m->_32 = (s32)(((s64)xa * xb + (s64)ya * yb + (s64)za * zb + (s64)wa * wb) >> 12);
    m->_31 = (s32)(((s64)xa * b->_01 + (s64)ya * b->_11 + (s64)za * b->_21 + (s64)wa * b->_31) >> 12);
    m->_30 = (s32)(((s64)xa * b->_00 + (s64)ya * b->_10 + (s64)za * b->_20 + (s64)wa * b->_30) >> 12);
    m->_33 = (s32)(((s64)xa * b->_03 + (s64)ya * b->_13 + (s64)za * b->_23 + (s64)wa * b->_33) >> 12);

    if (m == &tmp) {
        *ab = tmp;
    }
}

/* CP_SetDivImm64_32: a 64/32 division started without setting the mode */
static inline void SetDivImm64_32(u64 numer, u32 denom) {
    *(u64*)0x04000290 = numer;
    *(u64*)0x04000298 = denom;
}

static inline s32 FX_Mul32x64c(s32 v32, s64 v64c) {
    s64 tmp = v64c * v32 + 0x80000000LL;
    return (s32)(tmp >> 32);
}

static inline s32 FX_MulInline(s32 v1, s32 v2) {
    return (s32)(((s64)v1 * v2 + 0x800LL) >> 12);
}

/* A perspective projection (fovy as its sine and cosine), W scaled by scaleW
   (DQV: the SDK's newer fx_mtx44.c) */
void MTX_PerspectiveW(s32 fovySin, s32 fovyCos, s32 aspect, s32 n, s32 f, s32 scaleW, Mtx44* mtx) {
    s32 one_tan;
    s64 inv_fn;
    s32 t;

    one_tan = FX_Divide(fovyCos, fovySin);
    SetDivImm64_32((u64)0x1000 << 32, (u32)(n - f));
    if (scaleW != 0x1000) {
        one_tan = (one_tan * scaleW) / 0x1000;
    }
    mtx->_01 = 0;
    mtx->_02 = 0;
    mtx->_03 = 0;
    mtx->_10 = 0;
    mtx->_11 = one_tan;
    mtx->_12 = 0;
    mtx->_13 = 0;
    mtx->_20 = 0;
    mtx->_21 = 0;
    mtx->_23 = -scaleW;
    mtx->_30 = 0;
    mtx->_31 = 0;
    mtx->_33 = 0;
    inv_fn = FX_GetDivResultFx64c();
    SetDivImm64_32((u64)((s64)one_tan << 32), (u32)aspect);
    if (scaleW != 0x1000) {
        inv_fn = (inv_fn * scaleW) / 0x1000;
    }
    mtx->_22 = FX_Mul32x64c(f + n, inv_fn);
    t = FX_MulInline(n << 1, f);
    mtx->_32 = FX_Mul32x64c(t, inv_fn);
    mtx->_00 = FX_GetDivResult();
}

/* An orthographic projection, W scaled by scaleW (DQV: the SDK's newer fx_mtx44.c) */
void MTX_OrthoW(s32 t, s32 b, s32 l, s32 r, s32 n, s32 f, s32 scaleW, Mtx44* mtx) {
    s64 inv1, inv2, inv3;

    FX_InvAsync(r - l);
    mtx->_01 = 0;
    mtx->_02 = 0;
    mtx->_03 = 0;
    mtx->_10 = 0;
    mtx->_12 = 0;
    mtx->_13 = 0;
    mtx->_20 = 0;
    mtx->_21 = 0;
    mtx->_23 = 0;
    mtx->_33 = scaleW;
    inv1 = FX_GetDivResultFx64c();
    SetDivImm64_32((u64)0x1000 << 32, (u32)(t - b));
    if (scaleW != 0x1000) {
        inv1 = (inv1 * scaleW) / 0x1000;
    }
    mtx->_00 = FX_Mul32x64c(0x2000, inv1);
    inv2 = FX_GetDivResultFx64c();
    SetDivImm64_32((u64)0x1000 << 32, (u32)(n - f));
    if (scaleW != 0x1000) {
        inv2 = (inv2 * scaleW) / 0x1000;
    }
    mtx->_11 = FX_Mul32x64c(0x2000, inv2);
    inv3 = FX_GetDivResultFx64c();
    if (scaleW != 0x1000) {
        inv3 = (inv3 * scaleW) / 0x1000;
    }
    mtx->_22 = FX_Mul32x64c(0x2000, inv3);
    mtx->_30 = FX_Mul32x64c(-(r + l), inv1);
    mtx->_31 = FX_Mul32x64c(-(t + b), inv2);
    mtx->_32 = FX_Mul32x64c(f + n, inv3);
}
