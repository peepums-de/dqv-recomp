// PC build: portable C for the functions of
// libs/NitroSystem/src/g3d/g3d_anm_jnt_rot.c whose DQV body is ARM (Thumb)
// assembly (docs/PC.md): the rotation readers of the joint animation (nsbca).
// Same names and signatures; the asm there is the reference.
//
// DQV differs from the published NitroSystem here: when a single stored
// rotation is used as is (no blending of two frames) and it was a full
// matrix (func_0206fe00 returned FALSE), row 2 is normalized too.
#include "../../libs/NitroSystem/src/g3d/g3d_anm.h"

typedef struct {
    u32 info;                       /* 0x00 */
    u32 offset;                     /* 0x04 */
} UnkJntAnmRInfo;

typedef struct {
    u8 category0;                   /* 0x00 */
    u8 revision;                    /* 0x01 */
    u16 category1;                  /* 0x02 */
    u16 numFrame;                   /* 0x04 */
    u16 numNode;                    /* 0x06 */
    u32 flag;                       /* 0x08 */
    u32 ofsRot3;                    /* 0x0C */
    u32 ofsRot5;                    /* 0x10 */
} UnkResJntAnm;

/* frame data flags (rinfo->info) */
#define JNT_DATA_STEP_MASK  0xc0000000  /* frames stored every 2 or 4 frames */
#define JNT_DATA_STEP_2     0x40000000
#define JNT_DATA_LAST_MASK  0x1fff0000  /* last frame stored at the step rate */

/* for each pivot index the 4 other matrix elements (g3d_anm_jnt.c) */
extern const u8 data_020ba604[][4];

BOOL func_0206fe00(UnkMtxFx33* rot, const fx16* pivotData, const fx16* rot5Data, u32 info);

static inline UnkVecFx32* Row(UnkMtxFx33* m, int i)
{
    return (UnkVecFx32*)&m->m[i][0];
}

static inline void NormalizeRow(UnkMtxFx33* m, int i)
{
    func_020630ec(Row(m, i), Row(m, i));
}

/* row 2 = row 0 x row 1 (32-bit products, as the asm) */
static void CalcRow2(UnkMtxFx33* m)
{
    fx32 x = (m->m[0][1] * m->m[1][2] - m->m[0][2] * m->m[1][1]) >> 12;
    fx32 y = (m->m[0][2] * m->m[1][0] - m->m[0][0] * m->m[1][2]) >> 12;
    fx32 z = (m->m[0][0] * m->m[1][1] - m->m[0][1] * m->m[1][0]) >> 12;

    m->m[2][0] = x;
    m->m[2][1] = y;
    m->m[2][2] = z;
}

/* Decodes the rotation stored for one frame into rot; returns TRUE when row 2 still has to be computed. */
static BOOL DecodeRot(UnkMtxFx33* rot, const UnkResJntAnm* anm, const u16* data, u32 idx)
{
    return func_0206fe00(rot, (const fx16*)((const u8*)anm + anm->ofsRot3),
                         (const fx16*)((const u8*)anm + anm->ofsRot5), data[idx]);
}

/* One stored rotation used as it is. */
static void SingleRot(UnkMtxFx33* rot, const UnkResJntAnm* anm, const u16* data, u32 idx)
{
    if (DecodeRot(rot, anm, data, idx)) {
        CalcRow2(rot);
    } else {
        NormalizeRow(rot, 2);
    }
}

/* rot = rot * wRot + other (rows 0 and 1, or row 2), each row normalized afterwards. */
static void BlendRows(UnkMtxFx33* rot, const UnkMtxFx33* other, fx32 wRot, int row0, int row1)
{
    int i;
    int j;

    for (i = row0; i <= row1; i++) {
        for (j = 0; j < 3; j++) {
            rot->m[i][j] = rot->m[i][j] * wRot + other->m[i][j];
        }
    }
    for (i = row0; i <= row1; i++) {
        NormalizeRow(rot, i);
    }
}

/* Sum of two stored rotations, rot weighted wRot: rows normalized (the sum is not divided). */
static void BlendRot(UnkMtxFx33* rot, const UnkResJntAnm* anm, const u16* data, u32 idxRot, u32 idxOther, fx32 wRot)
{
    UnkMtxFx33 other;
    BOOL calcRow2 = FALSE;

    calcRow2 |= DecodeRot(rot, anm, data, idxRot);
    calcRow2 |= DecodeRot(&other, anm, data, idxOther);

    BlendRows(rot, &other, wRot, 0, 1);
    if (!calcRow2) {
        BlendRows(rot, &other, wRot, 2, 2);
    } else {
        CalcRow2(rot);
    }
}

/* rotation of a joint at a given frame (no interpolation between stored frames) */
void func_0206f6c4(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    u32 info = rinfo->info;
    u32 f = (u32)(frame >> 12);
    const u16* data = (const u16*)((const u8*)anm + rinfo->offset);

    if (info & JNT_DATA_STEP_MASK) {
        u32 last = (info & JNT_DATA_LAST_MASK) >> 16;

        if (info & JNT_DATA_STEP_2) {
            if (!(f & 1)) {
                SingleRot(rot, anm, data, f >> 1);
            } else if (f > last) {
                SingleRot(rot, anm, data, (last >> 1) + 1);
            } else {
                /* halfway between two stored frames */
                BlendRot(rot, anm, data, f >> 1, (f >> 1) + 1, 1);
            }
        } else {
            u32 rem = f & 3;

            if (rem == 0) {
                SingleRot(rot, anm, data, f >> 2);
            } else if (f > last) {
                SingleRot(rot, anm, data, (last >> 2) + rem);
            } else if (!(f & 1)) {
                /* halfway between two stored frames */
                BlendRot(rot, anm, data, f >> 2, (f >> 2) + 1, 1);
            } else if (f & 2) {
                /* three quarters: the next stored frame weighs 3 */
                BlendRot(rot, anm, data, (f >> 2) + 1, f >> 2, 3);
            } else {
                /* one quarter: this stored frame weighs 3 */
                BlendRot(rot, anm, data, f >> 2, (f >> 2) + 1, 3);
            }
        }
        return;
    }

    SingleRot(rot, anm, data, f);
}

/* rotation of a joint at a given frame (with interpolation) */
void func_0206facc(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    u32 info = rinfo->info;
    u32 f = (u32)(frame >> 12);
    const u16* data = (const u16*)((const u8*)anm + rinfo->offset);
    u32 next;
    fx32 t = frame & 0xfff;
    fx32 w = 1;
    BOOL calcRow2;
    UnkMtxFx33 m0;
    UnkMtxFx33 m1;
    int i;
    int j;

    if (frame >> 12 == anm->numFrame - 1) {
        /* last frame */
        if (info & JNT_DATA_STEP_MASK) {
            if (info & JNT_DATA_STEP_2) {
                f = (f >> 1) + (f & 1);
            } else {
                f = (f >> 2) + (f & 3);
            }
        }
        if (!(anm->flag & 2)) {
            SingleRot(rot, anm, data, f);
            return;
        }
        /* looping: interpolate toward frame 0 */
        next = 0;
    } else if (info & JNT_DATA_STEP_MASK) {
        u32 last = (info & JNT_DATA_LAST_MASK) >> 16;

        if (info & JNT_DATA_STEP_2) {
            if (f >= last) {
                f = last >> 1;
            } else {
                f >>= 1;
                t = frame & 0x1fff;
                w = 2;
            }
        } else {
            if (f >= last) {
                f = (f >> 2) + (f & 3);
            } else {
                f >>= 2;
                t = frame & 0x3fff;
                w = 4;
            }
        }
        next = f + 1;
    } else {
        next = f + 1;
    }

    calcRow2 = FALSE;
    calcRow2 |= DecodeRot(&m0, anm, data, f);
    calcRow2 |= DecodeRot(&m1, anm, data, next);

    /* m0 * w + (m1 - m0) * t: the rows are normalized, so the scale w does not matter */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            rot->m[i][j] = m0.m[i][j] * w + (((m1.m[i][j] - m0.m[i][j]) * t) >> 12);
        }
    }
    NormalizeRow(rot, 0);
    NormalizeRow(rot, 1);

    if (!calcRow2) {
        for (j = 0; j < 3; j++) {
            rot->m[2][j] = m0.m[2][j] * w + (((m1.m[2][j] - m0.m[2][j]) * t) >> 12);
        }
        NormalizeRow(rot, 2);
    } else {
        CalcRow2(rot);
    }
}

/* decodes one compressed rotation matrix; returns TRUE when row 2 still has to be computed */
BOOL func_0206fe00(UnkMtxFx33* rot, const fx16* pivotData, const fx16* rot5Data, u32 info)
{
    if (info & 0x8000) {
        /* pivot-compressed: one element is +-1, four are +-A / +-B, the rest 0 */
        fx32* m = &rot->m[0][0];
        const fx16* data = pivotData + (info & 0x7fff) * 3;
        u32 idxPivot = data[0] & 0xf;
        fx32 A = data[1];
        fx32 B = data[2];
        int i;

        for (i = 0; i < 9; i++) {
            m[i] = 0;
        }
        m[idxPivot] = (data[0] & 0x10) ? -0x1000 : 0x1000;
        m[data_020ba604[idxPivot][0]] = A;
        m[data_020ba604[idxPivot][1]] = B;
        m[data_020ba604[idxPivot][2]] = (data[0] & 0x20) ? -B : B;
        m[data_020ba604[idxPivot][3]] = (data[0] & 0x40) ? -A : A;
        return FALSE;
    } else {
        /* rows 0 and 1 in 5 halfwords: 13-bit elements, the low 3 bits of
           each halfword together form the 6th element (_12) */
        const fx16* data = rot5Data + (info & 0x7fff) * 5;
        u32 low;

        rot->m[1][1] = data[4] >> 3;
        rot->m[0][0] = data[0] >> 3;
        rot->m[0][1] = data[1] >> 3;
        rot->m[0][2] = data[2] >> 3;
        rot->m[1][0] = data[3] >> 3;

        low = (u32)(data[4] & 7);
        low = (low << 3) | (u32)(data[0] & 7);
        low = (low << 3) | (u32)(data[1] & 7);
        low = (low << 3) | (u32)(data[2] & 7);
        low = (low << 3) | (u32)(data[3] & 7);
        rot->m[1][2] = (fx32)(low << 19) >> 19;   /* sign-extended from 13 bits */
        return TRUE;
    }
}
