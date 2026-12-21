// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/gx/g3_util.c, changed to DQV's SDK (no perspective
// function; the ortho and camera matrices made by the MTX functions)
#include "gx_internal.h"

#define REG_MTX_MODE       REG_GFX_PORT(0x04000440)
#define REG_MTX_LOAD_4x4   REG_GFX_PORT(0x04000458)
#define REG_MTX_LOAD_4x3   REG_GFX_PORT(0x0400045c)
#define REG_MTX_MULT_3x3   REG_GFX_PORT(0x04000468)
#define REG_DIV_NUMER_V    (*(u64 *)0x04000290)
#define REG_DIV_DENOM_V    (*(u64 *)0x04000298)

typedef struct {
    s32 x, y, z;
} UnkVec32;

typedef struct {
    s32 _00, _01, _02, _03;
    s32 _10, _11, _12, _13;
    s32 _20, _21, _22, _23;
    s32 _30, _31, _32, _33;
} UnkMtx44;

typedef struct {
    s32 _00, _01, _02;
    s32 _10, _11, _12;
    s32 _20, _21, _22;
    s32 _30, _31, _32;
} UnkMtx43;

s32 FX_Divide(s32 numer, s32 denom);
s64 FX_GetDivResultFx64c(void);
s32 FX_GetDivResult(void);
void FX_InvAsync(s32 denom);
s32 func_02062fcc(const UnkVec32 *a, const UnkVec32 *b);
void func_02063008(const UnkVec32 *a, const UnkVec32 *b, UnkVec32 *dest);
void func_020630ec(const UnkVec32 *src, UnkVec32 *dest);

static inline void UnkDivAsyncFx(s32 numer, s32 denom) {
    REG_DIV_NUMER_V = (s64)numer << 32;
    REG_DIV_DENOM_V = (u32)denom;
}

static inline s32 UnkMulFx(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 UnkMul32x64c(s32 v32, s64 v64c) {
    s64 tmp = v64c * v32 + 0x80000000LL;
    return (s32)(tmp >> 32);
}

void MTX_OrthoW(s32 t, s32 b, s32 l, s32 r, s32 n, s32 f, s32 scaleW, UnkMtx44 *mtx);
void MTX_LookAt(const UnkVec32 *camPos, const UnkVec32 *camUp, const UnkVec32 *target, UnkMtx43 *mtx);
void G3_LoadMtx44(const UnkMtx44 *mtx);  // G3_LoadMtx44
void G3_LoadMtx43(const UnkMtx43 *mtx);  // G3_LoadMtx43

/* Orthographic projection matrix, sent to the geometry engine and/or stored (DQV: made by MTX_OrthoW) */
void G3i_OrthoW_(s32 t, s32 b, s32 l, s32 r, s32 n, s32 f, s32 scaleW, BOOL draw, UnkMtx44 *mtx) {
    UnkMtx44 tmp;

    if (mtx == NULL) {
        mtx = &tmp;
    }
    MTX_OrthoW(t, b, l, r, n, f, scaleW, mtx);
    if (draw) {
        REG_MTX_MODE = 0;
        G3_LoadMtx44(mtx);
    }
}

/* Camera matrix, sent to the geometry engine and/or stored (DQV: made by MTX_LookAt) */
void G3i_LookAt_(const UnkVec32 *camPos, const UnkVec32 *camUp, const UnkVec32 *target, BOOL draw, UnkMtx43 *mtx) {
    UnkMtx43 tmp;

    if (mtx == NULL) {
        mtx = &tmp;
    }
    MTX_LookAt(camPos, camUp, target, mtx);
    if (draw) {
        REG_MTX_MODE = 2;
        G3_LoadMtx43(mtx);
    }
}

/* Multiply the current matrix by a rotation around X */
void G3_RotX(s32 s, s32 c) {
    REG_MTX_MULT_3x3 = 0x1000;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = c;
    REG_MTX_MULT_3x3 = s;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = -s;
    REG_MTX_MULT_3x3 = c;
}

/* Multiply the current matrix by a rotation around Y */
void G3_RotY(s32 s, s32 c) {
    REG_MTX_MULT_3x3 = c;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = -s;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0x1000;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = s;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = c;
}

/* Multiply the current matrix by a rotation around Z */
void G3_RotZ(s32 s, s32 c) {
    REG_MTX_MULT_3x3 = c;
    REG_MTX_MULT_3x3 = s;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = -s;
    REG_MTX_MULT_3x3 = c;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0;
    REG_MTX_MULT_3x3 = 0x1000;
}
