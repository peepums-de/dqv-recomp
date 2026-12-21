// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_anm_texsrt.c, compiled as Thumb as in DQV
#define data_020c3dcc data_0209c518
#include "g3d_anm.h"
#pragma thumb on

/* texture SRT animation (nsbta) */
typedef struct {
    u32 scaleSInfo;                 /* 0x00 */
    u32 scaleSData;                 /* 0x04 */
    u32 scaleTInfo;                 /* 0x08 */
    u32 scaleTData;                 /* 0x0C */
    u32 rotInfo;                    /* 0x10 */
    u32 rotData;                    /* 0x14 */
    u32 transSInfo;                 /* 0x18 */
    u32 transSData;                 /* 0x1C */
    u32 transTInfo;                 /* 0x20 */
    u32 transTData;                 /* 0x24 */
} UnkTexSRTAnmData;

typedef struct {
    fx16 sin;
    fx16 cos;
} UnkRotData;

extern UnkAnmFunc data_020c3dcc;

/* scale/translation value of a texture SRT track */
fx32 func_02070324(const u8* anm, u32 info, u32 data, u32 frame)
{
    const u8* p;
    u32 last;
    u32 idx;
    u32 idxSub;

    if (info & 0x20000000) {
        return (fx32)data;
    }

    p = anm + data;
    if (!(info & 0xc0000000)) {
        idx = frame;
        goto noninterp;
    }
    last = (u16)info;
    if (info & 0x40000000) {
        if (frame & 1) {
            if (frame > last) {
                idx = (last >> 1) + 1;
                goto noninterp;
            }
            idx = frame >> 1;
            goto interp;
        }
        idx = frame >> 1;
        goto noninterp;
    }

    idxSub = frame & 3;
    if (idxSub != 0) {
        if (frame > last) {
            idx = (last >> 2) + idxSub;
            goto noninterp;
        }
        if (frame & 1) {
            fx32 v, vSub;

            if (frame & 2) {
                idx = frame >> 2;
                frame = idx + 1;
            } else {
                frame = frame >> 2;
                idx = frame + 1;
            }
            if (info & 0x10000000) {
                v = ((const fx16*)p)[frame];
                vSub = ((const fx16*)p)[idx];
            } else {
                v = ((const fx32*)p)[frame];
                vSub = ((const fx32*)p)[idx];
            }
            return (v + v + v + vSub) >> 2;
        }
        idx = frame >> 2;
        goto interp;
    }
    idx = frame >> 2;

noninterp:
    if (info & 0x10000000) {
        return ((const fx16*)p)[idx];
    } else {
        return ((const fx32*)p)[idx];
    }

interp:
    {
        fx32 v0, v1;
        if (info & 0x10000000) {
            v0 = ((const fx16*)p)[idx];
            v1 = ((const fx16*)p + idx)[1];
        } else {
            v0 = ((const fx32*)p)[idx];
            v1 = ((const fx32*)p + idx)[1];
        }
        return (v0 + v1) >> 1;
    }
}

/* rotation value (cos << 16 | sin) of a texture SRT track */
u32 func_02070424(const u8* pData, u32 info, u32 data, u32 frame)
{
    const UnkRotData* p;
    u32 last;
    u32 idx;
    u32 idxSub;

    if (info & 0x20000000) {
        return data;
    }

    pData += data;
    p = (const UnkRotData*)pData;
    if (info & 0xc0000000) {
        last = (u16)info;
        if (info & 0x40000000) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                } else {
                    idx = frame >> 1;
                    goto interp;
                }
            } else {
                frame >>= 1;
            }
        } else {
            idxSub = frame & 3;
            if (idxSub != 0) {
                if (frame > last) {
                    frame = (last >> 2) + idxSub;
                } else if (frame & 1) {
                    if (frame & 2) {
                        idxSub = frame >> 2;
                        idx = idxSub + 1;
                    } else {
                        idx = frame >> 2;
                        idxSub = idx + 1;
                    }
                    {
                        fx32 s = p[idx].sin;
                        fx32 c = (p + idx)->cos;
                        s = s * 3 + p[idxSub].sin;
                        c = (c * 3 + (p + idxSub)->cos) >> 2;
                        return (u16)(s >> 2) | (c << 16);
                    }
                } else {
                    idx = frame >> 2;
                    goto interp;
                }
            } else {
                frame >>= 2;
            }
        }
    }
    return ((const u32*)pData)[frame];

interp:
    {
        const UnkRotData* q = p + idx;
        return (u16)((q->sin + q[1].sin) >> 1) | (((q->cos + q[1].cos) >> 1) << 16);
    }
}

void func_02070530(const UnkResAnm* anm, u32 dataIdx, u32 frame, UnkMatAnmResult* result)
{
    const UnkTexSRTAnmData* data = UnkGetResDataByIdxSafe_(&anm->dict, dataIdx);
    u32 flag = result->flag;
    fx32 s, t;
    u32 rot;

    s = func_02070324((const u8*)anm, data->transSInfo, data->transSData, frame);
    t = func_02070324((const u8*)anm, data->transTInfo, data->transTData, frame);
    if (s == 0 && t == 0) {
        flag |= 4;
    } else {
        flag &= ~4;
        result->transS = s;
        result->transT = t;
    }

    rot = func_02070424((const u8*)anm, data->rotInfo, data->rotData, frame);
    if (rot == 0x10000000) {
        flag |= 2;
    } else {
        result->sinR = (fx16)rot;
        result->cosR = (fx16)(rot >> 16);
        flag &= ~2;
    }

    s = func_02070324((const u8*)anm, data->scaleSInfo, data->scaleSData, frame);
    t = func_02070324((const u8*)anm, data->scaleTInfo, data->scaleTData, frame);
    if (s == 0x1000 && t == 0x1000) {
        flag |= 1;
    } else {
        flag &= ~1;
        result->scaleS = s;
        result->scaleT = t;
    }

    result->flag = flag;
}

void func_02070614(UnkAnmObj* obj, const UnkResAnm* anm, const UnkResMdl* mdl)
{
    u32 i;
    const UnkResMat* mat = (mdl != NULL && mdl->ofsMat != 0) ? (const UnkResMat*)((const u8*)mdl + mdl->ofsMat) : NULL;

    obj->funcAnm = data_020c3dcc;
    obj->numMapData = mdl->info.numMat;
    MI_CpuFillU16(0, obj->mapData, obj->numMapData * sizeof(u16));

    for (i = 0; i < anm->dict.numEntry; i++) {
        const UnkResName* name = UnkGetResNameByIdxSafe_(&anm->dict, i);
        int idx = (mat != NULL) ? func_0206e7a0(&mat->dict, name) : -1;
        if (idx >= 0) {
            obj->mapData[idx] = (u16)(i | 0x100);
        }
    }
}

void func_020706ac(UnkMatAnmResult* result, const UnkAnmObj* obj, u32 dataIdx)
{
    func_02070530(obj->resAnm, (u16)dataIdx, obj->frame >> 12, result);
    result->prmTexImage = (result->prmTexImage & ~0xc0000000) | 0x40000000;
    result->flag |= 8;
}
#pragma thumb reset
