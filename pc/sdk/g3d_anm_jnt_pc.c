// PC build: portable C for the functions of
// libs/NitroSystem/src/g3d/g3d_anm_jnt.c whose DQV body is ARM (Thumb)
// assembly (docs/PC.md): the joint animation (nsbca) calculator and its
// interpolating translation/scale readers. Same names and signatures; the
// asm there is the reference.
#include "../../libs/NitroSystem/src/g3d/g3d_internal.h"

// Joint animation resource (as in g3d_anm_jnt.c)
typedef struct UnkResJntAnm {
    u8 anmHeader[4]; // 0x00
    u16 numFrame;    // 0x04
    u16 numNode;     // 0x06
    u32 flag;        // 0x08
    u32 ofsRot3;     // 0x0C
    u32 ofsRot9;     // 0x10
    u16 ofsTag[1];   // 0x14
} UnkResJntAnm;

typedef struct UnkScale32 {
    fx32 s;
    fx32 inv;
} UnkScale32;

typedef struct UnkScale16 {
    fx16 s;
    fx16 inv;
} UnkScale16;

/* frame data flags (the first word of a value's data) */
#define JNT_DATA_STEP_MASK  0xc0000000  /* frames stored every 2 or 4 frames */
#define JNT_DATA_STEP_2     0x40000000
#define JNT_DATA_FX16       0x20000000  /* values are fx16 (else fx32) */
#define JNT_DATA_LAST_MASK  0x1fff0000  /* last frame stored at the step rate */

void func_0206eab0(NNSG3dJntAnmResult* r);
void func_0206eb18(NNSG3dJntAnmResult* r);
void func_0206eb7c(NNSG3dJntAnmResult* r);
void func_0206f080(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f1e0(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f33c(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f530(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f6c4(MtxFx33* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206facc(MtxFx33* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
BOOL func_0206fe00(MtxFx33* out, const void* rot3, const void* rot9, u32 info);

/* One translation component: animated (interpolated or not) or a constant. Returns the next data word. */
static const u32* GetTrans(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res, u32 flag, u32 constBit,
                           BOOL interp)
{
    if (!(flag & constBit)) {
        if (interp) {
            func_0206f1e0(out, frame, p, res);
        } else {
            func_0206f080(out, frame, p, res);
        }
        return p + 2;
    }
    *out = (fx32)*p;
    return p + 1;
}

/* One scale component (scale, inverse scale): animated or a constant pair. */
static void GetScale(fx32* s, fx32* inv, fx32 frame, const u32* p, const UnkResJntAnm* res, u32 flag, u32 constBit,
                     BOOL interp)
{
    if (!(flag & constBit)) {
        fx32 tmp[2];

        if (interp) {
            func_0206f530(tmp, frame, p, res);
        } else {
            func_0206f33c(tmp, frame, p, res);
        }
        *s = tmp[0];
        *inv = tmp[1];
    } else {
        *s = (fx32)p[0];
        *inv = (fx32)p[1];
    }
}

// Calculates the joint animation result of a node
void func_0206eccc(const UnkResJntAnm* res, u32 idx, fx32 frame, NNSG3dJntAnmResult* r)
{
    const u32* tag = (const u32*)((const u8*)res + res->ofsTag[idx]);
    u32 flag = *tag;
    struct {
        VecFx32 s;
        VecFx32 inv;
    } scale;

    if (flag & 1) {
        /* no animation for this node; the scale callback still runs (with whatever is in scale, as on the DS) */
        r->flag = 7;
    } else {
        const u32* p = tag + 1;
        BOOL interp = ((frame & 0xfff) && (res->flag & 1)) ? TRUE : FALSE;

        r->flag = 0;

        if (!(flag & 6)) {
            p = GetTrans(&r->trans.x, frame, p, res, flag, 0x08, interp);
            p = GetTrans(&r->trans.y, frame, p, res, flag, 0x10, interp);
            p = GetTrans(&r->trans.z, frame, p, res, flag, 0x20, interp);
        } else if (flag & 2) {
            r->flag |= 4;
        } else {
            func_0206eab0(r);
        }

        if (!(flag & 0xc0)) {
            if (!(flag & 0x100)) {
                if (interp) {
                    func_0206facc(&r->rot, frame, p, res);
                } else {
                    func_0206f6c4(&r->rot, frame, p, res);
                }
                p += 2;
            } else {
                if (func_0206fe00(&r->rot, (const u8*)res + res->ofsRot3, (const u8*)res + res->ofsRot9, *p)) {
                    /* row 2 = row 0 x row 1 (32-bit products, as the asm) */
                    MtxFx33* m = &r->rot;
                    fx32 x = (m->_01 * m->_12 - m->_02 * m->_11) >> 12;
                    fx32 y = (m->_02 * m->_10 - m->_00 * m->_12) >> 12;
                    fx32 z = (m->_00 * m->_11 - m->_01 * m->_10) >> 12;

                    m->_20 = x;
                    m->_21 = y;
                    m->_22 = z;
                }
                p++;
            }
        } else if (flag & 0x40) {
            r->flag |= 2;
        } else {
            func_0206eb7c(r);
        }

        if (!(flag & 0x600)) {
            GetScale(&scale.s.x, &scale.inv.x, frame, p, res, flag, 0x800, interp);
            GetScale(&scale.s.y, &scale.inv.y, frame, p + 2, res, flag, 0x1000, interp);
            GetScale(&scale.s.z, &scale.inv.z, frame, p + 4, res, flag, 0x2000, interp);
        } else if (flag & 0x200) {
            r->flag |= 1;
        } else {
            func_0206eb18(r);
            return;
        }
    }

    NNS_G3dRS->funcJntScale(r, &scale, NNS_G3dRS->c, (r->flag & 1) ? 4 : 0);
}

// Gets a translation value of a frame (interpolated)
void func_0206f1e0(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    const void* data = (const u8*)res + p[1];
    u32 info = p[0];
    u32 f = (u32)(frame >> 12);
    fx32 frac;
    fx32 mul;
    int shift;
    fx32 v0;
    fx32 v1;

    if (frame >> 12 == res->numFrame - 1) {
        /* last frame */
        if (info & JNT_DATA_STEP_MASK) {
            if (info & JNT_DATA_STEP_2) {
                f = (f >> 1) + (f & 1);
            } else {
                f = (f >> 2) + (f & 3);
            }
        }

        if (res->flag & 2) {
            /* looping: interpolate toward frame 0 */
            frac = frame & 0xfff;
            if (info & JNT_DATA_FX16) {
                v0 = ((const fx16*)data)[f];
                v1 = ((const fx16*)data)[0];
            } else {
                v0 = ((const fx32*)data)[f];
                v1 = ((const fx32*)data)[0];
            }
            *out = v0 + (((v1 - v0) * frac) >> 12);
        } else if (info & JNT_DATA_FX16) {
            *out = ((const fx16*)data)[f];
        } else {
            *out = ((const fx32*)data)[f];
        }
        return;
    }

    frac = frame & 0xfff;
    mul = 1;
    shift = 0;
    if (info & JNT_DATA_STEP_MASK) {
        u32 lastInterp = (info & JNT_DATA_LAST_MASK) >> 16;

        if (info & JNT_DATA_STEP_2) {
            if (f >= lastInterp) {
                f = lastInterp >> 1;
            } else {
                f >>= 1;
                frac = frame & 0x1fff;
                mul = 2;
                shift = 1;
            }
        } else {
            if (f >= lastInterp) {
                f = (f >> 2) + (f & 3);
            } else {
                f >>= 2;
                frac = frame & 0x3fff;
                mul = 4;
                shift = 2;
            }
        }
    }

    if (info & JNT_DATA_FX16) {
        v0 = ((const fx16*)data)[f];
        v1 = ((const fx16*)data)[f + 1];
    } else {
        v0 = ((const fx32*)data)[f];
        v1 = ((const fx32*)data)[f + 1];
    }
    *out = (v0 * mul + (((v1 - v0) * frac) >> 12)) >> shift;
}

// Gets a scale value pair of a frame (no interpolation between frames)
void func_0206f33c(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    const void* data = (const u8*)res + p[1];
    u32 info = p[0];
    u32 f = (u32)(frame >> 12);
    u32 idx;

    if (info & JNT_DATA_STEP_MASK) {
        u32 lastInterp = (info & JNT_DATA_LAST_MASK) >> 16;

        if (info & JNT_DATA_STEP_2) {
            if (!(f & 1)) {
                f >>= 1;
                goto direct;
            }
            if (f > lastInterp) {
                f = (lastInterp >> 1) + 1;
                goto direct;
            }
            idx = f >> 1;
            goto half;
        } else {
            u32 rem = f & 3;

            if (rem == 0) {
                f >>= 2;
                goto direct;
            }
            if (f > lastInterp) {
                f = (lastInterp >> 2) + rem;
                goto direct;
            }
            if (!(f & 1)) {
                idx = f >> 2;
                goto half;
            }
            {
                /* a quarter between two stored frames: (3 * near + far) / 4 */
                u32 a;
                u32 b;

                if (f & 2) {
                    b = f >> 2;
                    a = b + 1;
                } else {
                    a = f >> 2;
                    b = a + 1;
                }
                if (info & JNT_DATA_FX16) {
                    const UnkScale16* d = (const UnkScale16*)data;

                    out[0] = (d[b].s + d[a].s * 3) >> 2;
                    out[1] = (d[b].inv + d[a].inv * 3) >> 2;
                } else {
                    const UnkScale32* d = (const UnkScale32*)data;

                    out[0] = (fx32)(((fx64)d[a].s * 3 + d[b].s) >> 2);
                    out[1] = (fx32)(((fx64)d[a].inv * 3 + d[b].inv) >> 2);
                }
                return;
            }
        }
    }

direct:
    if (info & JNT_DATA_FX16) {
        const UnkScale16* d = (const UnkScale16*)data;

        out[0] = d[f].s;
        out[1] = d[f].inv;
    } else {
        const UnkScale32* d = (const UnkScale32*)data;

        out[0] = d[f].s;
        out[1] = d[f].inv;
    }
    return;

half:
    /* halfway between two stored frames */
    if (info & JNT_DATA_FX16) {
        const UnkScale16* d = (const UnkScale16*)data;

        out[0] = (d[idx].s + d[idx + 1].s) >> 1;
        out[1] = (d[idx].inv + d[idx + 1].inv) >> 1;
    } else {
        const UnkScale32* d = (const UnkScale32*)data;

        out[0] = (d[idx].s + d[idx + 1].s) >> 1;
        out[1] = (d[idx].inv + d[idx + 1].inv) >> 1;
    }
}

// Gets a scale value pair of a frame (interpolated)
void func_0206f530(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    const void* data = (const u8*)res + p[1];
    u32 info = p[0];
    u32 f = (u32)(frame >> 12);
    u32 next;
    fx32 frac;
    fx32 mul;
    int shift;
    fx32 s0;
    fx32 inv0;
    fx32 s1;
    fx32 inv1;

    frac = frame & 0xfff;
    mul = 1;
    shift = 0;

    if (frame >> 12 == res->numFrame - 1) {
        /* last frame */
        if (info & JNT_DATA_STEP_MASK) {
            if (info & JNT_DATA_STEP_2) {
                f = (f >> 1) + (f & 1);
            } else {
                f = (f >> 2) + (f & 3);
            }
        }

        if (!(res->flag & 2)) {
            if (info & JNT_DATA_FX16) {
                const UnkScale16* d = (const UnkScale16*)data;

                out[0] = d[f].s;
                out[1] = d[f].inv;
            } else {
                const UnkScale32* d = (const UnkScale32*)data;

                out[0] = d[f].s;
                out[1] = d[f].inv;
            }
            return;
        }
        /* looping: interpolate toward frame 0 */
        next = 0;
    } else if (info & JNT_DATA_STEP_MASK) {
        u32 lastInterp = (info & JNT_DATA_LAST_MASK) >> 16;

        if (info & JNT_DATA_STEP_2) {
            if (f >= lastInterp) {
                f = lastInterp >> 1;
            } else {
                f >>= 1;
                frac = frame & 0x1fff;
                mul = 2;
                shift = 1;
            }
        } else {
            if (f >= lastInterp) {
                f = (f >> 2) + (f & 3);
            } else {
                f >>= 2;
                frac = frame & 0x3fff;
                mul = 4;
                shift = 2;
            }
        }
        next = f + 1;
    } else {
        next = f + 1;
    }

    if (info & JNT_DATA_FX16) {
        const UnkScale16* d = (const UnkScale16*)data;

        s0 = d[f].s;
        inv0 = d[f].inv;
        s1 = d[next].s;
        inv1 = d[next].inv;
    } else {
        const UnkScale32* d = (const UnkScale32*)data;

        s0 = d[f].s;
        inv0 = d[f].inv;
        s1 = d[next].s;
        inv1 = d[next].inv;
    }
    out[0] = (s0 * mul + (((s1 - s0) * frac) >> 12)) >> shift;
    out[1] = (inv0 * mul + (((inv1 - inv0) * frac) >> 12)) >> shift;
}
