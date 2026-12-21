// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_anm_jnt_rot.c, compiled as Thumb as in DQV
#define data_0210d18c NNS_G3dRS
#define data_0210d190 NNS_G3dRSOnGlb
#include "g3d_anm.h"
#pragma thumb on

/* joint animation (nsbca) rotation helpers */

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

extern const u8 data_020ba604[][4];

BOOL func_0206fe00(UnkMtxFx33* rot, const fx16* pivotData, const fx16* rot5Data, u32 info);

/* row 2 = row 0 x row 1 */
static inline void CalcRow2_(UnkMtxFx33* m)
{
    fx32 x = (m->m[0][1] * m->m[1][2] - m->m[0][2] * m->m[1][1]) >> 12;
    fx32 y = (m->m[0][2] * m->m[1][0] - m->m[0][0] * m->m[1][2]) >> 12;
    fx32 z = (m->m[0][0] * m->m[1][1] - m->m[0][1] * m->m[1][0]) >> 12;

    m->m[2][0] = x;
    m->m[2][1] = y;
    m->m[2][2] = z;
}

/* rotation of a joint at a given frame (no interpolation between stored frames) */
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_rot_pc.c
#elif defined(NONMATCHING)
/* DQV's version is 12 bytes longer; not studied */
void func_0206f6c4(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    u32 info;
    u32 ofsRot5;
    u32 frameIdx;
    u32 ofsRot3;
    const u16* data;
    u32 idx;
    BOOL notDone;
    UnkMtxFx33 tmpA;
    UnkMtxFx33 tmpB;

    info = rinfo->info;
    frameIdx = frame >> 12;
    data = (const u16*)((const u8*)anm + rinfo->offset);
    ofsRot3 = anm->ofsRot3;
    ofsRot5 = anm->ofsRot5;

    if (info & 0xc0000000) {
        u32 last = (info & 0x1fff0000) >> 16;
        if (info & 0x40000000) {
            if (frameIdx & 1) {
                if (frameIdx > last) {
                    frameIdx = (last >> 1) + 1;
                    goto single;
                }
                idx = frameIdx >> 1;
                goto avg2;
            }
            frameIdx >>= 1;
            goto single;
        } else {
            u32 rem = frameIdx & 3;
            if (rem != 0) {
                if (frameIdx > last) {
                    frameIdx = rem + (last >> 2);
                    goto single;
                }
                if (frameIdx & 1) {
                    u32 idx0;
                    BOOL notDone3 = FALSE;
                    if (frameIdx & 2) {
                        idx = frameIdx >> 2;
                        idx0 = idx + 1;
                    } else {
                        idx0 = frameIdx >> 2;
                        idx = idx0 + 1;
                    }
                    notDone3 |= func_0206fe00(rot, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[idx0]);
                    notDone3 |= func_0206fe00(&tmpA, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[idx]);

                    rot->m[0][0] = rot->m[0][0] * 3 + tmpA.m[0][0];
                    rot->m[0][1] = rot->m[0][1] * 3 + tmpA.m[0][1];
                    rot->m[0][2] = rot->m[0][2] * 3 + tmpA.m[0][2];
                    rot->m[1][0] = rot->m[1][0] * 3 + tmpA.m[1][0];
                    rot->m[1][1] = rot->m[1][1] * 3 + tmpA.m[1][1];
                    rot->m[1][2] = rot->m[1][2] * 3 + tmpA.m[1][2];
                    func_020630ec((UnkVecFx32*)&rot->m[0][0], (UnkVecFx32*)&rot->m[0][0]);
                    func_020630ec((UnkVecFx32*)&rot->m[1][0], (UnkVecFx32*)&rot->m[1][0]);

                    if (!notDone3) {
                        rot->m[2][0] = rot->m[2][0] * 3 + tmpA.m[2][0];
                        rot->m[2][1] = rot->m[2][1] * 3 + tmpA.m[2][1];
                        rot->m[2][2] = rot->m[2][2] * 3 + tmpA.m[2][2];
                        func_020630ec((UnkVecFx32*)&rot->m[2][0], (UnkVecFx32*)&rot->m[2][0]);
                    } else {
                        CalcRow2_(rot);
                    }
                    return;
                }
                idx = frameIdx >> 2;
                goto avg2;
            } else {
                frameIdx >>= 2;
                goto single;
            }
        }
    }

    goto single;

avg2:
    notDone = FALSE;
    notDone |= func_0206fe00(rot, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[idx]);
    notDone |= func_0206fe00(&tmpB, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), *(data + idx + 1));

    rot->m[0][0] += tmpB.m[0][0];
    rot->m[0][1] += tmpB.m[0][1];
    rot->m[0][2] += tmpB.m[0][2];
    rot->m[1][0] += tmpB.m[1][0];
    rot->m[1][1] += tmpB.m[1][1];
    rot->m[1][2] += tmpB.m[1][2];
    func_020630ec((UnkVecFx32*)&rot->m[0][0], (UnkVecFx32*)&rot->m[0][0]);
    func_020630ec((UnkVecFx32*)&rot->m[1][0], (UnkVecFx32*)&rot->m[1][0]);

    if (!notDone) {
        rot->m[2][0] += tmpB.m[2][0];
        rot->m[2][1] += tmpB.m[2][1];
        rot->m[2][2] += tmpB.m[2][2];
        func_020630ec((UnkVecFx32*)&rot->m[2][0], (UnkVecFx32*)&rot->m[2][0]);
    } else {
        CalcRow2_(rot);
    }
    return;

single:
    if (func_0206fe00(rot, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[frameIdx])) {
        CalcRow2_(rot);
    }

}
#else
asm void func_0206f6c4(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    push {r3, r4, r5, r6, r7, lr}
    sub sp, #0x60
    add r5, r3, #0x0
    add r4, r0, #0x0
    ldr r0, [r5, #0xc]
    asr r3, r1, #0xc
    str r0, [sp, #0x8]
    ldr r0, [r5, #0x10]
    ldr r1, [r2, #0x0]
    str r0, [sp, #0xc]
    ldr r0, [r2, #0x4]
    add r7, r5, r0
    mov r0, #0x3
    lsl r0, r0, #0x1e
    tst r0, r1
    bne L_02083d0a
    b L_02083f36
L_02083d0a:
    ldr r0, [pc, #0x28c]
    mov r2, #0x1
    and r0, r1
    lsl r2, r2, #0x1e
    lsr r0, r0, #0x10
    tst r1, r2
    beq L_02083d30
    mov r1, #0x1
    tst r1, r3
    beq L_02083d2c
    cmp r3, r0
    bls L_02083d28
    lsr r0, r0, #0x1
    add r3, r0, #0x1
    b L_02083f36
L_02083d28:
    lsr r0, r3, #0x1
    b L_02083e5e
L_02083d2c:
    lsr r3, r3, #0x1
    b L_02083f36
L_02083d30:
    mov r1, #0x3
    and r1, r3
    bne L_02083d38
    b L_02083e5a
L_02083d38:
    cmp r3, r0
    bls L_02083d42
    lsr r0, r0, #0x2
    add r3, r0, r1
    b L_02083f36
L_02083d42:
    mov r0, #0x1
    tst r0, r3
    bne L_02083d4a
    b L_02083e56
L_02083d4a:
    mov r0, #0x2
    mov r6, #0x0
    tst r0, r3
    beq L_02083d5a
    lsr r0, r3, #0x2
    str r0, [sp, #0x4]
    add r3, r0, #0x1
    b L_02083d60
L_02083d5a:
    lsr r3, r3, #0x2
    add r0, r3, #0x1
    str r0, [sp, #0x4]
L_02083d60:
    lsl r3, r3, #0x1
    ldr r1, [sp, #0x8]
    ldr r2, [sp, #0xc]
    ldrh r3, [r7, r3]
    add r0, r4, #0x0
    add r1, r5, r1
    add r2, r5, r2
    bl func_0206fe00
    ldr r3, [sp, #0x4]
    ldr r1, [sp, #0x8]
    lsl r3, r3, #0x1
    ldr r2, [sp, #0xc]
    orr r6, r0
    ldrh r3, [r7, r3]
    add r0, sp, #0x3c
    add r1, r5, r1
    add r2, r5, r2
    bl func_0206fe00
    ldr r1, [r4, #0x0]
    orr r6, r0
    lsl r0, r1, #0x1
    ldr r2, [sp, #0x3c]
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x0]
    ldr r1, [r4, #0x4]
    ldr r2, [sp, #0x40]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x4]
    ldr r1, [r4, #0x8]
    ldr r2, [sp, #0x44]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x8]
    ldr r1, [r4, #0xc]
    ldr r2, [sp, #0x48]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0xc]
    ldr r1, [r4, #0x10]
    ldr r2, [sp, #0x4c]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x10]
    ldr r1, [r4, #0x14]
    ldr r2, [sp, #0x50]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x14]
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add r0, r4, #0x0
    add r0, #0xc
    add r1, r0, #0x0
    bl func_020630ec
    cmp r6, #0x0
    bne L_02083e1a
    ldr r1, [r4, #0x18]
    ldr r2, [sp, #0x54]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x18]
    ldr r1, [r4, #0x1c]
    ldr r2, [sp, #0x58]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x1c]
    ldr r1, [r4, #0x20]
    ldr r2, [sp, #0x5c]
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r0, r2, r0
    str r0, [r4, #0x20]
    add r4, #0x18
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add sp, #0x60
    pop {r3, r4, r5, r6, r7, pc}
L_02083e1a:
    ldr r0, [r4, #0x4]
    ldr r6, [r4, #0x10]
    ldr r5, [r4, #0x14]
    add r7, r0, #0x0
    ldr r1, [r4, #0x8]
    str r6, [sp, #0x10]
    mul r7, r5
    mul r6, r1
    sub r6, r7, r6
    ldr r3, [r4, #0x0]
    ldr r2, [r4, #0xc]
    asr r6, r6, #0xc
    str r6, [r4, #0x18]
    add r6, r1, #0x0
    add r1, r3, #0x0
    mul r1, r5
    mul r6, r2
    sub r1, r6, r1
    asr r1, r1, #0xc
    str r1, [r4, #0x1c]
    ldr r1, [sp, #0x10]
    add r5, r3, #0x0
    mul r5, r1
    add r1, r0, #0x0
    mul r1, r2
    sub r0, r5, r1
    asr r0, r0, #0xc
    add sp, #0x60
    str r0, [r4, #0x20]
    pop {r3, r4, r5, r6, r7, pc}
L_02083e56:
    lsr r0, r3, #0x2
    b L_02083e5e
L_02083e5a:
    lsr r3, r3, #0x2
    b L_02083f36
L_02083e5e:
    lsl r0, r0, #0x1
    str r0, [sp, #0x0]
    ldr r3, [sp, #0x0]
    ldr r1, [sp, #0x8]
    ldr r2, [sp, #0xc]
    ldrh r3, [r7, r3]
    add r0, r4, #0x0
    add r1, r5, r1
    add r2, r5, r2
    mov r6, #0x0
    bl func_0206fe00
    ldr r3, [sp, #0x0]
    ldr r1, [sp, #0x8]
    add r3, r7, r3
    ldr r2, [sp, #0xc]
    orr r6, r0
    ldrh r3, [r3, #0x2]
    add r0, sp, #0x18
    add r1, r5, r1
    add r2, r5, r2
    bl func_0206fe00
    orr r6, r0
    ldr r1, [r4, #0x0]
    ldr r0, [sp, #0x18]
    add r0, r1, r0
    str r0, [r4, #0x0]
    ldr r1, [r4, #0x4]
    ldr r0, [sp, #0x1c]
    add r0, r1, r0
    str r0, [r4, #0x4]
    ldr r1, [r4, #0x8]
    ldr r0, [sp, #0x20]
    add r0, r1, r0
    str r0, [r4, #0x8]
    ldr r1, [r4, #0xc]
    ldr r0, [sp, #0x24]
    add r0, r1, r0
    str r0, [r4, #0xc]
    ldr r1, [r4, #0x10]
    ldr r0, [sp, #0x28]
    add r0, r1, r0
    str r0, [r4, #0x10]
    ldr r1, [r4, #0x14]
    ldr r0, [sp, #0x2c]
    add r0, r1, r0
    str r0, [r4, #0x14]
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add r0, r4, #0x0
    add r0, #0xc
    add r1, r0, #0x0
    bl func_020630ec
    cmp r6, #0x0
    bne L_02083efa
    ldr r2, [r4, #0x18]
    ldr r1, [sp, #0x30]
    add r0, r4, #0x0
    add r1, r2, r1
    str r1, [r4, #0x18]
    ldr r2, [r4, #0x1c]
    ldr r1, [sp, #0x34]
    add r0, #0x18
    add r1, r2, r1
    str r1, [r4, #0x1c]
    ldr r2, [r4, #0x20]
    ldr r1, [sp, #0x38]
    add r1, r2, r1
    str r1, [r4, #0x20]
    add r1, r0, #0x0
    bl func_020630ec
    add sp, #0x60
    pop {r3, r4, r5, r6, r7, pc}
L_02083efa:
    ldr r0, [r4, #0x4]
    ldr r6, [r4, #0x10]
    ldr r5, [r4, #0x14]
    add r7, r0, #0x0
    ldr r1, [r4, #0x8]
    str r6, [sp, #0x14]
    mul r7, r5
    mul r6, r1
    sub r6, r7, r6
    ldr r3, [r4, #0x0]
    ldr r2, [r4, #0xc]
    asr r6, r6, #0xc
    str r6, [r4, #0x18]
    add r6, r1, #0x0
    add r1, r3, #0x0
    mul r1, r5
    mul r6, r2
    sub r1, r6, r1
    asr r1, r1, #0xc
    str r1, [r4, #0x1c]
    ldr r1, [sp, #0x14]
    add r5, r3, #0x0
    mul r5, r1
    add r1, r0, #0x0
    mul r1, r2
    sub r0, r5, r1
    asr r0, r0, #0xc
    add sp, #0x60
    str r0, [r4, #0x20]
    pop {r3, r4, r5, r6, r7, pc}
L_02083f36:
    lsl r3, r3, #0x1
    ldr r1, [sp, #0x8]
    ldr r2, [sp, #0xc]
    ldrh r3, [r7, r3]
    add r0, r4, #0x0
    add r1, r5, r1
    add r2, r5, r2
    bl func_0206fe00
    cmp r0, #0x0
    beq L_02083f88
    ldr r0, [r4, #0x4]
    ldr r6, [r4, #0x10]
    ldr r5, [r4, #0x14]
    add r7, r0, #0x0
    ldr r1, [r4, #0x8]
    mov ip, r6
    mul r7, r5
    mul r6, r1
    sub r6, r7, r6
    ldr r3, [r4, #0x0]
    ldr r2, [r4, #0xc]
    asr r6, r6, #0xc
    str r6, [r4, #0x18]
    add r6, r1, #0x0
    add r1, r3, #0x0
    mul r1, r5
    mul r6, r2
    sub r1, r6, r1
    asr r1, r1, #0xc
    str r1, [r4, #0x1c]
    mov r1, ip
    add r5, r3, #0x0
    mul r5, r1
    add r1, r0, #0x0
    mul r1, r2
    sub r0, r5, r1
    asr r0, r0, #0xc
    add sp, #0x60
    str r0, [r4, #0x20]
    pop {r3, r4, r5, r6, r7, pc}
L_02083f88:
    add r4, #0x18
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add sp, #0x60
    pop {r3, r4, r5, r6, r7, pc}
    mov r8, r8
L_02083f98:
    dcd 0x1fff0000
}
#endif

/* rotation of a joint at a given frame (with interpolation) */
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_rot_pc.c
#elif defined(NONMATCHING)
/* same size, different order; not studied */
void func_0206facc(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    u32 ofsRot5;
    u32 frameIdx;
    u32 ofsRot3;
    u32 idx1;
    u32 info;
    fx32 t;
    fx32 w;
    const u16* data;
    BOOL notDone;
    UnkMtxFx33 tmp0;
    UnkMtxFx33 tmp1;

    data = (const u16*)((const u8*)anm + rinfo->offset);
    frameIdx = frame >> 12;
    ofsRot3 = anm->ofsRot3;
    ofsRot5 = anm->ofsRot5;
    info = rinfo->info;

    if (anm->numFrame - 1 == frameIdx) {
        if (info & 0xc0000000) {
            if (info & 0x40000000) {
                frameIdx = (frameIdx & 1) + (frameIdx >> 1);
            } else {
                frameIdx = (frameIdx & 3) + (frameIdx >> 2);
            }
        }
        if (anm->flag & 2) {
            idx1 = 0;
            goto step1;
        }
        if (func_0206fe00(rot, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[frameIdx])) {
            CalcRow2_(rot);
        }
        return;
    }

    if (info & 0xc0000000) {
        u32 last = (info & 0x1fff0000) >> 16;
        if (info & 0x40000000) {
            if (frameIdx >= last) {
                frameIdx = last >> 1;
                idx1 = frameIdx + 1;
                goto step1;
            }
            frameIdx >>= 1;
            idx1 = frameIdx + 1;
            t = frame & 0x1fff;
            w = 2;
        } else {
            if (frameIdx >= last) {
                frameIdx = (frameIdx & 3) + (frameIdx >> 2);
                idx1 = frameIdx + 1;
                goto step1;
            }
            frameIdx >>= 2;
            idx1 = frameIdx + 1;
            t = frame & 0x3fff;
            w = 4;
        }
    } else {
        idx1 = frameIdx + 1;
step1:
        t = frame & 0xfff;
        w = 1;
    }

    notDone = FALSE;
    notDone |= func_0206fe00(&tmp0, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[frameIdx]);
    notDone |= func_0206fe00(&tmp1, (const fx16*)((const u8*)anm + ofsRot3), (const fx16*)((const u8*)anm + ofsRot5), data[idx1]);

    rot->m[0][0] = tmp0.m[0][0] * w + (((tmp1.m[0][0] - tmp0.m[0][0]) * t) >> 12);
    rot->m[0][1] = tmp0.m[0][1] * w + (((tmp1.m[0][1] - tmp0.m[0][1]) * t) >> 12);
    rot->m[0][2] = tmp0.m[0][2] * w + (((tmp1.m[0][2] - tmp0.m[0][2]) * t) >> 12);
    rot->m[1][0] = tmp0.m[1][0] * w + (((tmp1.m[1][0] - tmp0.m[1][0]) * t) >> 12);
    rot->m[1][1] = tmp0.m[1][1] * w + (((tmp1.m[1][1] - tmp0.m[1][1]) * t) >> 12);
    rot->m[1][2] = tmp0.m[1][2] * w + (((tmp1.m[1][2] - tmp0.m[1][2]) * t) >> 12);
    func_020630ec((UnkVecFx32*)&rot->m[0][0], (UnkVecFx32*)&rot->m[0][0]);
    func_020630ec((UnkVecFx32*)&rot->m[1][0], (UnkVecFx32*)&rot->m[1][0]);

    if (!notDone) {
        rot->m[2][0] = tmp0.m[2][0] * w + (((tmp1.m[2][0] - tmp0.m[2][0]) * t) >> 12);
        rot->m[2][1] = tmp0.m[2][1] * w + (((tmp1.m[2][1] - tmp0.m[2][1]) * t) >> 12);
        rot->m[2][2] = tmp0.m[2][2] * w + (((tmp1.m[2][2] - tmp0.m[2][2]) * t) >> 12);
        func_020630ec((UnkVecFx32*)&rot->m[2][0], (UnkVecFx32*)&rot->m[2][0]);
    } else {
        CalcRow2_(rot);
    }
}
#else
asm void func_0206facc(UnkMtxFx33* rot, fx32 frame, const UnkJntAnmRInfo* rinfo, const UnkResJntAnm* anm)
{
    push {r4, r5, r6, r7, lr}
    sub sp, #0x64
    add r7, r3, #0x0
    add r4, r0, #0x0
    ldr r0, [r7, #0xc]
    asr r3, r1, #0xc
    str r0, [sp, #0xc]
    ldr r0, [r7, #0x10]
    str r0, [sp, #0x10]
    ldmia r2!, {r0, r2}
    add r2, r7, r2
    str r2, [sp, #0x4]
    ldrh r2, [r7, #0x4]
    sub r2, r2, #0x1
    cmp r3, r2
    bne L_0208404e
    mov r2, #0x3
    lsl r2, r2, #0x1e
    tst r2, r0
    beq L_02083fde
    mov r2, #0x1
    lsl r2, r2, #0x1e
    tst r0, r2
    beq L_02083fd6
    mov r0, #0x1
    lsr r2, r3, #0x1
    and r0, r3
    add r3, r2, r0
    b L_02083fde
L_02083fd6:
    mov r0, #0x3
    lsr r2, r3, #0x2
    and r0, r3
    add r3, r2, r0
L_02083fde:
    ldr r2, [r7, #0x8]
    mov r0, #0x2
    tst r0, r2
    beq L_02083fec
    mov r0, #0x0
    str r0, [sp, #0x8]
    b L_020840a8
L_02083fec:
    lsl r5, r3, #0x1
    ldr r3, [sp, #0x4]
    ldr r1, [sp, #0xc]
    ldr r2, [sp, #0x10]
    ldrh r3, [r3, r5]
    add r0, r4, #0x0
    add r1, r7, r1
    add r2, r7, r2
    bl func_0206fe00
    cmp r0, #0x0
    beq L_02084040
    ldr r0, [r4, #0x4]
    ldr r6, [r4, #0x10]
    ldr r5, [r4, #0x14]
    add r7, r0, #0x0
    ldr r1, [r4, #0x8]
    str r6, [sp, #0x14]
    mul r7, r5
    mul r6, r1
    sub r6, r7, r6
    ldr r3, [r4, #0x0]
    ldr r2, [r4, #0xc]
    asr r6, r6, #0xc
    str r6, [r4, #0x18]
    add r6, r1, #0x0
    add r1, r3, #0x0
    mul r1, r5
    mul r6, r2
    sub r1, r6, r1
    asr r1, r1, #0xc
    str r1, [r4, #0x1c]
    ldr r1, [sp, #0x14]
    add r5, r3, #0x0
    mul r5, r1
    add r1, r0, #0x0
    mul r1, r2
    sub r0, r5, r1
    asr r0, r0, #0xc
    add sp, #0x64
    str r0, [r4, #0x20]
    pop {r4, r5, r6, r7, pc}
L_02084040:
    add r4, #0x18
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add sp, #0x64
    pop {r4, r5, r6, r7, pc}
L_0208404e:
    mov r2, #0x3
    lsl r2, r2, #0x1e
    tst r2, r0
    beq L_020840a4
    ldr r6, [pc, #0x1a8]
    add r2, r0, #0x0
    and r2, r6
    lsr r5, r2, #0x10
    mov r2, #0x1
    lsl r2, r2, #0x1e
    tst r0, r2
    beq L_02084082
    cmp r3, r5
    blo L_02084072
    lsr r3, r5, #0x1
    add r0, r3, #0x1
    str r0, [sp, #0x8]
    b L_020840a8
L_02084072:
    lsr r3, r3, #0x1
    add r0, r3, #0x1
    str r0, [sp, #0x8]
    lsr r0, r6, #0x10
    and r0, r1
    str r0, [sp, #0x18]
    mov r5, #0x2
    b L_020840b0
L_02084082:
    cmp r3, r5
    blo L_02084094
    mov r0, #0x3
    lsr r2, r3, #0x2
    and r0, r3
    add r3, r2, r0
    add r0, r3, #0x1
    str r0, [sp, #0x8]
    b L_020840a8
L_02084094:
    lsr r3, r3, #0x2
    add r0, r3, #0x1
    str r0, [sp, #0x8]
    ldr r0, [pc, #0x168]
    mov r5, #0x4
    and r0, r1
    str r0, [sp, #0x18]
    b L_020840b0
L_020840a4:
    add r0, r3, #0x1
    str r0, [sp, #0x8]
L_020840a8:
    ldr r0, [pc, #0x15c]
    mov r5, #0x1
    and r0, r1
    str r0, [sp, #0x18]
L_020840b0:
    lsl r6, r3, #0x1
    ldr r3, [sp, #0x4]
    ldr r1, [sp, #0xc]
    ldr r2, [sp, #0x10]
    mov r0, #0x0
    str r0, [sp, #0x0]
    ldrh r3, [r3, r6]
    add r0, sp, #0x40
    add r1, r7, r1
    add r2, r7, r2
    bl func_0206fe00
    ldr r3, [sp, #0x8]
    ldr r1, [sp, #0x0]
    lsl r6, r3, #0x1
    orr r0, r1
    ldr r3, [sp, #0x4]
    ldr r1, [sp, #0xc]
    ldr r2, [sp, #0x10]
    str r0, [sp, #0x0]
    ldrh r3, [r3, r6]
    add r0, sp, #0x1c
    add r1, r7, r1
    add r2, r7, r2
    bl func_0206fe00
    ldr r1, [sp, #0x0]
    ldr r2, [sp, #0x40]
    orr r0, r1
    str r0, [sp, #0x0]
    add r0, r2, #0x0
    ldr r1, [sp, #0x1c]
    mul r0, r5
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x0]
    ldr r2, [sp, #0x44]
    ldr r1, [sp, #0x20]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x4]
    ldr r2, [sp, #0x48]
    ldr r1, [sp, #0x24]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x8]
    ldr r2, [sp, #0x4c]
    ldr r1, [sp, #0x28]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0xc]
    ldr r2, [sp, #0x50]
    ldr r1, [sp, #0x2c]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x10]
    ldr r2, [sp, #0x54]
    ldr r1, [sp, #0x30]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x14]
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add r0, r4, #0x0
    add r0, #0xc
    add r1, r0, #0x0
    bl func_020630ec
    ldr r0, [sp, #0x0]
    cmp r0, #0x0
    bne L_020841c4
    ldr r2, [sp, #0x58]
    ldr r1, [sp, #0x34]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x18]
    ldr r2, [sp, #0x5c]
    ldr r1, [sp, #0x38]
    add r0, r2, #0x0
    sub r2, r1, r2
    ldr r1, [sp, #0x18]
    mul r0, r5
    mul r2, r1
    asr r1, r2, #0xc
    add r0, r0, r1
    str r0, [r4, #0x1c]
    ldr r1, [sp, #0x60]
    ldr r0, [sp, #0x3c]
    add r2, r1, #0x0
    sub r1, r0, r1
    ldr r0, [sp, #0x18]
    mul r2, r5
    mul r1, r0
    asr r0, r1, #0xc
    add r0, r2, r0
    str r0, [r4, #0x20]
    add r4, #0x18
    add r0, r4, #0x0
    add r1, r4, #0x0
    bl func_020630ec
    add sp, #0x64
    pop {r4, r5, r6, r7, pc}
L_020841c4:
    ldr r0, [r4, #0x4]
    ldr r6, [r4, #0x10]
    ldr r5, [r4, #0x14]
    add r7, r0, #0x0
    ldr r1, [r4, #0x8]
    mov ip, r6
    mul r7, r5
    mul r6, r1
    sub r6, r7, r6
    ldr r3, [r4, #0x0]
    ldr r2, [r4, #0xc]
    asr r6, r6, #0xc
    str r6, [r4, #0x18]
    add r6, r1, #0x0
    add r1, r3, #0x0
    mul r1, r5
    mul r6, r2
    sub r1, r6, r1
    asr r1, r1, #0xc
    str r1, [r4, #0x1c]
    mov r1, ip
    add r5, r3, #0x0
    mul r5, r1
    add r1, r0, #0x0
    mul r1, r2
    sub r0, r5, r1
    asr r0, r0, #0xc
    str r0, [r4, #0x20]
    add sp, #0x64
    pop {r4, r5, r6, r7, pc}
L_02084200:
    dcd 0x1fff0000
L_02084204:
    dcd 0x3fff
L_02084208:
    dcd 0xfff
}
#endif

/* decodes one compressed rotation matrix; returns TRUE when row 2 still has to be computed */
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_rot_pc.c
#elif defined(NONMATCHING)
/* 4 bytes longer in DQV; not studied */
BOOL func_0206fe00(UnkMtxFx33* rot, const fx16* pivotData, const fx16* rot5Data, u32 info)
{
    if (info & 0x8000) {
        fx32* m = &rot->m[0][0];
        u32 idxPivot;
        const fx16* data;
        fx32 A;
        fx32 B;

        rot->m[0][0] = rot->m[0][1] = rot->m[0][2] =
        rot->m[1][0] = rot->m[1][1] = rot->m[1][2] =
        rot->m[2][0] = rot->m[2][1] = rot->m[2][2] = 0;

        data = pivotData + (info & 0x7fff) * 3;
        idxPivot = data[0] & 0xf;
        A = data[1];
        B = data[2];

        m[idxPivot] = (data[0] & 0x10) ? -0x1000 : 0x1000;
        m[data_020ba604[idxPivot][0]] = A;
        m[data_020ba604[idxPivot][1]] = B;
        m[data_020ba604[idxPivot][2]] = (data[0] & 0x20) ? -B : B;
        m[data_020ba604[idxPivot][3]] = (data[0] & 0x40) ? -A : A;
        return FALSE;
    } else {
        const fx16* data = rot5Data + (info & 0x7fff) * 5;
        s32 v;
        s16 t;

        v = data[4];
        rot->m[1][1] = v >> 3;
        t = (s16)(v & 7);
        v = data[0];
        rot->m[0][0] = v >> 3;
        t = (s16)((t << 3) | (v & 7));
        v = data[1];
        rot->m[0][1] = v >> 3;
        t = (s16)((t << 3) | (v & 7));
        v = data[2];
        rot->m[0][2] = v >> 3;
        t = (s16)((t << 3) | (v & 7));
        v = data[3];
        rot->m[1][0] = v >> 3;
        t = (s16)((t << 3) | (v & 7));
        rot->m[1][2] = ((s32)t << 19) >> 19;
        return TRUE;
    }
}
#else
asm BOOL func_0206fe00(UnkMtxFx33* rot, const fx16* pivotData, const fx16* rot5Data, u32 info)
{
    push {r3, r4, r5, r6}
    mov r4, #0x2
    lsl r4, r4, #0xe
    add r5, r3, #0x0
    tst r5, r4
    beq L_02084296
    mov r2, #0x0
    str r2, [r0, #0x20]
    str r2, [r0, #0x1c]
    str r2, [r0, #0x18]
    str r2, [r0, #0x14]
    str r2, [r0, #0x10]
    str r2, [r0, #0xc]
    str r2, [r0, #0x8]
    str r2, [r0, #0x4]
    str r2, [r0, #0x0]
    sub r2, r4, #0x1
    and r3, r2
    lsl r2, r3, #0x1
    add r2, r3, r2
    lsl r5, r2, #0x1
    add r2, r1, r5
    ldrsh r5, [r1, r5]
    mov r3, #0x2
    ldrsh r4, [r2, r3]
    mov r3, #0x4
    mov r1, #0xf
    add r6, r5, #0x0
    and r6, r1
    mov r1, #0x10
    ldrsh r3, [r2, r3]
    tst r5, r1
    beq L_02084252
    ldr r5, [pc, #0xb4]
    b L_02084254
L_02084252:
    lsl r5, r1, #0x8
L_02084254:
    lsl r1, r6, #0x2
    str r5, [r0, r1]
    ldr r5, [pc, #0xac]
    ldrb r5, [r5, r1]
    lsl r5, r5, #0x2
    str r4, [r0, r5]
    ldr r5, [pc, #0xa8]
    ldrb r5, [r5, r1]
    lsl r5, r5, #0x2
    str r3, [r0, r5]
    mov r5, #0x0
    ldrsh r6, [r2, r5]
    mov r5, #0x20
    tst r5, r6
    beq L_02084274
    neg r3, r3
L_02084274:
    ldr r5, [pc, #0x98]
    ldrb r5, [r5, r1]
    lsl r5, r5, #0x2
    str r3, [r0, r5]
    mov r3, #0x0
    ldrsh r3, [r2, r3]
    mov r2, #0x40
    tst r2, r3
    beq L_02084288
    neg r4, r4
L_02084288:
    ldr r2, [pc, #0x88]
    ldrb r1, [r2, r1]
    lsl r1, r1, #0x2
    str r4, [r0, r1]
    mov r0, #0x0
    pop {r3, r4, r5, r6}
    bx lr
L_02084296:
    sub r1, r4, #0x1
    and r3, r1
    lsl r1, r3, #0x2
    add r1, r3, r1
    lsl r3, r1, #0x1
    add r4, r2, r3
    mov r1, #0x8
    ldrsh r6, [r4, r1]
    mov r1, #0x7
    add r5, r6, #0x0
    asr r6, r6, #0x3
    str r6, [r0, #0x10]
    ldrsh r2, [r2, r3]
    and r5, r1
    lsl r5, r5, #0x10
    add r3, r2, #0x0
    asr r2, r2, #0x3
    str r2, [r0, #0x0]
    mov r2, #0x2
    asr r5, r5, #0xd
    and r3, r1
    orr r3, r5
    lsl r3, r3, #0x10
    ldrsh r2, [r4, r2]
    asr r5, r3, #0xd
    add r3, r2, #0x0
    asr r2, r2, #0x3
    str r2, [r0, #0x4]
    mov r2, #0x4
    and r3, r1
    orr r3, r5
    lsl r3, r3, #0x10
    ldrsh r2, [r4, r2]
    asr r5, r3, #0xd
    add r3, r2, #0x0
    asr r2, r2, #0x3
    str r2, [r0, #0x8]
    mov r2, #0x6
    and r3, r1
    ldrsh r2, [r4, r2]
    orr r3, r5
    lsl r3, r3, #0x10
    asr r3, r3, #0xd
    and r1, r2
    orr r1, r3
    lsl r1, r1, #0x10
    asr r3, r1, #0x10
    asr r1, r2, #0x3
    str r1, [r0, #0xc]
    lsl r1, r3, #0x13
    asr r1, r1, #0x13
    str r1, [r0, #0x14]
    mov r0, #0x1
    pop {r3, r4, r5, r6}
    bx lr
L_02084304:
    dcd 0xfffff000
L_02084308:
    dcd data_020ba604
L_0208430c:
    dcd data_020ba604+1
L_02084310:
    dcd data_020ba604+2
L_02084314:
    dcd data_020ba604+3
}
#endif
#pragma thumb reset
