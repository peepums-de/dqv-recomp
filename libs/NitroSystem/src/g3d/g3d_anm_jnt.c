// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_anm_jnt.c, compiled as Thumb as in DQV
#define data_020c3dc8 data_0209c514
#define data_0210d18c NNS_G3dRS
#define data_0210d190 NNS_G3dRSOnGlb
#include "g3d_internal.h"
#pragma thumb on

/* DQV's NitroSystem checks every lookup for NULL and the index (as in g3d_sbc.c) */
static inline void* GetResDataByIdxSafe(const NNSG3dResDict* dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        UnkResDictEntryHeader* p = (UnkResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
        return (void*)((u8*)&p->data[0] + p->sizeUnit * idx);
    }
    return NULL;
}

static inline UnkResNodeData* GetNodeDataByIdxSafe(const NNSG3dResDict* info, u32 idx) {
    if (info != NULL) {
        const u32* p = (const u32*)GetResDataByIdxSafe(info, idx);
        if (p != NULL) {
            return (UnkResNodeData*)((u8*)info + *p);
        }
    }
    return NULL;
}

// Joint animation resource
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

extern UnkAnmFunc data_020c3dc8;   // default joint animation function
/* for each pivot index the 4 other matrix elements set by a pivot-compressed rotation (also used by g3d_anm_jnt_rot.c) */
const u8 data_020ba604[9][4] = {{4, 5, 7, 8}, {3, 5, 6, 8}, {3, 4, 6, 7}, {1, 2, 7, 8}, {0, 2, 6, 8},
                                {0, 1, 6, 7}, {1, 2, 4, 5}, {0, 2, 3, 5}, {0, 1, 3, 4}};

void func_0206eccc(const UnkResJntAnm* res, u32 idx, fx32 frame, NNSG3dJntAnmResult* r);
void func_0206f080(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f1e0(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f33c(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f530(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206f6c4(MtxFx33* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
void func_0206facc(MtxFx33* out, fx32 frame, const u32* p, const UnkResJntAnm* res);
BOOL func_0206fe00(MtxFx33* out, const void* rot3, const void* rot9, u32 info);

// Initializes an animation object for a joint animation
void func_0206e9f8(NNSG3dAnmObj* obj, const UnkResJntAnm* res, const NNSG3dResMdl* mdl) {
    u32 i;

    obj->resAnm = (void*)res;
    obj->funcAnm = data_020c3dc8;
    MI_CpuFillU16(0, obj->mapData, (obj->numMapData = mdl->info.numNode) * 2);

    {
        const u16* ofsTag = res->ofsTag;
        for (i = 0; i < res->numNode; i++) {
            obj->mapData[i] = (*(const u32*)((u8*)res + ofsTag[i]) >> 24) | 0x100;
        }
    }
}

// Default joint animation function
void func_0206ea74(NNSG3dJntAnmResult* r, const NNSG3dAnmObj* obj, u32 idx) {
    fx32 frame;
    const UnkResJntAnm* res = (const UnkResJntAnm*)obj->resAnm;

    if (obj->frame >= (res->numFrame << 12)) {
        frame = (res->numFrame << 12) - 1;
    } else if (obj->frame < 0) {
        frame = 0;
    } else {
        frame = obj->frame;
    }
    func_0206eccc(res, idx, frame, r);
}

// Gets the translation of the current node from the model
void func_0206eab0(NNSG3dJntAnmResult* r) {
    const UnkResNodeData* nd = GetNodeDataByIdxSafe(data_0210d18c->pResNodeInfo, data_0210d18c->c[1]);
    const fx32* p = (const fx32*)(nd + 1);

    if (nd->flag & 1) {
        r->flag |= 4;
    } else {
        r->trans.x = p[0];
        r->trans.y = p[1];
        r->trans.z = p[2];
    }
}

// Gets the scale of the current node from the model
void func_0206eb18(NNSG3dJntAnmResult* r) {
    NNSG3dRS* rs = data_0210d18c;
    const u8* c = rs->c;
    const UnkResNodeData* nd = GetNodeDataByIdxSafe(rs->pResNodeInfo, c[1]);
    const u8* p = (const u8*)(nd + 1);

    if (!(nd->flag & 1)) {
        p += 0xc;
    }
    if (!(nd->flag & 2)) {
        if (nd->flag & 8) {
            p += 4;
        } else {
            p += 0x10;
        }
    }
    rs->funcJntScale(r, p, c, nd->flag);
}

// Gets the rotation of the current node from the model
void func_0206eb7c(NNSG3dJntAnmResult* r) {
    long idxPivot;
    const UnkResNodeData* nd = GetNodeDataByIdxSafe(data_0210d18c->pResNodeInfo, data_0210d18c->c[1]);
    const fx16* p = (const fx16*)(nd + 1);

    if (!(nd->flag & 1)) {
        p += 6;
    }

    if (!(nd->flag & 2)) {
        if (nd->flag & 8) {
            fx32 A = p[0];
            fx32 B = p[1];

            idxPivot = (nd->flag & 0xf0) >> 4;

            MI_CpuClear24(&r->rot);
            ((fx32*)&r->rot)[idxPivot] = (nd->flag & 0x100) ? -FX32_ONE : FX32_ONE;
            ((fx32*)&r->rot)[data_020ba604[idxPivot][0]] = A;
            ((fx32*)&r->rot)[data_020ba604[idxPivot][1]] = B;
            ((fx32*)&r->rot)[data_020ba604[idxPivot][2]] = (nd->flag & 0x200) ? -B : B;
            ((fx32*)&r->rot)[data_020ba604[idxPivot][3]] = (nd->flag & 0x400) ? -A : A;
        } else {
            r->rot._00 = nd->_00;
            r->rot._01 = p[0];
            r->rot._02 = p[1];
            r->rot._10 = p[2];
            r->rot._11 = p[3];
            r->rot._12 = p[4];
            r->rot._20 = p[5];
            r->rot._21 = p[6];
            r->rot._22 = p[7];
        }
    } else {
        r->flag |= 2;
    }
}

// Calculates the joint animation result of a node
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_pc.c
#elif defined(NONMATCHING)
/* r and p in each other's registers (r5/r4) */
void func_0206eccc(const UnkResJntAnm* res, u32 idx, fx32 frame, NNSG3dJntAnmResult* r) {

    const u32* tag = (const u32*)((u8*)res + res->ofsTag[idx]);
    u32 flag = *tag;
    BOOL interp;
    const u32* p;
    struct {
        VecFx32 s;
        VecFx32 inv;
    } scale;

    if (flag & 1) {
        r->flag = 7;
    } else {
        p = tag + 1;
        interp = ((frame & 0xfff) && (res->flag & 1)) ? TRUE : FALSE;
        r->flag = 0;

        if (!(flag & 6)) {
            if (!(flag & 8)) {
                if (interp) {
                    func_0206f1e0(&r->trans.x, frame, p, res);
                } else {
                    func_0206f080(&r->trans.x, frame, p, res);
                }
                p += 2;
            } else {
                r->trans.x = (fx32)*p++;
            }

            if (!(flag & 0x10)) {
                if (interp) {
                    func_0206f1e0(&r->trans.y, frame, p, res);
                } else {
                    func_0206f080(&r->trans.y, frame, p, res);
                }
                p += 2;
            } else {
                r->trans.y = (fx32)*p++;
            }

            if (!(flag & 0x20)) {
                if (interp) {
                    func_0206f1e0(&r->trans.z, frame, p, res);
                } else {
                    func_0206f080(&r->trans.z, frame, p, res);
                }
                p += 2;
            } else {
                r->trans.z = (fx32)*p++;
            }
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
                if (func_0206fe00(&r->rot, (u8*)res + res->ofsRot3, (u8*)res + res->ofsRot9, *p)) {
                    fx32 x = (r->rot._01 * r->rot._12 - r->rot._02 * r->rot._11) >> 12;
                    fx32 y = (r->rot._02 * r->rot._10 - r->rot._00 * r->rot._12) >> 12;
                    fx32 z = (r->rot._00 * r->rot._11 - r->rot._01 * r->rot._10) >> 12;
                    r->rot._20 = x;
                    r->rot._21 = y;
                    r->rot._22 = z;
                }
                p++;
            }
        } else if (flag & 0x40) {
            r->flag |= 2;
        } else {
            func_0206eb7c(r);
        }

        if (!(flag & 0x600)) {
            if (!(flag & 0x800)) {
                fx32 tmp[2];
                if (interp) {
                    func_0206f530(tmp, frame, p, res);
                } else {
                    func_0206f33c(tmp, frame, p, res);
                }
                scale.s.x = tmp[0];
                scale.inv.x = tmp[1];
            } else {
                scale.s.x = p[0];
                scale.inv.x = p[1];
            }

            if (!(flag & 0x1000)) {
                fx32 tmp[2];
                if (interp) {
                    func_0206f530(tmp, frame, p + 2, res);
                } else {
                    func_0206f33c(tmp, frame, p + 2, res);
                }
                scale.s.y = tmp[0];
                scale.inv.y = tmp[1];
            } else {
                const u32* q = p + 2;
                scale.s.y = q[0];
                scale.inv.y = q[1];
            }

            if (!(flag & 0x2000)) {
                fx32 tmp[2];
                if (interp) {
                    func_0206f530(tmp, frame, p + 4, res);
                } else {
                    func_0206f33c(tmp, frame, p + 4, res);
                }
                scale.s.z = tmp[0];
                scale.inv.z = tmp[1];
            } else {
                const u32* q = p + 4;
                scale.s.z = q[0];
                scale.inv.z = q[1];
            }
        } else if (flag & 0x200) {
            r->flag |= 1;
        } else {
            func_0206eb18(r);
            return;
        }
    }

    data_0210d18c->funcJntScale(r, &scale, data_0210d18c->c, (r->flag & 1) ? 4 : 0);
}
#else
void _ll_mul(void);
asm void func_0206eccc(const UnkResJntAnm* res, u32 idx, fx32 frame, NNSG3dJntAnmResult* r)
{
    push {r3, r4, r5, r6, r7, lr}
    sub sp, #0x48
    add r7, r0, #0x0
    lsl r0, r1, #0x1
    add r0, r7, r0
    ldrh r0, [r0, #0x14]
    str r2, [sp, #0x0]
    add r5, r3, #0x0
    ldr r6, [r7, r0]
    add r1, r7, r0
    mov r0, #0x1
    str r0, [sp, #0x4]
    tst r0, r6
    beq L_020835de
    mov r0, #0x7
    str r0, [r5, #0x0]
    b L_02083840
L_020835de:
    add r4, r1, #0x4
    ldr r1, [pc, #0x280]
    add r0, r2, #0x0
    tst r0, r1
    beq L_020835f0
    ldr r1, [r7, #0x8]
    ldr r0, [sp, #0x4]
    tst r0, r1
    bne L_020835f4
L_020835f0:
    mov r0, #0x0
    str r0, [sp, #0x4]
L_020835f4:
    mov r0, #0x0
    str r0, [r5, #0x0]
    mov r0, #0x6
    tst r0, r6
    bne L_0208369c
    mov r0, #0x8
    tst r0, r6
    bne L_0208362c
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    beq L_0208361a
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x4c
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f1e0
    b L_02083628
L_0208361a:
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x4c
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f080
L_02083628:
    add r4, #0x8
    b L_02083632
L_0208362c:
    ldr r0, [r4, #0x0]
    add r4, r4, #0x4
    str r0, [r5, #0x4c]
L_02083632:
    mov r0, #0x10
    tst r0, r6
    bne L_02083660
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    beq L_0208364e
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x50
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f1e0
    b L_0208365c
L_0208364e:
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x50
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f080
L_0208365c:
    add r4, #0x8
    b L_02083666
L_02083660:
    ldr r0, [r4, #0x0]
    add r4, r4, #0x4
    str r0, [r5, #0x50]
L_02083666:
    mov r0, #0x20
    tst r0, r6
    bne L_02083694
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    beq L_02083682
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x54
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f1e0
    b L_02083690
L_02083682:
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x54
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f080
L_02083690:
    add r4, #0x8
    b L_020836b2
L_02083694:
    ldr r0, [r4, #0x0]
    add r4, r4, #0x4
    str r0, [r5, #0x54]
    b L_020836b2
L_0208369c:
    mov r0, #0x2
    tst r0, r6
    beq L_020836ac
    ldr r1, [r5, #0x0]
    mov r0, #0x4
    orr r0, r1
    str r0, [r5, #0x0]
    b L_020836b2
L_020836ac:
    add r0, r5, #0x0
    bl func_0206eab0
L_020836b2:
    mov r0, #0xc0
    add r1, r6, #0x0
    tst r1, r0
    bne L_0208374c
    add r0, #0x40
    tst r0, r6
    bne L_020836e8
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    beq L_020836d6
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x28
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206facc
    b L_020836e4
L_020836d6:
    add r0, r5, #0x0
    ldr r1, [sp, #0x0]
    add r0, #0x28
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f6c4
L_020836e4:
    add r4, #0x8
    b L_02083762
L_020836e8:
    ldr r1, [r7, #0xc]
    ldr r2, [r7, #0x10]
    add r0, r5, #0x0
    ldr r3, [r4, #0x0]
    add r0, #0x28
    add r1, r7, r1
    add r2, r7, r2
    bl func_0206fe00
    cmp r0, #0x0
    beq L_02083748
    ldr r0, [r5, #0x3c]
    ldr r2, [r5, #0x28]
    str r0, [sp, #0x8]
    ldr r0, [r5, #0x34]
    str r0, [sp, #0x14]
    ldr r0, [r5, #0x30]
    str r0, [sp, #0xc]
    ldr r0, [r5, #0x2c]
    str r0, [sp, #0x10]
    ldr r0, [r5, #0x38]
    ldr r1, [sp, #0x10]
    mov ip, r0
    add r3, r1, #0x0
    ldr r0, [sp, #0x8]
    ldr r1, [sp, #0xc]
    mul r3, r0
    mov r0, ip
    mul r0, r1
    sub r0, r3, r0
    asr r0, r0, #0xc
    str r0, [r5, #0x40]
    add r3, r1, #0x0
    ldr r0, [sp, #0x14]
    ldr r1, [sp, #0x14]
    mul r3, r0
    ldr r0, [sp, #0x8]
    mul r0, r2
    sub r0, r3, r0
    asr r0, r0, #0xc
    str r0, [r5, #0x44]
    mov r0, ip
    mul r0, r2
    ldr r2, [sp, #0x10]
    mul r1, r2
    sub r0, r0, r1
    asr r0, r0, #0xc
    str r0, [r5, #0x48]
L_02083748:
    add r4, r4, #0x4
    b L_02083762
L_0208374c:
    mov r0, #0x40
    tst r0, r6
    beq L_0208375c
    ldr r1, [r5, #0x0]
    mov r0, #0x2
    orr r0, r1
    str r0, [r5, #0x0]
    b L_02083762
L_0208375c:
    add r0, r5, #0x0
    bl func_0206eb7c
L_02083762:
    mov r0, #0x6
    lsl r0, r0, #0x8
    tst r0, r6
    bne L_02083824
    mov r0, #0x2
    lsl r0, r0, #0xa
    tst r0, r6
    bne L_0208379a
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    add r0, sp, #0x28
    beq L_02083786
    ldr r1, [sp, #0x0]
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f530
    b L_02083790
L_02083786:
    ldr r1, [sp, #0x0]
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f33c
L_02083790:
    ldr r0, [sp, #0x28]
    str r0, [sp, #0x30]
    ldr r0, [sp, #0x2c]
    str r0, [sp, #0x3c]
    b L_020837a2
L_0208379a:
    ldr r0, [r4, #0x0]
    str r0, [sp, #0x30]
    ldr r0, [r4, #0x4]
    str r0, [sp, #0x3c]
L_020837a2:
    mov r0, #0x1
    lsl r0, r0, #0xc
    tst r0, r6
    bne L_020837d6
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    add r0, sp, #0x20
    beq L_020837c0
    add r2, r4, #0x0
    ldr r1, [sp, #0x0]
    add r2, #0x8
    add r3, r7, #0x0
    bl func_0206f530
    b L_020837cc
L_020837c0:
    add r2, r4, #0x0
    ldr r1, [sp, #0x0]
    add r2, #0x8
    add r3, r7, #0x0
    bl func_0206f33c
L_020837cc:
    ldr r0, [sp, #0x20]
    str r0, [sp, #0x34]
    ldr r0, [sp, #0x24]
    str r0, [sp, #0x40]
    b L_020837e2
L_020837d6:
    add r1, r4, #0x0
    ldr r0, [r4, #0x8]
    add r1, #0x8
    str r0, [sp, #0x34]
    ldr r0, [r1, #0x4]
    str r0, [sp, #0x40]
L_020837e2:
    mov r0, #0x2
    lsl r0, r0, #0xc
    tst r0, r6
    bne L_02083816
    ldr r0, [sp, #0x4]
    cmp r0, #0x0
    add r0, sp, #0x18
    beq L_02083800
    add r4, #0x10
    ldr r1, [sp, #0x0]
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f530
    b L_0208380c
L_02083800:
    add r4, #0x10
    ldr r1, [sp, #0x0]
    add r2, r4, #0x0
    add r3, r7, #0x0
    bl func_0206f33c
L_0208380c:
    ldr r0, [sp, #0x18]
    str r0, [sp, #0x38]
    ldr r0, [sp, #0x1c]
    str r0, [sp, #0x44]
    b L_02083840
L_02083816:
    add r1, r4, #0x0
    ldr r0, [r4, #0x10]
    add r1, #0x10
    str r0, [sp, #0x38]
    ldr r0, [r1, #0x4]
    str r0, [sp, #0x44]
    b L_02083840
L_02083824:
    mov r0, #0x2
    lsl r0, r0, #0x8
    tst r0, r6
    beq L_02083836
    ldr r1, [r5, #0x0]
    mov r0, #0x1
    orr r0, r1
    str r0, [r5, #0x0]
    b L_02083840
L_02083836:
    add r0, r5, #0x0
    bl func_0206eb18
    add sp, #0x48
    pop {r3, r4, r5, r6, r7, pc}
L_02083840:
    ldr r1, [r5, #0x0]
    mov r0, #0x1
    tst r0, r1
    beq L_0208384c
    mov r3, #0x4
    b L_0208384e
L_0208384c:
    mov r3, #0x0
L_0208384e:
    ldr r0, [pc, #0x18]
    add r1, sp, #0x30
    ldr r4, [r0, #0x0]
    add r0, r5, #0x0
    ldr r2, [r4, #0x0]
    add r4, #0xe8
    ldr r4, [r4, #0x0]
    blx r4
    add sp, #0x48
    pop {r3, r4, r5, r6, r7, pc}
    mov r8, r8
L_02083864:
    dcd 0xfff
L_02083868:
    dcd NNS_G3dRS
}
#endif
// Gets a translation value of a frame (no interpolation between frames)
void func_0206f080(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res) {
    u32 b;
    u32 a;
    u32 lastInterp;
    u32 info;
    u32 idx;
    u32 f;
    const void* data;

    f = (u32)(frame >> 12);
    data = (u8*)res + p[1];
    info = p[0];

    if (info & 0xc0000000) {
        lastInterp = (info & 0x1fff0000) >> 16;

        if (info & 0x40000000) {
            if (f & 1) {
                if (f > lastInterp) {
                    f = (lastInterp >> 1) + 1;
                    goto direct;
                } else {
                    idx = f >> 1;
                    goto half;
                }
            } else {
                f >>= 1;
                goto direct;
            }
        } else {
            if (f & 3) {
                if (f > lastInterp) {
                    f = (lastInterp >> 2) + (f & 3);
                    goto direct;
                }
                if (f & 1) {
                    if (f & 2) {
                        b = f >> 2;
                        a = b + 1;
                    } else {
                        a = f >> 2;
                        b = a + 1;
                    }
                    if (info & 0x20000000) {
                        const fx16* d = (const fx16*)data;
                        fx32 t = d[a] * 3;
                        *out = (t + d[b]) >> 2;
                    } else {
                        const fx32* d = (const fx32*)data;
                        fx64 t = (fx64)d[a] * 3;
                        *out = (fx32)((t + d[b]) >> 2);
                    }
                    return;
                } else {
                    idx = f >> 2;
                    goto half;
                }
            } else {
                f >>= 2;
                goto direct;
            }
        }

    half:
        if (info & 0x20000000) {
            *out = (((const fx16*)data)[idx] + *((const fx16*)data + idx + 1)) >> 1;
        } else {
            *out = (((const fx32*)data)[idx] >> 1) + (*((const fx32*)data + idx + 1) >> 1);
        }
        return;
    }

direct:
    if (info & 0x20000000) {
        *out = ((const fx16*)data)[f];
    } else {
        *out = ((const fx32*)data)[f];
    }
}

// Gets a translation value of a frame (interpolated)
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_pc.c
#elif defined(NONMATCHING)
/* DQV's shape differs (4 bytes longer); not studied */
void func_0206f1e0(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res) {
    const void* data;
    u32 f;
    u32 info;

    f = (u32)(frame >> 12);
    data = (u8*)res + p[1];
    info = p[0];

    if (res->numFrame - 1 == frame >> 12) {
        if (info & 0xc0000000) {
            if (info & 0x40000000) {
                f = (f & 1) + (f >> 1);
            } else {
                f = (f & 3) + (f >> 2);
            }
        }

        if (res->flag & 2) {
            fx32 frac = frame & 0xfff;
            fx32 v0, v1;
            if (info & 0x20000000) {
                v0 = ((const fx16*)data)[f];
                v1 = ((const fx16*)data)[0];
            } else {
                v0 = ((const fx32*)data)[f];
                v1 = ((const fx32*)data)[0];
            }
            *out = v0 + (((v1 - v0) * frac) >> 12);
        } else {
            *out = (info & 0x20000000) ? ((const fx16*)data)[f] : ((const fx32*)data)[f];
        }
    } else {
        fx32 mul;
        int shift;
        fx32 v0, v1;

        if (info & 0xc0000000) {
            u32 lastInterp = (info & 0x1fff0000) >> 16;
            if (info & 0x40000000) {
                if (f >= lastInterp) {
                    f = lastInterp >> 1;
                    goto step1;
                }
                f >>= 1;
                frame &= 0x1fff;
                mul = 2;
                shift = 1;
            } else {
                if (f >= lastInterp) {
                    f = (f & 3) + (f >> 2);
                    goto step1;
                }
                f >>= 2;
                frame &= 0x3fff;
                mul = 4;
                shift = 2;
            }
        } else {
        step1:
            frame &= 0xfff;
            mul = 1;
            shift = 0;
        }

        if (info & 0x20000000) {
            v0 = ((const fx16*)data)[f];
            v1 = *((const fx16*)data + f + 1);
        } else {
            v0 = ((const fx32*)data)[f];
            v1 = *((const fx32*)data + f + 1);
        }
        *out = (fx32)(v0 * mul + (((v1 - v0) * frame) >> 12)) >> shift;
    }
}
#else
asm void func_0206f1e0(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    push {r4, r5, r6, r7}
    add r4, r3, #0x0
    ldrh r6, [r4, #0x4]
    add r5, r1, #0x0
    ldr r1, [r2, #0x4]
    asr r3, r5, #0xc
    sub r6, r6, #0x1
    add r1, r4, r1
    ldr r2, [r2, #0x0]
    cmp r3, r6
    bne L_020839e2
    mov r6, #0x3
    lsl r6, r6, #0x1e
    tst r6, r2
    beq L_02083994
    mov r6, #0x1
    lsl r6, r6, #0x1e
    tst r6, r2
    beq L_0208398c
    mov r7, #0x1
    lsr r6, r3, #0x1
    and r3, r7
    add r3, r6, r3
    b L_02083994
L_0208398c:
    mov r7, #0x3
    lsr r6, r3, #0x2
    and r3, r7
    add r3, r6, r3
L_02083994:
    ldr r6, [r4, #0x8]
    mov r4, #0x2
    tst r4, r6
    beq L_020839c6
    ldr r4, [pc, #0xc8]
    and r4, r5
    mov r5, #0x2
    lsl r5, r5, #0x1c
    tst r2, r5
    beq L_020839b2
    lsl r2, r3, #0x1
    ldrsh r3, [r1, r2]
    mov r2, #0x0
    ldrsh r1, [r1, r2]
    b L_020839b8
L_020839b2:
    lsl r2, r3, #0x2
    ldr r3, [r1, r2]
    ldr r1, [r1, #0x0]
L_020839b8:
    sub r1, r1, r3
    mul r1, r4
    asr r1, r1, #0xc
    add r1, r3, r1
    str r1, [r0, #0x0]
    pop {r4, r5, r6, r7}
    bx lr
L_020839c6:
    mov r4, #0x2
    lsl r4, r4, #0x1c
    tst r2, r4
    beq L_020839d8
    lsl r2, r3, #0x1
    ldrsh r1, [r1, r2]
    str r1, [r0, #0x0]
    pop {r4, r5, r6, r7}
    bx lr
L_020839d8:
    lsl r2, r3, #0x2
    ldr r1, [r1, r2]
    str r1, [r0, #0x0]
    pop {r4, r5, r6, r7}
    bx lr
L_020839e2:
    mov r4, #0x3
    lsl r4, r4, #0x1e
    tst r4, r2
    beq L_02083a2c
    ldr r6, [pc, #0x80]
    add r4, r2, #0x0
    mov r7, #0x1
    and r4, r6
    lsl r7, r7, #0x1e
    lsr r4, r4, #0x10
    tst r7, r2
    beq L_02083a10
    cmp r3, r4
    blo L_02083a02
    lsr r3, r4, #0x1
    b L_02083a2c
L_02083a02:
    lsr r4, r6, #0x10
    add r6, r5, #0x0
    and r6, r4
    lsr r3, r3, #0x1
    mov r4, #0x2
    mov r5, #0x1
    b L_02083a36
L_02083a10:
    cmp r3, r4
    blo L_02083a1e
    mov r4, #0x3
    lsr r6, r3, #0x2
    and r3, r4
    add r3, r6, r3
    b L_02083a2c
L_02083a1e:
    ldr r4, [pc, #0x50]
    add r6, r5, #0x0
    and r6, r4
    lsr r3, r3, #0x2
    mov r4, #0x4
    mov r5, #0x2
    b L_02083a36
L_02083a2c:
    ldr r4, [pc, #0x38]
    add r6, r5, #0x0
    and r6, r4
    mov r4, #0x1
    mov r5, #0x0
L_02083a36:
    mov r7, #0x2
    lsl r7, r7, #0x1c
    tst r2, r7
    beq L_02083a4a
    lsl r3, r3, #0x1
    ldrsh r2, [r1, r3]
    add r3, r1, r3
    mov r1, #0x2
    ldrsh r1, [r3, r1]
    b L_02083a52
L_02083a4a:
    lsl r3, r3, #0x2
    ldr r2, [r1, r3]
    add r1, r1, r3
    ldr r1, [r1, #0x4]
L_02083a52:
    sub r1, r1, r2
    add r3, r2, #0x0
    mul r1, r6
    mul r3, r4
    asr r1, r1, #0xc
    add r1, r3, r1
    asr r1, r5
    str r1, [r0, #0x0]
    pop {r4, r5, r6, r7}
    bx lr
    mov r8, r8
L_02083a68:
    dcd 0xfff
L_02083a6c:
    dcd 0x1fff0000
L_02083a70:
    dcd 0x3fff
}
#endif

// Gets a scale value pair of a frame (no interpolation between frames)
#pragma opt_propagation off
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_pc.c
#elif defined(NONMATCHING)
/* DQV's shape differs (4 bytes shorter); not studied */
void func_0206f33c(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res) {
    u32 idx;
    u32 lastInterp;
    const void* data;
    u32 a;
    u32 info;
    u32 b;
    u32 f;

    f = (u32)(frame >> 12);
    data = (u8*)res + p[1];
    info = p[0];

    if (info & 0xc0000000) {
        lastInterp = (info & 0x1fff0000) >> 16;

        if (info & 0x40000000) {
            if (f & 1) {
                if (f > lastInterp) {
                    f = (lastInterp >> 1) + 1;
                    goto direct;
                } else {
                    idx = f >> 1;
                    goto half;
                }
            } else {
                f >>= 1;
                goto direct;
            }
        } else {
            if (f & 3) {
                if (f > lastInterp) {
                    f = (lastInterp >> 2) + (f & 3);
                    goto direct;
                }
                if (f & 1) {
                    if (f & 2) {
                        b = f >> 2;
                        a = b + 1;
                    } else {
                        a = f >> 2;
                        b = a + 1;
                    }
                    if (info & 0x20000000) {
                        const UnkScale16* d = (const UnkScale16*)data;
                        fx32 x;
                        x = d[a].s;
                        out[0] = (d[b].s + (x + x * 2)) >> 2;
                        x = d[a].inv;
                        out[1] = (d[b].inv + (x + x * 2)) >> 2;
                    } else {
                        const UnkScale32* d = (const UnkScale32*)data;
                        fx32 x;
                        fx32 y;
                        y = d[b].s;
                        x = d[a].s;
                        out[0] = (fx32)(((fx64)x * 3 - -(fx64)y) >> 2);
                        x = d[a].inv;
                        out[1] = (fx32)(((fx64)x * 3 + d[b].inv) >> 2);
                    }
                    return;
                } else {
                    idx = f >> 2;
                    goto half;
                }
            } else {
                f >>= 2;
                goto direct;
            }
        }

    }

direct:
    if (info & 0x20000000) {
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
    if (info & 0x20000000) {
        const UnkScale16* d = (const UnkScale16*)data;
        out[0] = (d[idx].s + (d + idx + 1)->s) >> 1;
        out[1] = ((d + idx)->inv + (d + idx + 1)->inv) >> 1;
    } else {
        const UnkScale32* d = (const UnkScale32*)data;
        out[0] = (d[idx].s + (d + idx + 1)->s) >> 1;
        out[1] = ((d + idx)->inv + (d + idx + 1)->inv) >> 1;
    }
}
#else
asm void func_0206f33c(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    push {r3, r4, r5, r6, r7, lr}
    add r5, r0, #0x0
    ldr r0, [r2, #0x4]
    asr r6, r1, #0xc
    add r4, r3, r0
    mov r0, #0x3
    ldr r1, [r2, #0x0]
    lsl r0, r0, #0x1e
    tst r0, r1
    beq L_02083b50
    ldr r0, [pc, #0x12c]
    mov r2, #0x1
    and r0, r1
    lsl r2, r2, #0x1e
    lsr r0, r0, #0x10
    tst r2, r1
    beq L_02083aae
    mov r2, #0x1
    tst r2, r6
    beq L_02083aaa
    cmp r6, r0
    bls L_02083aa6
    lsr r0, r0, #0x1
    add r6, r0, #0x1
    b L_02083b50
L_02083aa6:
    lsr r2, r6, #0x1
    b L_02083b76
L_02083aaa:
    lsr r6, r6, #0x1
    b L_02083b50
L_02083aae:
    mov r2, #0x3
    and r2, r6
    beq L_02083b4e
    cmp r6, r0
    bls L_02083abe
    lsr r0, r0, #0x2
    add r6, r0, r2
    b L_02083b50
L_02083abe:
    mov r0, #0x1
    tst r0, r6
    beq L_02083b4a
    mov r0, #0x2
    tst r0, r6
    beq L_02083ad0
    lsr r2, r6, #0x2
    add r3, r2, #0x1
    b L_02083ad4
L_02083ad0:
    lsr r3, r6, #0x2
    add r2, r3, #0x1
L_02083ad4:
    mov r0, #0x2
    lsl r0, r0, #0x1c
    tst r0, r1
    beq L_02083b04
    lsl r1, r3, #0x2
    ldrsh r6, [r4, r1]
    lsl r0, r2, #0x2
    ldrsh r3, [r4, r0]
    lsl r2, r6, #0x1
    add r2, r6, r2
    add r2, r3, r2
    asr r2, r2, #0x2
    str r2, [r5, #0x0]
    add r2, r4, r1
    mov r1, #0x2
    ldrsh r2, [r2, r1]
    add r0, r4, r0
    ldrsh r1, [r0, r1]
    lsl r0, r2, #0x1
    add r0, r2, r0
    add r0, r1, r0
    asr r0, r0, #0x2
    str r0, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083b04:
    lsl r0, r3, #0x3
    lsl r7, r2, #0x3
    str r0, [sp, #0x0]
    ldr r0, [r4, r0]
    ldr r6, [r4, r7]
    asr r1, r0, #0x1f
    mov r2, #0x3
    mov r3, #0x0
    bl _ll_mul
    asr r2, r6, #0x1f
    add r3, r0, r6
    adc r1, r2
    lsl r0, r1, #0x1e
    lsr r1, r3, #0x2
    orr r1, r0
    ldr r0, [sp, #0x0]
    str r1, [r5, #0x0]
    add r0, r4, r0
    ldr r0, [r0, #0x4]
    mov r2, #0x3
    asr r1, r0, #0x1f
    mov r3, #0x0
    bl _ll_mul
    add r2, r4, r7
    ldr r3, [r2, #0x4]
    asr r2, r3, #0x1f
    add r3, r0, r3
    adc r1, r2
    lsl r0, r1, #0x1e
    lsr r1, r3, #0x2
    orr r1, r0
    str r1, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083b4a:
    lsr r2, r6, #0x2
    b L_02083b76
L_02083b4e:
    lsr r6, r6, #0x2
L_02083b50:
    mov r0, #0x2
    lsl r0, r0, #0x1c
    tst r0, r1
    beq L_02083b68
    lsl r1, r6, #0x2
    ldrsh r0, [r4, r1]
    add r1, r4, r1
    str r0, [r5, #0x0]
    mov r0, #0x2
    ldrsh r0, [r1, r0]
    str r0, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083b68:
    lsl r1, r6, #0x3
    ldr r0, [r4, r1]
    str r0, [r5, #0x0]
    add r0, r4, r1
    ldr r0, [r0, #0x4]
    str r0, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083b76:
    mov r0, #0x2
    lsl r0, r0, #0x1c
    tst r0, r1
    beq L_02083b9e
    lsl r0, r2, #0x2
    ldrsh r1, [r4, r0]
    add r2, r4, r0
    mov r0, #0x4
    ldrsh r0, [r2, r0]
    add r0, r1, r0
    asr r0, r0, #0x1
    str r0, [r5, #0x0]
    mov r0, #0x2
    ldrsh r1, [r2, r0]
    mov r0, #0x6
    ldrsh r0, [r2, r0]
    add r0, r1, r0
    asr r0, r0, #0x1
    str r0, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083b9e:
    lsl r0, r2, #0x3
    add r2, r4, r0
    ldr r1, [r4, r0]
    ldr r0, [r2, #0x8]
    add r0, r1, r0
    asr r0, r0, #0x1
    str r0, [r5, #0x0]
    ldr r1, [r2, #0x4]
    ldr r0, [r2, #0xc]
    add r0, r1, r0
    asr r0, r0, #0x1
    str r0, [r5, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083bb8:
    dcd 0x1fff0000
}
#endif

#pragma opt_propagation reset

// Gets a scale value pair of a frame (interpolated)
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_anm_jnt_pc.c
#elif defined(NONMATCHING)
/* same size, different order; not studied */
void func_0206f530(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res) {
    const void* data;
    u32 f;
    u32 info;
    u32 next;
    fx32 mul;
    int shift;
    fx32 s0, inv0, s1, inv1;

    f = (u32)(frame >> 12);
    data = (u8*)res + p[1];
    info = p[0];

    if (res->numFrame - 1 == frame >> 12) {
        if (info & 0xc0000000) {
            if (info & 0x40000000) {
                f = (f & 1) + (f >> 1);
            } else {
                f = (f & 3) + (f >> 2);
            }
        }

        if (res->flag & 2) {
            next = 0;
            goto step1;
        }

        if (info & 0x20000000) {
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

    if (info & 0xc0000000) {
        u32 lastInterp = (info & 0x1fff0000) >> 16;
        if (info & 0x40000000) {
            if (f >= lastInterp) {
                f = lastInterp >> 1;
                next = f + 1;
                goto step1;
            }
            f >>= 1;
            next = f + 1;
            frame &= 0x1fff;
            mul = 2;
            shift = 1;
        } else {
            if (f >= lastInterp) {
                f = (f & 3) + (f >> 2);
                next = f + 1;
                goto step1;
            }
            f >>= 2;
            next = f + 1;
            frame &= 0x3fff;
            mul = 4;
            shift = 2;
        }
    } else {
        next = f + 1;
    step1:
        frame &= 0xfff;
        mul = 1;
        shift = 0;
    }

    if (info & 0x20000000) {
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
    out[0] = (fx32)(s0 * mul + (((s1 - s0) * frame) >> 12)) >> shift;
    out[1] = (fx32)(inv0 * mul + (((inv1 - inv0) * frame) >> 12)) >> shift;
}
#else
asm void func_0206f530(fx32* out, fx32 frame, const u32* p, const UnkResJntAnm* res)
{
    push {r3, r4, r5, r6, r7, lr}
    add r4, r1, #0x0
    ldr r1, [r2, #0x4]
    ldr r5, [r2, #0x0]
    ldrh r2, [r3, #0x4]
    asr r6, r4, #0xc
    add r1, r3, r1
    sub r2, r2, #0x1
    cmp r6, r2
    bne L_02083c22
    mov r2, #0x3
    lsl r2, r2, #0x1e
    tst r2, r5
    beq L_02083bf2
    mov r2, #0x1
    lsl r2, r2, #0x1e
    tst r2, r5
    beq L_02083bea
    mov r7, #0x1
    lsr r2, r6, #0x1
    and r6, r7
    add r6, r2, r6
    b L_02083bf2
L_02083bea:
    mov r7, #0x3
    lsr r2, r6, #0x2
    and r6, r7
    add r6, r2, r6
L_02083bf2:
    ldr r2, [r3, #0x8]
    mov r3, #0x2
    tst r2, r3
    beq L_02083bfe
    mov r2, #0x0
    b L_02083c76
L_02083bfe:
    mov r2, #0x2
    lsl r2, r2, #0x1c
    tst r2, r5
    beq L_02083c14
    lsl r4, r6, #0x2
    ldrsh r2, [r1, r4]
    add r1, r1, r4
    str r2, [r0, #0x0]
    ldrsh r1, [r1, r3]
    str r1, [r0, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083c14:
    lsl r3, r6, #0x3
    ldr r2, [r1, r3]
    add r1, r1, r3
    str r2, [r0, #0x0]
    ldr r1, [r1, #0x4]
    str r1, [r0, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083c22:
    mov r2, #0x3
    lsl r2, r2, #0x1e
    tst r2, r5
    beq L_02083c74
    ldr r3, [pc, #0xb0]
    add r2, r5, #0x0
    mov r7, #0x1
    and r2, r3
    lsl r7, r7, #0x1e
    lsr r2, r2, #0x10
    tst r7, r5
    beq L_02083c54
    cmp r6, r2
    blo L_02083c44
    lsr r6, r2, #0x1
    add r2, r6, #0x1
    b L_02083c76
L_02083c44:
    lsr r3, r3, #0x10
    lsr r6, r6, #0x1
    and r3, r4
    mov ip, r3
    add r2, r6, #0x1
    mov r7, #0x2
    mov r3, #0x1
    b L_02083c80
L_02083c54:
    cmp r6, r2
    blo L_02083c64
    mov r2, #0x3
    lsr r3, r6, #0x2
    and r2, r6
    add r6, r3, r2
    add r2, r6, #0x1
    b L_02083c76
L_02083c64:
    ldr r3, [pc, #0x78]
    lsr r6, r6, #0x2
    and r3, r4
    mov ip, r3
    add r2, r6, #0x1
    mov r7, #0x4
    mov r3, #0x2
    b L_02083c80
L_02083c74:
    add r2, r6, #0x1
L_02083c76:
    ldr r3, [pc, #0x6c]
    mov r7, #0x1
    and r3, r4
    mov ip, r3
    mov r3, #0x0
L_02083c80:
    mov r4, #0x2
    lsl r4, r4, #0x1c
    tst r4, r5
    beq L_02083ca0
    lsl r4, r6, #0x2
    ldrsh r5, [r1, r4]
    lsl r2, r2, #0x2
    mov lr, r5
    add r5, r1, r4
    mov r4, #0x2
    ldrsh r4, [r5, r4]
    ldrsh r5, [r1, r2]
    add r2, r1, r2
    mov r1, #0x2
    ldrsh r2, [r2, r1]
    b L_02083cb2
L_02083ca0:
    lsl r4, r6, #0x3
    ldr r5, [r1, r4]
    lsl r2, r2, #0x3
    mov lr, r5
    add r4, r1, r4
    ldr r5, [r1, r2]
    add r1, r1, r2
    ldr r4, [r4, #0x4]
    ldr r2, [r1, #0x4]
L_02083cb2:
    mov r1, lr
    add r6, r1, #0x0
    mov r1, lr
    sub r5, r5, r1
    mov r1, ip
    mul r5, r1
    mul r6, r7
    asr r1, r5, #0xc
    add r1, r6, r1
    asr r1, r3
    str r1, [r0, #0x0]
    add r1, r4, #0x0
    sub r4, r2, r4
    mov r2, ip
    mul r4, r2
    mul r1, r7
    asr r2, r4, #0xc
    add r1, r1, r2
    asr r1, r3
    str r1, [r0, #0x4]
    pop {r3, r4, r5, r6, r7, pc}
L_02083cdc:
    dcd 0x1fff0000
L_02083ce0:
    dcd 0x3fff
L_02083ce4:
    dcd 0xfff
}
#endif
#pragma thumb reset
