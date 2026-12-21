// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_util.c, compiled as Thumb as in DQV
#include "g3d_internal.h"
#pragma thumb on

fx32 FX_Mul32x64c(fx32 v32, fx64 v64c);  /* DQV: a call, not inlined */

static inline fx32 Mul32x64c(fx32 v32, fx64 v64c) {
    return FX_Mul32x64c(v32, v64c);
}

// Initializes the 3D engine and the G3D global state
void func_0206dfa4(void) {
    func_02065088();
    func_0206ac78();
    *(vu32*)0x04000600 = (*(vu32*)0x04000600 & ~0xc0000000) | 0x80000000;
}

/* DQV's NitroSystem has NNS_G3dResDefaultSetup / NNS_G3dResDefaultRelease here (DQIV-DECOMP has
   neither): VRAM for a model or texture file's textures and palettes through the default
   allocators (gfd_default.c), with the model set bound or released. */
void* func_0206e8c0(void* res);                     /* NNS_G3dGetMdlSet */
void* func_0206e8d0(void* res);                     /* NNS_G3dGetTex */
u32 func_0206a600(const void* tex);                 /* NNS_G3dTexGetRequiredSize */
u32 func_0206a60c(const void* tex);                 /* NNS_G3dTex4x4GetRequiredSize */
u32 func_0206a71c(const void* tex);                 /* NNS_G3dPlttGetRequiredSize */
void func_0206a618(void* tex, u32 key, u32 key4x4); /* NNS_G3dTexSetTexKey */
void func_0206a728(void* tex, u32 key);             /* NNS_G3dPlttSetPlttKey */
void func_0206a62c(void* tex, BOOL exec);           /* NNS_G3dTexLoad */
void func_0206a730(void* tex, BOOL exec);           /* NNS_G3dPlttLoad */
BOOL func_0206abb4(void* mdlSet, void* tex);        /* NNS_G3dBindMdlSet */
void func_0206ac24(void* mdlSet);                   /* NNS_G3dReleaseMdlSet */
u32 func_0206a780(void* tex);                       /* NNS_G3dPlttReleasePlttKey */
void func_0206a6e4(void* tex, u32* key, u32* key4x4); /* NNS_G3dTexReleaseTexKey */
extern u32 (*data_020c403c)(u32 size, BOOL is4x4, u32 opt);  /* texture VRAM allocator */
extern int (*data_020c4040)(u32 key);                        /* texture VRAM free */
extern u32 (*data_020c4044)(u32 size, BOOL is4pltt, u32 opt); /* palette VRAM allocator */
extern int (*data_020c4048)(u32 key);                        /* palette VRAM free */

BOOL func_020827d0(void* res) {
    switch (*(u32*)res) {
    case 0x30585442: /* BTX0 */
    case 0x30444d42: /* BMD0 */
        {
            void* tex;
            u32 szTex, szTex4x4, szPltt;
            BOOL sucTex = TRUE;
            BOOL sucTex4x4 = TRUE;
            BOOL sucPltt = TRUE;
            u32 keyTex, keyTex4x4, keyPltt;

            tex = func_0206e8d0(res);
            if (tex != NULL) {
                szTex = func_0206a600(tex);
                szTex4x4 = func_0206a60c(tex);
                szPltt = func_0206a71c(tex);

                if (szTex > 0) {
                    keyTex = data_020c403c(szTex, FALSE, 0);
                    if (keyTex == 0) {
                        sucTex = FALSE;
                    }
                } else {
                    keyTex = 0;
                }
                if (szTex4x4 > 0) {
                    keyTex4x4 = data_020c403c(szTex4x4, TRUE, 0);
                    if (keyTex4x4 == 0) {
                        sucTex4x4 = FALSE;
                    }
                } else {
                    keyTex4x4 = 0;
                }
                if (szPltt > 0) {
                    keyPltt = data_020c4044(szPltt, ((u16*)tex)[0x20 / 2] & 0x8000, 0);
                    if (keyPltt == 0) {
                        sucPltt = FALSE;
                    }
                } else {
                    keyPltt = 0;
                }

                if (!sucTex || !sucTex4x4 || !sucPltt) {
                    if (sucPltt) {
                        data_020c4048(keyPltt);
                    }
                    if (sucTex4x4) {
                        data_020c4040(keyTex4x4);
                    }
                    if (sucTex) {
                        data_020c4040(keyTex);
                    }
                    return FALSE;
                }
                func_0206a618(tex, keyTex, keyTex4x4);
                func_0206a728(tex, keyPltt);
                func_0206a62c(tex, TRUE);
                func_0206a730(tex, TRUE);
            }

            if (*(u32*)res == 0x30444d42) {
                void* mdlSet = func_0206e8c0(res);
                if (tex != NULL) {
                    func_0206abb4(mdlSet, tex);
                }
            }
        }
        return TRUE;
    case 0x30414342: /* BCA0 */
    case 0x30415642: /* BVA0 */
    case 0x30414d42: /* BMA0 */
    case 0x30505442: /* BTP0 */
    case 0x30415442: /* BTA0 */
        return TRUE;
    default:
        return FALSE;
    }
}

void func_0208294c(void* res) {
    switch (*(u32*)res) {
    case 0x30444d42: /* BMD0 */
        {
            void* mdlSet = func_0206e8c0(res);
            if (func_0206e8d0(res) != NULL) {
                func_0206ac24(mdlSet);
            }
        }
        /* fall through */
    case 0x30585442: /* BTX0 */
        {
            void* tex;
            u32 keyPltt;
            u32 keyTex, keyTex4x4;

            tex = func_0206e8d0(res);
            if (tex != NULL) {
                keyPltt = func_0206a780(tex);
                func_0206a6e4(tex, &keyTex, &keyTex4x4);
                if (keyPltt > 0) {
                    data_020c4048(keyPltt);
                }
                if (keyTex4x4 > 0) {
                    data_020c4040(keyTex4x4);
                }
                if (keyTex > 0) {
                    data_020c4040(keyTex);
                }
            }
        }
        return;
    case 0x30414342: /* BCA0 */
    case 0x30415642: /* BVA0 */
    case 0x30414d42: /* BMA0 */
    case 0x30505442: /* BTP0 */
    case 0x30415442: /* BTA0 */
        return;
    default:
        return;
    }
}

// Converts a world position to a screen position, returns -1 when outside of the view volume
int func_0206dfcc(const VecFx32* world, int* px, int* py) {
    int ret;
    int x1;
    int dx;
    int y1;
    fx32 w;
    fx32 x;
    const MtxFx44* proj;
    VecFx32 vec;
    int dy;
    int x2;
    fx64 inv;
    int y2;
    fx32 y;

    proj = &data_0210cf28.projMtx;
    func_020626a0(world, &data_0210cf28.cameraMtx, &vec);
    {
        fx64 tw = (fx64)vec.x * proj->_03 + (fx64)vec.y * proj->_13 + (fx64)vec.z * proj->_23;
        w = (fx32)(tw >> 12) + proj->_33;
    }
    FX_InvAsync(w);
    {
        fx64 tx = (fx64)vec.x * proj->_00 + (fx64)vec.y * proj->_10 + (fx64)vec.z * proj->_20;
        fx64 ty = (fx64)vec.x * proj->_01 + (fx64)vec.y * proj->_11 + (fx64)vec.z * proj->_21;
        x = (fx32)(tx >> 12) + proj->_30;
        y = (fx32)(ty >> 12) + proj->_31;
    }
    inv = FX_GetDivResultFx64c();
    x = (Mul32x64c(x, inv) + FX32_ONE) / 2;
    y = (Mul32x64c(y, inv) + FX32_ONE) / 2;

    if (x < 0 || y < 0 || x > FX32_ONE || y > FX32_ONE) {
        ret = -1;
    } else {
        ret = 0;
    }

    func_0206b294(&x1, &y1, &x2, &y2);
    dx = x2 - x1;
    dy = y2 - y1;
    *px = x1 + ((x * dx + 0x800) >> 12);
    *py = 191 - y1 - ((y * dy + 0x800) >> 12);
    return ret;
}

// Converts a screen position to a line in world space
int func_0206e154(int px, int py, VecFx32* pNear, VecFx32* pFar) {
    int x1;
    int ret;
    fx32 t;
    fx32 y;
    int h;
    fx32 fw;
    int y1;
    const MtxFx44* m;
    int x2;
    fx32 x;
    fx64 inv;
    fx32 nx;
    fx32 fx;
    fx32 fy;
    fx32 fz;
    fx32 ny;
    fx32 nz;
    int y2;

    func_0206b294(&x1, &y1, &x2, &y2);
    h = y2 - y1;
    x = FX_Divide((px - x1) << 12, (x2 - x1) << 12);
    y = FX_Divide((py + y1 - 191) << 12, -h << 12);

    if (x < 0 || y < 0 || x > FX32_ONE || y > FX32_ONE) {
        ret = -1;
    } else {
        ret = 0;
    }

    x = (x - 0x800) * 2;
    y = (y - 0x800) * 2;

    m = func_0206b22c();
    t = (fx32)(((fx64)x * m->_03 + (fx64)y * m->_13) >> 12) + m->_33;
    FX_InvAsync(t - m->_23);
    nx = (fx32)(((fx64)x * m->_00 + (fx64)y * m->_10) >> 12) + m->_30;
    ny = (fx32)(((fx64)x * m->_01 + (fx64)y * m->_11) >> 12) + m->_31;
    nz = (fx32)(((fx64)x * m->_02 + (fx64)y * m->_12) >> 12) + m->_32;

    if (pFar) {
        fx = nx + m->_20;
        fy = ny + m->_21;
        fz = nz + m->_22;
        fw = t + m->_23;
    }
    nx -= m->_20;
    ny -= m->_21;
    nz -= m->_22;

    inv = FX_GetDivResultFx64c();
    if (pFar) {
        FX_InvAsync(fw);
    }
    pNear->x = Mul32x64c(nx, inv);
    pNear->y = Mul32x64c(ny, inv);
    pNear->z = Mul32x64c(nz, inv);

    if (pFar) {
        inv = FX_GetDivResultFx64c();
        pFar->x = Mul32x64c(fx, inv);
        pFar->y = Mul32x64c(fy, inv);
        pFar->z = Mul32x64c(fz, inv);
    }
    return ret;
}

void* func_0206e3d8(void* allocator) {
    return func_02068a1c(allocator, sizeof(NNSG3dRenderObj));
}

void func_0206e3e8(void* allocator, NNSG3dRenderObj* obj) {
    func_02068a30(allocator, obj);
}

void* func_0206e3f4(void* allocator, const void* anm, const NNSG3dResMdl* mdl) {
    return func_02068a1c(allocator, func_0206a26c(anm, mdl));
}

void func_0206e418(void* allocator, NNSG3dAnmObj* obj) {
    func_02068a30(allocator, obj);
}
#pragma thumb reset
