// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_sbc.c, compiled as Thumb as in DQV
#define func_02061f80 func_02088d68
#define data_0210d190 NNS_G3dRSOnGlb
#include "g3d_internal.h"
#pragma thumb on

/* DQV's NitroSystem checks every lookup for NULL and the index (as in g3d_mdl.c) */
static inline void* GetResDataByIdxSafe(const NNSG3dResDict* dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        UnkResDictEntryHeader* p = (UnkResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
        return (void*)((u8*)&p->data[0] + p->sizeUnit * idx);
    }
    return NULL;
}

static inline NNSG3dResMatData* GetMatDataByIdxSafe(const NNSG3dResMat* mat, u32 idx) {
    if (mat != NULL) {
        const u32* p = (const u32*)GetResDataByIdxSafe(&mat->dict, idx);
        if (p != NULL) {
            return (NNSG3dResMatData*)((u8*)mat + *p);
        }
    }
    return NULL;
}

static inline NNSG3dResShpData* GetShpDataByIdxSafe(const NNSG3dResShp* shp, u32 idx) {
    if (shp != NULL) {
        const u32* p = (const u32*)GetResDataByIdxSafe(&shp->dict, idx);
        if (p != NULL) {
            return (NNSG3dResShpData*)((u8*)shp + *p);
        }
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

// Billboard command block: ops, mode params, 4x3 matrix and scale
typedef struct UnkBBCmd {
    u32 op;        // 0x00
    u32 param[2];  // 0x04
    MtxFx43 mtx;   // 0x0C
    VecFx32 scale; // 0x3C
} UnkBBCmd;

void func_0206bcc0(NNSG3dRS* rs, u32 opt, const NNSG3dResMatData* mat, u32 idxMat);
void func_0206c198(NNSG3dRS* rs, u32 opt, const NNSG3dResShpData* shp, u32 idxShp);

// TEXIMAGE_PARAM (0x2a) command + parameter sent by the projection map / environment map commands
static u32 data_020c3e5c[2] = {0x2a, 0};
static u32 data_020c3e64[2] = {0x2a, 0};
// material / shape drawing functions indexed by item tag
UnkMatFunc data_020c3e6c[4] = {func_0206bcc0};
UnkShpFunc data_020c3e7c[4] = {func_0206c198};
// projection map texture matrix
static MtxFx44 data_020c3e8c = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10000, 0, 0, 0, 0, 0x10000};
// billboard command blocks
static UnkBBCmd data_020c3ecc = {0x1b171012, {1, 2}, {0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0}, {0, 0, 0}};
static UnkBBCmd data_020c3f14 = {0x1b171012, {1, 2}, {0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0}, {0, 0, 0}};

// mask per 3-bit material flag field value
static const u32 data_020ba5c0[8] = {0x00000000, 0x00007fff, 0x7fff0000, 0x7fff7fff,
                                     0x00008000, 0x0000ffff, 0x7fff8000, 0x7fffffff};
// for each pivot index the 4 other matrix elements set by a pivot-compressed rotation
static const u8 data_020ba5e0[9][4] = {{4, 5, 7, 8}, {3, 5, 6, 8}, {3, 4, 6, 7}, {1, 2, 7, 8}, {0, 2, 6, 8},
                                       {0, 1, 6, 7}, {1, 2, 4, 5}, {0, 2, 3, 5}, {0, 1, 3, 4}};

typedef struct UnkEvpMtx {
    MtxFx43 m;    // 0x00
    MtxFx33 invN; // 0x30
} UnkEvpMtx;


void G3d_SBCRender_NOP(NNSG3dRS* rs, u32 opt) {
    if (rs->cbVecFunc[0]) {
        rs->cbVecFunc[0](rs);
    }
    rs->c++;
}

void G3d_SBCRender_END(NNSG3dRS* rs, u32 opt) {
    if (rs->cbVecFunc[1]) {
        rs->cbVecFunc[1](rs);
    }
    rs->flag |= 0x20;
}

// NODE: visibility of a node
void func_0206ba78(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200)) {
        u32 timing;
        BOOL cbFlag;
        u32 nodeID;

        rs->currentNode = rs->c[1];
        nodeID = *(volatile u8*)&rs->currentNode;  /* DQV reads it back */
        rs->flag |= 4;
        rs->pVisAnmResult = &rs->tmpVisAnmResult;

        cbFlag = CallBackCheck_A(rs, 2, &timing);
        if (!cbFlag) {
            NNSG3dRenderObj* obj = rs->pRenderObj;
            if (!obj->anmVis || !(obj->hintVisAnmExist[nodeID >> 5] & (1 << (nodeID & 0x1f))) ||
                !obj->funcBlendVis(rs->pVisAnmResult, obj->anmVis, nodeID)) {
                rs->pVisAnmResult->isVisible = rs->c[2] & 1;
            }
        }

        cbFlag = CallBackCheck_B(rs, 2, &timing);
        if (!cbFlag) {
            if (rs->pVisAnmResult->isVisible) {
                rs->flag |= 1;
            } else {
                rs->flag &= ~1;
            }
        }

        CallBackCheck_C(rs, 2, timing);
    }
    rs->c += 3;
}

// MTX: restores a matrix from the matrix stack
void func_0206bbf4(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200) && (rs->flag & 1)) {
        u32 timing;
        BOOL cbFlag;

        cbFlag = CallBackCheck_A(rs, 3, &timing);
        if (!cbFlag) {
            u32 arg = rs->c[1];
            if (!(rs->flag & 0x100)) {
                func_0206de34(0x14, &arg, 1);
            }
        }
        CallBackCheck_C(rs, 3, timing);
    }
    rs->c += 2;
}

// Default material setup
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_sbc_pc.c
#elif defined(NONMATCHING)
/* DQV keeps mat in r6 and idxMat in r7 (ours swapped) */
void func_0206bcc0(NNSG3dRS* rs, u32 opt, const NNSG3dResMatData* mat, u32 idxMat) {
    u32 timing;
    BOOL cbFlag;
    NNSG3dMatAnmResult* pResult;

    rs->currentMat = idxMat;
    rs->flag |= 8;
    rs->pMatAnmResult = &rs->tmpMatAnmResult;

    cbFlag = CallBackCheck_A(rs, 4, &timing);
    if (!cbFlag) {
        NNSG3dMatAnmResult* matCache = rs->pRenderObj->recMatAnm;

        if (matCache && !(rs->flag & 0x80)) {
            pResult = &matCache[idxMat];
        } else if ((opt == 0x20 || opt == 0x40) && (rs->isMatCached[idxMat >> 5] & (1 << (idxMat & 0x1f)))) {
            if (matCache) {
                pResult = &matCache[idxMat];
            } else {
                pResult = &data_0210d190.matCache[idxMat];
            }
        } else {
            NNSG3dRenderObj* obj;

            if (matCache) {
                rs->isMatCached[idxMat >> 5] |= 1 << (idxMat & 0x1f);
                pResult = &rs->pRenderObj->recMatAnm[idxMat];
            } else if (opt == 0x40) {
                rs->isMatCached[idxMat >> 5] |= 1 << (idxMat & 0x1f);
                pResult = &data_0210d190.matCache[idxMat];
            } else {
                pResult = &rs->tmpMatAnmResult;
            }

            pResult->flag = 0;
            if (GetMatDataByIdxSafe(rs->pResMat, idxMat)->flag & 0x20) {
                pResult->flag |= 0x20;
            }

            {
                u32 mask = data_020ba5c0[(mat->flag >> 6) & 7];
                pResult->prmMatColor0 = (data_0210cf28.prmMatColor0 & ~mask) | (mat->diffAmb & mask);
            }
            {
                u32 mask = data_020ba5c0[(mat->flag >> 9) & 7];
                pResult->prmMatColor1 = (data_0210cf28.prmMatColor1 & ~mask) | (mat->specEmi & mask);
            }
            pResult->prmPolygonAttr = (data_0210cf28.prmPolygonAttr & ~mat->polyAttrMask) | (mat->polyAttr & mat->polyAttrMask);
            pResult->prmTexImage = mat->texImageParam;
            pResult->prmTexPltt = mat->texPlttBase;

            if (mat->flag & 1) {
                const fx32* p = (const fx32*)mat->texMtx;

                if (!(mat->flag & 2)) {
                    pResult->scaleS = p[0];
                    pResult->scaleT = p[1];
                    p += 2;
                } else {
                    pResult->flag |= 1;
                }

                if (!(mat->flag & 4)) {
                    pResult->rotSin = ((const fx16*)p)[0];
                    pResult->rotCos = ((const fx16*)p)[1];
                    p++;
                } else {
                    pResult->flag |= 2;
                }

                if (!(mat->flag & 8)) {
                    pResult->transS = p[0];
                    pResult->transT = p[1];
                } else {
                    pResult->flag |= 4;
                }
                pResult->flag |= 8;
            }

            obj = rs->pRenderObj;
            if (obj->anmMat && (obj->hintMatAnmExist[idxMat >> 5] & (1 << (idxMat & 0x1f)))) {
                obj->funcBlendMat(pResult, obj->anmMat, idxMat);
            }

            if (pResult->flag & 0x18) {
                pResult->origWidth = mat->origWidth;
                pResult->origHeight = mat->origHeight;
                pResult->magW = mat->magW;
                pResult->magH = mat->magH;
            }
        }
        rs->pMatAnmResult = pResult;
    }

    cbFlag = CallBackCheck_B(rs, 4, &timing);
    if (!cbFlag) {
        NNSG3dMatAnmResult* r = rs->pMatAnmResult;
        if (r->prmPolygonAttr & 0x1f0000) {
            if (r->flag & 0x20) {
                r->prmPolygonAttr &= ~0x1f0000;
            }
            rs->flag &= ~2;
            if (!(rs->flag & 0x100)) {
                u32 cmd[7];
                cmd[0] = 0x293130;
                cmd[1] = r->prmMatColor0;
                cmd[2] = r->prmMatColor1;
                cmd[3] = r->prmPolygonAttr;
                cmd[4] = 0x2b2a;
                cmd[5] = r->prmTexImage;
                cmd[6] = r->prmTexPltt;
                func_0206de34(cmd[0], &cmd[1], 6);
                if (r->flag & 0x18) {
                    rs->funcTexMtx(r);
                }
            }
        } else {
            rs->flag |= 2;
        }
    }
    CallBackCheck_C(rs, 4, timing);
}
#else
asm void func_0206bcc0(NNSG3dRS* rs, u32 opt, const NNSG3dResMatData* mat, u32 idxMat)
{
    push {r3, r4, r5, r6, r7, lr}
    sub sp, #0x20
    add r5, r0, #0x0
    add r7, r3, #0x0
    add r0, #0xad
    strb r7, [r0, #0x0]
    add r4, r1, #0x0
    ldr r1, [r5, #0x8]
    mov r0, #0x8
    orr r0, r1
    str r0, [r5, #0x8]
    add r1, r5, #0x0
    add r0, r5, #0x0
    add r1, #0xf4
    add r0, #0xb0
    str r1, [r0, #0x0]
    ldr r0, [r5, #0x1c]
    add r6, r2, #0x0
    cmp r0, #0x0
    beq L_02081016
    add r0, r5, #0x0
    add r0, #0x90
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x0]
    b L_0208101a
L_02081016:
    mov r0, #0x0
    str r0, [sp, #0x0]
L_0208101a:
    ldr r0, [sp, #0x0]
    cmp r0, #0x1
    bne L_0208104a
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x1c]
    add r0, r5, #0x0
    blx r1
    ldr r0, [r5, #0x1c]
    cmp r0, #0x0
    beq L_0208103e
    add r0, r5, #0x0
    add r0, #0x90
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x0]
    b L_02081042
L_0208103e:
    mov r0, #0x0
    str r0, [sp, #0x0]
L_02081042:
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    and r0, r1
    b L_0208104c
L_0208104a:
    mov r0, #0x0
L_0208104c:
    cmp r0, #0x0
    beq L_02081052
    b L_0208122e
L_02081052:
    ldr r0, [r5, #0x4]
    ldr r0, [r0, #0x38]
    cmp r0, #0x0
    beq L_0208106a
    ldr r2, [r5, #0x8]
    mov r1, #0x80
    tst r1, r2
    bne L_0208106a
    mov r1, #0x38
    mul r1, r7
    add r4, r0, r1
    b L_02081228
L_0208106a:
    cmp r4, #0x20
    beq L_02081072
    cmp r4, #0x40
    bne L_0208109e
L_02081072:
    mov r1, #0x1f
    mov r2, #0x1
    and r1, r7
    lsl r2, r1
    lsr r1, r7, #0x5
    lsl r1, r1, #0x2
    add r1, r5, r1
    add r1, #0xbc
    ldr r1, [r1, #0x0]
    tst r1, r2
    beq L_0208109e
    cmp r0, #0x0
    beq L_02081094
    mov r1, #0x38
    mul r1, r7
    add r4, r0, r1
    b L_02081228
L_02081094:
    mov r0, #0x38
    ldr r1, [pc, #0x254]
    mul r0, r7
    add r4, r1, r0
    b L_02081228
L_0208109e:
    cmp r0, #0x0
    beq L_020810c6
    add r3, r5, #0x0
    lsr r0, r7, #0x5
    lsl r2, r0, #0x2
    add r3, #0xbc
    mov r0, #0x1f
    ldr r4, [r3, r2]
    mov r1, #0x1
    and r0, r7
    lsl r1, r0
    add r0, r4, #0x0
    orr r0, r1
    str r0, [r3, r2]
    ldr r0, [r5, #0x4]
    ldr r1, [r0, #0x38]
    mov r0, #0x38
    mul r0, r7
    add r4, r1, r0
    b L_020810f0
L_020810c6:
    cmp r4, #0x40
    bne L_020810ec
    add r3, r5, #0x0
    lsr r0, r7, #0x5
    lsl r2, r0, #0x2
    add r3, #0xbc
    mov r0, #0x1f
    ldr r4, [r3, r2]
    mov r1, #0x1
    and r0, r7
    lsl r1, r0
    add r0, r4, #0x0
    orr r0, r1
    str r0, [r3, r2]
    mov r0, #0x38
    ldr r1, [pc, #0x204]
    mul r0, r7
    add r4, r1, r0
    b L_020810f0
L_020810ec:
    add r4, r5, #0x0
    add r4, #0xf4
L_020810f0:
    mov r0, #0x0
    str r0, [r4, #0x0]
    add r0, r5, #0x0
    add r0, #0xd8
    ldr r1, [r0, #0x0]
    cmp r1, #0x0
    beq L_02081128
    add r0, r1, #0x4
    beq L_0208111c
    ldrb r2, [r1, #0x5]
    cmp r7, r2
    bhs L_0208111c
    ldrh r3, [r1, #0xa]
    add r2, r0, r3
    ldrh r0, [r0, r3]
    add r2, r2, #0x4
    mov ip, r2
    add r2, r0, #0x0
    mul r2, r7
    mov r0, ip
    add r0, r0, r2
    b L_0208111e
L_0208111c:
    mov r0, #0x0
L_0208111e:
    cmp r0, #0x0
    beq L_02081128
    ldr r0, [r0, #0x0]
    add r0, r1, r0
    b L_0208112a
L_02081128:
    mov r0, #0x0
L_0208112a:
    ldrh r1, [r0, #0x1e]
    mov r0, #0x20
    tst r1, r0
    beq L_02081138
    ldr r1, [r4, #0x0]
    orr r0, r1
    str r0, [r4, #0x0]
L_02081138:
    ldrh r0, [r6, #0x1e]
    ldr r3, [pc, #0x1b4]
    asr r0, r0, #0x6
    lsl r0, r0, #0x1d
    lsr r1, r0, #0x1b
    ldr r0, [pc, #0x1b0]
    ldr r2, [r3, #0x14]
    ldr r0, [r0, r1]
    ldr r1, [r6, #0x4]
    bic r2, r0
    and r0, r1
    orr r0, r2
    str r0, [r4, #0x4]
    ldrh r0, [r6, #0x1e]
    ldr r2, [r3, #0x18]
    asr r0, r0, #0x9
    lsl r0, r0, #0x1d
    lsr r1, r0, #0x1b
    ldr r0, [pc, #0x194]
    ldr r0, [r0, r1]
    ldr r1, [r6, #0x8]
    bic r2, r0
    and r0, r1
    orr r0, r2
    str r0, [r4, #0x8]
    ldr r1, [r6, #0x10]
    ldr r2, [r3, #0x1c]
    mvn r0, r1
    and r0, r2
    ldr r2, [r6, #0xc]
    mov r3, #0x1
    and r1, r2
    orr r0, r1
    str r0, [r4, #0xc]
    ldr r0, [r6, #0x14]
    str r0, [r4, #0x10]
    ldrh r0, [r6, #0x1c]
    str r0, [r4, #0x14]
    ldrh r1, [r6, #0x1e]
    add r0, r1, #0x0
    tst r0, r3
    beq L_020811ea
    add r2, r6, #0x0
    mov r0, #0x2
    add r2, #0x2c
    tst r0, r1
    bne L_020811a2
    ldr r0, [r2, #0x0]
    str r0, [r4, #0x18]
    ldr r0, [r2, #0x4]
    add r2, #0x8
    str r0, [r4, #0x1c]
    b L_020811a8
L_020811a2:
    ldr r0, [r4, #0x0]
    orr r0, r3
    str r0, [r4, #0x0]
L_020811a8:
    ldrh r1, [r6, #0x1e]
    mov r0, #0x4
    tst r0, r1
    bne L_020811c0
    mov r0, #0x0
    ldrsh r0, [r2, r0]
    strh r0, [r4, #0x20]
    mov r0, #0x2
    ldrsh r0, [r2, r0]
    add r2, r2, #0x4
    strh r0, [r4, #0x22]
    b L_020811c8
L_020811c0:
    ldr r1, [r4, #0x0]
    mov r0, #0x2
    orr r0, r1
    str r0, [r4, #0x0]
L_020811c8:
    ldrh r1, [r6, #0x1e]
    mov r0, #0x8
    tst r0, r1
    bne L_020811da
    ldr r0, [r2, #0x0]
    str r0, [r4, #0x24]
    ldr r0, [r2, #0x4]
    str r0, [r4, #0x28]
    b L_020811e2
L_020811da:
    ldr r1, [r4, #0x0]
    mov r0, #0x4
    orr r0, r1
    str r0, [r4, #0x0]
L_020811e2:
    ldr r1, [r4, #0x0]
    mov r0, #0x8
    orr r0, r1
    str r0, [r4, #0x0]
L_020811ea:
    ldr r3, [r5, #0x4]
    ldr r2, [r3, #0x8]
    cmp r2, #0x0
    beq L_02081210
    mov r0, #0x1f
    and r0, r7
    mov r1, #0x1
    lsl r1, r0
    lsr r0, r7, #0x5
    lsl r0, r0, #0x2
    add r0, r3, r0
    ldr r0, [r0, #0x3c]
    tst r0, r1
    beq L_02081210
    ldr r3, [r3, #0xc]
    add r1, r2, #0x0
    add r0, r4, #0x0
    add r2, r7, #0x0
    blx r3
L_02081210:
    ldr r1, [r4, #0x0]
    mov r0, #0x18
    tst r0, r1
    beq L_02081228
    ldrh r0, [r6, #0x20]
    strh r0, [r4, #0x2c]
    ldrh r0, [r6, #0x22]
    strh r0, [r4, #0x2e]
    ldr r0, [r6, #0x24]
    str r0, [r4, #0x30]
    ldr r0, [r6, #0x28]
    str r0, [r4, #0x34]
L_02081228:
    add r0, r5, #0x0
    add r0, #0xb0
    str r4, [r0, #0x0]
L_0208122e:
    ldr r0, [sp, #0x0]
    cmp r0, #0x2
    bne L_0208125e
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x1c]
    add r0, r5, #0x0
    blx r1
    ldr r0, [r5, #0x1c]
    cmp r0, #0x0
    beq L_02081252
    add r0, r5, #0x0
    add r0, #0x90
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x0]
    b L_02081256
L_02081252:
    mov r0, #0x0
    str r0, [sp, #0x0]
L_02081256:
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    and r0, r1
    b L_02081260
L_0208125e:
    mov r0, #0x0
L_02081260:
    cmp r0, #0x0
    bne L_020812d2
    add r0, r5, #0x0
    add r0, #0xb0
    ldr r4, [r0, #0x0]
    mov r1, #0x1f
    ldr r0, [r4, #0xc]
    lsl r1, r1, #0x10
    tst r1, r0
    beq L_020812ca
    ldr r2, [r4, #0x0]
    mov r1, #0x20
    tst r1, r2
    beq L_02081282
    ldr r1, [pc, #0x78]
    and r0, r1
    str r0, [r4, #0xc]
L_02081282:
    ldr r1, [r5, #0x8]
    mov r0, #0x2
    bic r1, r0
    mov r0, #0x1
    lsl r0, r0, #0x8
    str r1, [r5, #0x8]
    tst r0, r1
    bne L_020812d2
    ldr r0, [pc, #0x68]
    mov r2, #0x6
    str r0, [sp, #0x4]
    ldr r1, [r4, #0x4]
    str r1, [sp, #0x8]
    ldr r1, [r4, #0x8]
    str r1, [sp, #0xc]
    ldr r1, [r4, #0xc]
    str r1, [sp, #0x10]
    ldr r1, [pc, #0x58]
    str r1, [sp, #0x14]
    ldr r1, [r4, #0x10]
    str r1, [sp, #0x18]
    ldr r1, [r4, #0x14]
    str r1, [sp, #0x1c]
    add r1, sp, #0x8
    bl func_0206de34
    ldr r1, [r4, #0x0]
    mov r0, #0x18
    tst r0, r1
    beq L_020812d2
    add r1, r5, #0x0
    add r1, #0xf0
    ldr r1, [r1, #0x0]
    add r0, r4, #0x0
    blx r1
    b L_020812d2
L_020812ca:
    ldr r1, [r5, #0x8]
    mov r0, #0x2
    orr r0, r1
    str r0, [r5, #0x8]
L_020812d2:
    ldr r0, [sp, #0x0]
    cmp r0, #0x3
    bne L_020812e6
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x1c]
    add r0, r5, #0x0
    blx r1
L_020812e6:
    add sp, #0x20
    pop {r3, r4, r5, r6, r7, pc}
    mov r8, r8
L_020812ec:
    dcd NNS_G3dRSOnGlb
L_020812f0:
    dcd data_0210cf28+0x80
L_020812f4:
    dcd data_020ba5c0
L_020812f8:
    dcd 0xffe0ffff
L_020812fc:
    dcd 0x293130
L_02081300:
    dcd 0x2b2a
}
#endif

// MAT: material command
void func_0206c118(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200)) {
        u32 matID = rs->c[1];
        if ((rs->flag & 1) || !(rs->flag & 8) || matID != rs->currentMat) {
            NNSG3dResMatData* mat = GetMatDataByIdxSafe(rs->pResMat, matID);
            data_020c3e6c[mat->itemTag](rs, opt, mat, matID);
        }
    }
    rs->c += 2;
}

// Default shape drawing
void func_0206c198(NNSG3dRS* rs, u32 opt, const NNSG3dResShpData* shp, u32 idxShp) {
    u32 timing;
    BOOL cbFlag;

    cbFlag = CallBackCheck_A(rs, 5, &timing);
    if (!cbFlag && !(rs->flag & 0x100)) {
        func_0206dd80((const u32*)((u8*)shp + shp->ofsDL), shp->sizeDL);
    }
    CallBackCheck_B(rs, 5, &timing);
    CallBackCheck_C(rs, 5, timing);
}

// SHP: shape command
void func_0206c26c(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200) && (rs->flag & 1) && !(rs->flag & 2)) {
        u32 shpID = rs->c[1];
        NNSG3dResShpData* shp = GetShpDataByIdxSafe(rs->pResShp, shpID);
        data_020c3e7c[shp->itemTag](rs, opt, shp, shpID);
    }
    rs->c += 2;
}

// NODEDESC: calculates the matrix of a node
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_sbc_pc.c
#elif defined(NONMATCHING)
/* DQV keeps opt on the stack; 8 bytes shorter; not studied */
void func_0206c2d8(NNSG3dRS* rs, u32 opt) {
    u32 cmdLen = 4;
    u32 idxNode = rs->c[1];
    u32 timing;
    BOOL cbFlag;

    rs->currentNodeDesc = idxNode;
    rs->flag |= 0x10;

    if (rs->flag & 0x400) {
        if (opt == 0x40 || opt == 0x60) {
            cmdLen++;
        }
        if (opt == 0x20 || opt == 0x60) {
            cmdLen++;
            if (!(rs->flag & 0x100)) {
                u32 arg = rs->c[4];
                func_0206de34(0x14, &arg, 1);
            }
        }
        rs->c += cmdLen;
        return;
    }

    if (opt == 0x40 || opt == 0x60) {
        u32 arg;
        if (opt == 0x40) {
            arg = rs->c[4];
        } else {
            arg = rs->c[5];
        }
        cmdLen++;
        if (!(rs->flag & 0x100)) {
            func_0206de34(0x14, &arg, 1);
        }
    }

    rs->pJntAnmResult = &rs->tmpJntAnmResult;
    cbFlag = CallBackCheck_A(rs, 6, &timing);
    if (!cbFlag) {
        NNSG3dJntAnmResult* pResult;
        BOOL done;

        if (rs->pRenderObj->recJntAnm) {
            pResult = &rs->pRenderObj->recJntAnm[idxNode];
            done = (rs->flag & 0x80) ? FALSE : TRUE;
        } else {
            pResult = &rs->tmpJntAnmResult;
            done = FALSE;
        }

        if (!done) {
            NNSG3dRenderObj* obj;
            pResult->flag = 0;
            obj = rs->pRenderObj;
            if (!obj->anmJnt || !obj->funcBlendJnt(pResult, obj->anmJnt, idxNode)) {
                UnkResNodeData* nd = GetNodeDataByIdxSafe(rs->pResNodeInfo, idxNode);
                const fx32* p = (const fx32*)(nd + 1);

                if (nd->flag & 1) {
                    pResult->flag |= 4;
                } else {
                    pResult->trans.x = *p++;
                    pResult->trans.y = *p++;
                    pResult->trans.z = *p++;
                }

                if (nd->flag & 2) {
                    pResult->flag |= 2;
                } else if (nd->flag & 8) {
                    u32 idxPivot = (nd->flag & 0xf0) >> 4;
                    fx32 B, A;

                    A = ((const fx16*)p)[0];
                    B = ((const fx16*)p)[1];

                    MI_CpuClear24(&pResult->rot);
                    ((fx32*)&pResult->rot)[idxPivot] = (nd->flag & 0x100) ? -FX32_ONE : FX32_ONE;
                    ((fx32*)&pResult->rot)[data_020ba5e0[idxPivot][0]] = A;
                    ((fx32*)&pResult->rot)[data_020ba5e0[idxPivot][1]] = B;
                    ((fx32*)&pResult->rot)[data_020ba5e0[idxPivot][2]] = (nd->flag & 0x200) ? -B : B;
                    ((fx32*)&pResult->rot)[data_020ba5e0[idxPivot][3]] = (nd->flag & 0x400) ? -A : A;
                    p++;
                } else {
                    const fx16* q = (const fx16*)p;
                    pResult->rot._00 = nd->_00;
                    pResult->rot._01 = q[0];
                    pResult->rot._02 = q[1];
                    pResult->rot._10 = q[2];
                    pResult->rot._11 = q[3];
                    pResult->rot._12 = q[4];
                    pResult->rot._20 = q[5];
                    pResult->rot._21 = q[6];
                    pResult->rot._22 = q[7];
                    p += 4;
                }

                rs->funcJntScale(pResult, p, rs->c, nd->flag);
            }
        }
        rs->pJntAnmResult = pResult;
    }

    cbFlag = CallBackCheck_B(rs, 6, &timing);
    if (!cbFlag && !(rs->flag & 0x100)) {
        rs->funcJntMtx(rs->pJntAnmResult);
    }
    rs->pJntAnmResult = NULL;

    cbFlag = CallBackCheck_C(rs, 6, timing);
    if (opt == 0x20 || opt == 0x60) {
        cmdLen++;
        if (!cbFlag && !(rs->flag & 0x100)) {
            u32 arg = rs->c[4];
            func_0206de34(0x13, &arg, 1);
        }
    }
    rs->c += cmdLen;
}
#else
asm void func_0206c2d8(NNSG3dRS* rs, u32 opt)
{
    push {r4, r5, r6, r7, lr}
    sub sp, #0x24
    add r5, r0, #0x0
    mov r0, #0x4
    str r0, [sp, #0x14]
    ldr r0, [r5, #0x0]
    str r1, [sp, #0x0]
    ldrb r6, [r0, #0x1]
    add r0, r5, #0x0
    add r0, #0xae
    strb r6, [r0, #0x0]
    ldr r0, [r5, #0x8]
    mov r1, #0x10
    orr r0, r1
    lsl r1, r1, #0x6
    str r0, [r5, #0x8]
    tst r1, r0
    beq L_020814d8
    ldr r1, [sp, #0x0]
    cmp r1, #0x40
    beq L_0208149e
    cmp r1, #0x60
    bne L_020814a4
L_0208149e:
    ldr r1, [sp, #0x14]
    add r1, r1, #0x1
    str r1, [sp, #0x14]
L_020814a4:
    ldr r1, [sp, #0x0]
    cmp r1, #0x20
    beq L_020814ae
    cmp r1, #0x60
    bne L_020814cc
L_020814ae:
    ldr r1, [sp, #0x14]
    add r1, r1, #0x1
    str r1, [sp, #0x14]
    mov r1, #0x1
    lsl r1, r1, #0x8
    tst r0, r1
    bne L_020814cc
    ldr r0, [r5, #0x0]
    add r1, sp, #0x20
    ldrb r0, [r0, #0x4]
    mov r2, #0x1
    str r0, [sp, #0x20]
    mov r0, #0x14
    bl func_0206de34
L_020814cc:
    ldr r0, [sp, #0x14]
    ldr r1, [r5, #0x0]
    add sp, #0x24
    add r0, r1, r0
    str r0, [r5, #0x0]
    pop {r4, r5, r6, r7, pc}
L_020814d8:
    ldr r0, [sp, #0x0]
    cmp r0, #0x40
    beq L_020814e2
    cmp r0, #0x60
    bne L_0208150e
L_020814e2:
    ldr r0, [sp, #0x14]
    add r0, r0, #0x1
    str r0, [sp, #0x14]
    ldr r0, [sp, #0x0]
    cmp r0, #0x40
    ldr r0, [r5, #0x0]
    bne L_020814f6
    ldrb r0, [r0, #0x4]
    str r0, [sp, #0x1c]
    b L_020814fa
L_020814f6:
    ldrb r0, [r0, #0x5]
    str r0, [sp, #0x1c]
L_020814fa:
    mov r0, #0x1
    ldr r1, [r5, #0x8]
    lsl r0, r0, #0x8
    tst r0, r1
    bne L_0208150e
    mov r0, #0x14
    add r1, sp, #0x1c
    mov r2, #0x1
    bl func_0206de34
L_0208150e:
    mov r0, #0x4b
    lsl r0, r0, #0x2
    add r1, r5, r0
    add r0, r5, #0x0
    add r0, #0xb4
    str r1, [r0, #0x0]
    ldr r0, [r5, #0x24]
    cmp r0, #0x0
    beq L_0208152a
    add r0, r5, #0x0
    add r0, #0x92
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x4]
    b L_0208152e
L_0208152a:
    mov r0, #0x0
    str r0, [sp, #0x4]
L_0208152e:
    ldr r0, [sp, #0x4]
    cmp r0, #0x1
    bne L_0208155e
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x24]
    add r0, r5, #0x0
    blx r1
    ldr r0, [r5, #0x24]
    cmp r0, #0x0
    beq L_02081552
    add r0, r5, #0x0
    add r0, #0x92
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x4]
    b L_02081556
L_02081552:
    mov r0, #0x0
    str r0, [sp, #0x4]
L_02081556:
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    and r0, r1
    b L_02081560
L_0208155e:
    mov r0, #0x0
L_02081560:
    cmp r0, #0x0
    beq L_02081566
    b L_020816e4
L_02081566:
    ldr r0, [r5, #0x4]
    ldr r1, [r0, #0x34]
    cmp r1, #0x0
    beq L_02081584
    mov r0, #0x58
    mul r0, r6
    add r4, r1, r0
    ldr r1, [r5, #0x8]
    mov r0, #0x80
    tst r0, r1
    bne L_02081580
    mov r1, #0x1
    b L_0208158c
L_02081580:
    mov r1, #0x0
    b L_0208158c
L_02081584:
    mov r0, #0x4b
    lsl r0, r0, #0x2
    mov r1, #0x0
    add r4, r5, r0
L_0208158c:
    cmp r1, #0x0
    bne L_020815a8
    mov r0, #0x0
    str r0, [r4, #0x0]
    ldr r3, [r5, #0x4]
    ldr r1, [r3, #0x10]
    cmp r1, #0x0
    beq L_020815aa
    ldr r3, [r3, #0x14]
    add r0, r4, #0x0
    add r2, r6, #0x0
    blx r3
    cmp r0, #0x0
    beq L_020815aa
L_020815a8:
    b L_020816de
L_020815aa:
    add r0, r5, #0x0
    add r0, #0xd4
    ldr r0, [r0, #0x0]
    cmp r0, #0x0
    beq L_020815d8
    beq L_020815cc
    ldrb r1, [r0, #0x1]
    cmp r6, r1
    bhs L_020815cc
    ldrh r1, [r0, #0x6]
    add r2, r0, r1
    ldrh r1, [r0, r1]
    add r3, r2, #0x4
    add r2, r1, #0x0
    mul r2, r6
    add r1, r3, r2
    b L_020815ce
L_020815cc:
    mov r1, #0x0
L_020815ce:
    cmp r1, #0x0
    beq L_020815d8
    ldr r1, [r1, #0x0]
    add r7, r0, r1
    b L_020815da
L_020815d8:
    mov r7, #0x0
L_020815da:
    ldrh r1, [r7, #0x0]
    mov r0, #0x1
    add r6, r7, #0x4
    tst r0, r1
    beq L_020815ee
    ldr r1, [r4, #0x0]
    mov r0, #0x4
    orr r0, r1
    str r0, [r4, #0x0]
    b L_020815fc
L_020815ee:
    ldr r0, [r6, #0x0]
    str r0, [r4, #0x4c]
    ldr r0, [r6, #0x4]
    str r0, [r4, #0x50]
    ldr r0, [r6, #0x8]
    add r6, #0xc
    str r0, [r4, #0x54]
L_020815fc:
    ldrh r2, [r7, #0x0]
    mov r0, #0x2
    add r1, r2, #0x0
    tst r1, r0
    beq L_0208160e
    ldr r1, [r4, #0x0]
    orr r0, r1
    str r0, [r4, #0x0]
    b L_020816ce
L_0208160e:
    mov r3, #0x8
    add r1, r2, #0x0
    tst r1, r3
    beq L_0208169c
    ldrsh r0, [r6, r0]
    mov r1, #0x0
    ldrsh r1, [r6, r1]
    str r0, [sp, #0xc]
    mov r0, #0xf0
    and r0, r2
    asr r0, r0, #0x4
    str r0, [sp, #0x10]
    add r0, r4, #0x0
    add r0, #0x28
    str r1, [sp, #0x8]
    bl MI_CpuClear24
    mov r0, #0x1
    ldrh r1, [r7, #0x0]
    lsl r0, r0, #0x8
    tst r1, r0
    beq L_0208163e
    ldr r1, [pc, #0x154]
    b L_02081640
L_0208163e:
    lsl r1, r0, #0x4
L_02081640:
    ldr r0, [sp, #0x10]
    lsl r0, r0, #0x2
    add r2, r4, r0
    str r1, [r2, #0x28]
    ldr r1, [pc, #0x148]
    ldrb r1, [r1, r0]
    lsl r1, r1, #0x2
    add r2, r4, r1
    ldr r1, [sp, #0x8]
    str r1, [r2, #0x28]
    ldr r1, [pc, #0x140]
    ldrb r1, [r1, r0]
    lsl r1, r1, #0x2
    add r2, r4, r1
    ldr r1, [sp, #0xc]
    str r1, [r2, #0x28]
    mov r1, #0x2
    ldrh r2, [r7, #0x0]
    lsl r1, r1, #0x8
    tst r1, r2
    beq L_02081670
    ldr r1, [sp, #0xc]
    neg r1, r1
    str r1, [sp, #0xc]
L_02081670:
    ldr r1, [pc, #0x128]
    ldrb r1, [r1, r0]
    lsl r1, r1, #0x2
    add r2, r4, r1
    ldr r1, [sp, #0xc]
    str r1, [r2, #0x28]
    mov r1, #0x1
    ldrh r2, [r7, #0x0]
    lsl r1, r1, #0xa
    tst r1, r2
    beq L_0208168c
    ldr r1, [sp, #0x8]
    neg r1, r1
    str r1, [sp, #0x8]
L_0208168c:
    ldr r1, [pc, #0x110]
    add r6, r6, #0x4
    ldrb r0, [r1, r0]
    lsl r0, r0, #0x2
    add r1, r4, r0
    ldr r0, [sp, #0x8]
    str r0, [r1, #0x28]
    b L_020816ce
L_0208169c:
    ldrsh r1, [r7, r0]
    str r1, [r4, #0x28]
    mov r1, #0x0
    ldrsh r1, [r6, r1]
    str r1, [r4, #0x2c]
    ldrsh r0, [r6, r0]
    str r0, [r4, #0x30]
    mov r0, #0x4
    ldrsh r0, [r6, r0]
    str r0, [r4, #0x34]
    mov r0, #0x6
    ldrsh r0, [r6, r0]
    str r0, [r4, #0x38]
    ldrsh r0, [r6, r3]
    str r0, [r4, #0x3c]
    mov r0, #0xa
    ldrsh r0, [r6, r0]
    str r0, [r4, #0x40]
    mov r0, #0xc
    ldrsh r0, [r6, r0]
    str r0, [r4, #0x44]
    mov r0, #0xe
    ldrsh r0, [r6, r0]
    add r6, #0x10
    str r0, [r4, #0x48]
L_020816ce:
    add r1, r6, #0x0
    add r6, r5, #0x0
    add r6, #0xe8
    ldrh r3, [r7, #0x0]
    ldr r2, [r5, #0x0]
    ldr r6, [r6, #0x0]
    add r0, r4, #0x0
    blx r6
L_020816de:
    add r0, r5, #0x0
    add r0, #0xb4
    str r4, [r0, #0x0]
L_020816e4:
    ldr r0, [sp, #0x4]
    cmp r0, #0x2
    bne L_02081714
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x24]
    add r0, r5, #0x0
    blx r1
    ldr r0, [r5, #0x24]
    cmp r0, #0x0
    beq L_02081708
    add r0, r5, #0x0
    add r0, #0x92
    ldrb r0, [r0, #0x0]
    str r0, [sp, #0x4]
    b L_0208170c
L_02081708:
    mov r0, #0x0
    str r0, [sp, #0x4]
L_0208170c:
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    and r0, r1
    b L_02081716
L_02081714:
    mov r0, #0x0
L_02081716:
    cmp r0, #0x0
    bne L_02081732
    mov r0, #0x1
    ldr r1, [r5, #0x8]
    lsl r0, r0, #0x8
    tst r0, r1
    bne L_02081732
    add r0, r5, #0x0
    add r1, r5, #0x0
    add r0, #0xb4
    add r1, #0xec
    ldr r0, [r0, #0x0]
    ldr r1, [r1, #0x0]
    blx r1
L_02081732:
    add r1, r5, #0x0
    mov r0, #0x0
    add r1, #0xb4
    str r0, [r1, #0x0]
    ldr r1, [sp, #0x4]
    cmp r1, #0x3
    bne L_02081754
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    bic r1, r0
    str r1, [r5, #0x8]
    ldr r1, [r5, #0x24]
    add r0, r5, #0x0
    blx r1
    ldr r1, [r5, #0x8]
    mov r0, #0x40
    and r0, r1
L_02081754:
    ldr r1, [sp, #0x0]
    cmp r1, #0x20
    beq L_0208175e
    cmp r1, #0x60
    bne L_02081782
L_0208175e:
    ldr r1, [sp, #0x14]
    add r1, r1, #0x1
    str r1, [sp, #0x14]
    cmp r0, #0x0
    bne L_02081782
    mov r0, #0x1
    ldr r1, [r5, #0x8]
    lsl r0, r0, #0x8
    tst r0, r1
    bne L_02081782
    ldr r0, [r5, #0x0]
    add r1, sp, #0x18
    ldrb r0, [r0, #0x4]
    mov r2, #0x1
    str r0, [sp, #0x18]
    mov r0, #0x13
    bl func_0206de34
L_02081782:
    ldr r1, [r5, #0x0]
    ldr r0, [sp, #0x14]
    add r0, r1, r0
    str r0, [r5, #0x0]
    add sp, #0x24
    pop {r4, r5, r6, r7, pc}
    mov r8, r8
L_02081790:
    dcd 0xfffff000
L_02081794:
    dcd data_020ba5e0
L_02081798:
    dcd data_020ba5e0+1
L_0208179c:
    dcd data_020ba5e0+2
L_020817a0:
    dcd data_020ba5e0+3
}
#endif

// BB: billboard
void G3d_SBCRender_007(NNSG3dRS* rs, u32 opt) {
    u32 cmdLen = 2;
    VecFx32* trans = (VecFx32*)&data_020c3ecc.mtx._30;
    VecFx32* scale = &data_020c3ecc.scale;
    u32 timing;
    BOOL cbFlag;

    if (rs->flag & 0x200) {
        if (opt == 0x40 || opt == 0x60) {
            cmdLen++;
        }
        if (opt == 0x20 || opt == 0x60) {
            cmdLen++;
        }
        rs->c += cmdLen;
        return;
    }

    if (opt == 0x40 || opt == 0x60) {
        cmdLen++;
        if (!(rs->flag & 0x100)) {
            u32 arg;
            if (opt == 0x40) {
                arg = rs->c[2];
            } else {
                arg = rs->c[3];
            }
            func_0206de34(0x14, &arg, 1);
        }
    }

    cbFlag = CallBackCheck_A(rs, 7, &timing);
    if (!(rs->flag & 0x100) && !cbFlag) {
        MtxFx44 m;

        func_0206dcf0();
        REG_GFX_FIFO = 0x151110;
        REG_GFX_FIFO = 0;
        REG_GFX_FIFO = 0;

        while (G3X_GetClipMtx(&m)) {
        }

        if (data_0210cf28.flag & 1) {
            MtxFx44 tmp;
            func_02061f80(func_0206b1bc(), &tmp);
            func_020627a0(&m, &tmp, &m);
        } else if (data_0210cf28.flag & 2) {
            MtxFx44 tmp;
            func_02061f80(&data_0210cf28.cameraMtx, &tmp);
            func_020627a0(&m, &tmp, &m);
        }

        trans->x = m._30;
        trans->y = m._31;
        trans->z = m._32;
        scale->x = func_0206308c((VecFx32*)&m._00);
        scale->y = func_0206308c((VecFx32*)&m._10);
        scale->z = func_0206308c((VecFx32*)&m._20);

        if (data_0210cf28.flag & 1) {
            REG_GFX_FIFO = 0x171012;
            MI_CpuFillFromSrc(&data_020c3ecc.param[0], &REG_GFX_FIFO, 8);
            MI_CpuFillFromSrc(func_0206b1f4(), &REG_GFX_FIFO, 0x30);
            REG_GFX_FIFO = 0x1b19;
            MI_CpuFillFromSrc(&data_020c3ecc.mtx, &REG_GFX_FIFO, 0x3c);
        } else if (data_0210cf28.flag & 2) {
            REG_GFX_FIFO = 0x171012;
            MI_CpuFillFromSrc(&data_020c3ecc.param[0], &REG_GFX_FIFO, 8);
            MI_CpuFillFromSrc(func_0206aed4(), &REG_GFX_FIFO, 0x30);
            REG_GFX_FIFO = 0x1b19;
            MI_CpuFillFromSrc(&data_020c3ecc.mtx, &REG_GFX_FIFO, 0x3c);
        } else {
            MI_CpuFillFromSrc(&data_020c3ecc, &REG_GFX_FIFO, 0x48);
        }
    }

    cbFlag = CallBackCheck_C(rs, 7, timing);
    if (opt == 0x20 || opt == 0x60) {
        cmdLen++;
        if (!cbFlag && !(rs->flag & 0x100)) {
            u32 arg = rs->c[2];
            func_0206de34(0x13, &arg, 1);
        }
    }
    rs->c += cmdLen;
}

// BBY: Y-axis billboard
void G3d_SBCRender_008(NNSG3dRS* rs, u32 opt) {
    u32 cmdLen = 2;
    VecFx32* trans = (VecFx32*)&data_020c3f14.mtx._30;
    VecFx32* scale = &data_020c3f14.scale;
    MtxFx43* mtx = &data_020c3f14.mtx;
    u32 timing;
    BOOL cbFlag;

    if (rs->flag & 0x200) {
        if (opt == 0x40 || opt == 0x60) {
            cmdLen++;
        }
        if (opt == 0x20 || opt == 0x60) {
            cmdLen++;
        }
        rs->c += cmdLen;
        return;
    }

    if (opt == 0x40 || opt == 0x60) {
        cmdLen++;
        if (!(rs->flag & 0x100)) {
            u32 arg;
            if (opt == 0x40) {
                arg = rs->c[2];
            } else {
                arg = rs->c[3];
            }
            func_0206de34(0x14, &arg, 1);
        }
    }

    cbFlag = CallBackCheck_A(rs, 8, &timing);
    if (!(rs->flag & 0x100) && !cbFlag) {
        MtxFx44 m;

        func_0206dcf0();
        REG_GFX_FIFO = 0x151110;
        REG_GFX_FIFO = 0;
        REG_GFX_FIFO = 0;

        while (G3X_GetClipMtx(&m)) {
        }

        if (data_0210cf28.flag & 1) {
            MtxFx44 tmp;
            func_02061f80(func_0206b1bc(), &tmp);
            func_020627a0(&m, &tmp, &m);
        } else if (data_0210cf28.flag & 2) {
            MtxFx44 tmp;
            func_02061f80(&data_0210cf28.cameraMtx, &tmp);
            func_020627a0(&m, &tmp, &m);
        }

        trans->x = m._30;
        trans->y = m._31;
        trans->z = m._32;
        scale->x = func_0206308c((VecFx32*)&m._00);
        scale->y = func_0206308c((VecFx32*)&m._10);
        scale->z = func_0206308c((VecFx32*)&m._20);

        if (m._11 != 0 || m._12 != 0) {
            func_020630ec((VecFx32*)&m._10, (VecFx32*)&mtx->_10);
            mtx->_21 = -mtx->_12;
            mtx->_22 = mtx->_11;
        } else {
            func_020630ec((VecFx32*)&m._20, (VecFx32*)&mtx->_20);
            mtx->_12 = -mtx->_21;
            mtx->_11 = mtx->_22;
        }

        if (data_0210cf28.flag & 1) {
            REG_GFX_FIFO = 0x171012;
            MI_CpuFillFromSrc(&data_020c3f14.param[0], &REG_GFX_FIFO, 8);
            MI_CpuFillFromSrc(func_0206b1f4(), &REG_GFX_FIFO, 0x30);
            REG_GFX_FIFO = 0x1b19;
            MI_CpuFillFromSrc(&data_020c3f14.mtx, &REG_GFX_FIFO, 0x3c);
        } else if (data_0210cf28.flag & 2) {
            REG_GFX_FIFO = 0x171012;
            MI_CpuFillFromSrc(&data_020c3f14.param[0], &REG_GFX_FIFO, 8);
            MI_CpuFillFromSrc(func_0206aed4(), &REG_GFX_FIFO, 0x30);
            REG_GFX_FIFO = 0x1b19;
            MI_CpuFillFromSrc(&data_020c3f14.mtx, &REG_GFX_FIFO, 0x3c);
        } else {
            MI_CpuFillFromSrc(&data_020c3f14, &REG_GFX_FIFO, 0x48);
        }
    }

    cbFlag = CallBackCheck_C(rs, 8, timing);
    if (opt == 0x20 || opt == 0x60) {
        cmdLen++;
        if (!cbFlag && !(rs->flag & 0x100)) {
            u32 arg = rs->c[2];
            func_0206de34(0x13, &arg, 1);
        }
    }
    rs->c += cmdLen;
}

static inline BOOL BitVecCheck(const u32* vec, u32 idx) {
    return vec[idx >> 5] & (1 << (idx & 0x1f));
}

static inline void BitVecSet(u32* vec, u32 idx) {
    vec[idx >> 5] |= 1 << (idx & 0x1f);
}

#define WMUL(w, x) (((w) * (x)) >> 12)

// NODEMIX: blends the envelope matrices of several joints
#if defined(DQ5_PC)  // the PC build's version (checked against the asm): pc/sdk/g3d_sbc_pc.c
#elif defined(NONMATCHING)
/* two loop values in each other's stack slots */
void G3d_SBCRender_SKN(NNSG3dRS* rs, u32 opt) {
    u32 idxJnt;
    u32 off;
    BOOL cached;
    MtxFx33* pN;
    fx64 w;
    const UnkEvpMtx* evp;
    NNSG3dResMdl* mdl;
    u32 numMtx;
    const u8* p;
    u32 i;
    UnkEvpCache* cache;
    struct {
        MtxFx43 m;
        MtxFx33 n;
    } sum;

    mdl = rs->pRenderObj->resMdl;
    evp = (const UnkEvpMtx*)((u8*)mdl + mdl->ofsEvpMtx);
    numMtx = rs->c[2];
    p = rs->c + 3;
    w = 0;
    MI_CpuFill(0, &sum, sizeof(sum));

    func_0206dcf0();
    REG_GFX_FIFO_MATRIX_MODE = 0;
    REG_GFX_FIFO_MATRIX_STORE = 1;
    REG_GFX_FIFO_MATRIX_IDENTITY = 0;
    REG_GFX_FIFO_MATRIX_MODE = 2;

    for (i = 0; i < numMtx; i++) {
        idxJnt = p[1];

        off = idxJnt * sizeof(UnkEvpCache);
        cached = BitVecCheck(rs->isScaleCacheOne, idxJnt);
        cache = (UnkEvpCache*)((u8*)data_0210d190.evpCache + off);
        if (!cached) {
            BitVecSet(rs->isScaleCacheOne, idxJnt);
            REG_GFX_FIFO_MATRIX_RESTORE = p[0];
            REG_GFX_FIFO_MATRIX_MODE = 1;
            func_02065050(&evp[idxJnt].m);
        }

        if (i != 0) {
            sum.n._00 += WMUL(w, pN->_00);
            sum.n._01 += WMUL(w, pN->_01);
            sum.n._02 += WMUL(w, pN->_02);
            sum.n._10 += WMUL(w, pN->_10);
            sum.n._11 += WMUL(w, pN->_11);
            sum.n._12 += WMUL(w, pN->_12);
            sum.n._20 += WMUL(w, pN->_20);
            sum.n._21 += WMUL(w, pN->_21);
            sum.n._22 += WMUL(w, pN->_22);
        }

        if (!cached) {
            while (G3X_GetClipMtx(&cache->m)) {
            }
            REG_GFX_FIFO_MATRIX_MODE = 2;
            func_0206506c(&evp[idxJnt].invN);
        }

        w = p[2] << 4;
        sum.m._00 += WMUL(w, cache->m._00);
        sum.m._01 += WMUL(w, cache->m._01);
        sum.m._02 += WMUL(w, cache->m._02);
        sum.m._10 += WMUL(w, cache->m._10);
        sum.m._11 += WMUL(w, cache->m._11);
        sum.m._12 += WMUL(w, cache->m._12);
        sum.m._20 += WMUL(w, cache->m._20);
        sum.m._21 += WMUL(w, cache->m._21);
        sum.m._22 += WMUL(w, cache->m._22);
        sum.m._30 += WMUL(w, cache->m._30);
        sum.m._31 += WMUL(w, cache->m._31);
        sum.m._32 += WMUL(w, cache->m._32);
        p += 3;

        pN = (MtxFx33*)((u8*)&data_0210d190.evpCache[0].n + off);
        if (!cached) {
            while (func_020653d8(pN)) {
            }
        }
    }

    sum.n._00 += WMUL(w, pN->_00);
    sum.n._01 += WMUL(w, pN->_01);
    sum.n._02 += WMUL(w, pN->_02);
    sum.n._10 += WMUL(w, pN->_10);
    sum.n._11 += WMUL(w, pN->_11);
    sum.n._12 += WMUL(w, pN->_12);
    sum.n._20 += WMUL(w, pN->_20);
    sum.n._21 += WMUL(w, pN->_21);
    sum.n._22 += WMUL(w, pN->_22);

    G3_LoadMtx43((const MtxFx43*)&sum.n);
    REG_GFX_FIFO_MATRIX_MODE = 1;
    G3_LoadMtx43(&sum.m);
    REG_GFX_FIFO_MATRIX_MODE = 0;
    REG_GFX_FIFO_MATRIX_RESTORE = 1;
    REG_GFX_FIFO_MATRIX_MODE = 2;
    REG_GFX_FIFO_MATRIX_STORE = rs->c[1];
    rs->c += (rs->c[2] + 1) * 3;
}
#else
void _ll_mul(void);
asm void G3d_SBCRender_SKN(NNSG3dRS* rs, u32 opt)
{
    push {r4, r5, r6, r7, lr}
    sub sp, #0x74
    str r0, [sp, #0x0]
    ldr r0, [r0, #0x4]
    mov r6, #0x0
    ldr r1, [r0, #0x4]
    mov r2, #0x54
    ldr r0, [r1, #0x10]
    add r4, r6, #0x0
    add r0, r1, r0
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x0]
    ldr r1, [r0, #0x0]
    ldrb r0, [r1, #0x2]
    str r0, [sp, #0x18]
    add r0, r1, #0x3
    str r0, [sp, #0x14]
    add r0, r6, #0x0
    add r1, sp, #0x20
    bl MI_CpuFill
    bl func_0206dcf0
    add r0, r6, #0x0
    str r0, [sp, #0x10]
    ldr r0, [pc, #0x2bc]
    ldr r1, [sp, #0x10]
    str r1, [r0, #0x0]
    mov r1, #0x1
    str r1, [r0, #0xc]
    ldr r1, [sp, #0x10]
    str r1, [r0, #0x14]
    mov r1, #0x2
    str r1, [r0, #0x0]
    ldr r0, [sp, #0x18]
    cmp r0, #0x0
    bhi L_02081c48
    b L_02081f22
L_02081c48:
    ldr r0, [sp, #0x14]
    mov r2, #0x1f
    ldrb r0, [r0, #0x1]
    mov r3, #0x64
    str r0, [sp, #0xc]
    lsr r0, r0, #0x5
    lsl r1, r0, #0x2
    ldr r0, [sp, #0xc]
    and r2, r0
    mov r0, #0x1
    lsl r0, r2
    ldr r2, [sp, #0x0]
    add r2, r2, r1
    add r2, #0xcc
    ldr r2, [r2, #0x0]
    and r2, r0
    str r2, [sp, #0x8]
    ldr r2, [sp, #0xc]
    mul r3, r2
    str r3, [sp, #0x4]
    ldr r3, [pc, #0x27c]
    ldr r2, [sp, #0x4]
    add r5, r3, r2
    ldr r2, [sp, #0x8]
    cmp r2, #0x0
    bne L_02081caa
    ldr r2, [sp, #0x0]
    add r2, r2, r1
    add r2, #0xcc
    ldr r2, [r2, #0x0]
    orr r0, r2
    ldr r2, [sp, #0x0]
    add r1, r2, r1
    add r1, #0xcc
    str r0, [r1, #0x0]
    ldr r0, [sp, #0x14]
    ldr r1, [pc, #0x260]
    ldrb r0, [r0, #0x0]
    str r0, [r1, #0x0]
    sub r1, #0x10
    mov r0, #0x1
    str r0, [r1, #0x0]
    ldr r0, [sp, #0xc]
    mov r1, #0x54
    mul r1, r0
    ldr r0, [sp, #0x1c]
    add r0, r0, r1
    bl func_02065050
L_02081caa:
    ldr r0, [sp, #0x10]
    cmp r0, #0x0
    beq L_02081d98
    ldr r2, [r7, #0x0]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x50]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x4]
    str r0, [sp, #0x50]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x54]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x8]
    str r0, [sp, #0x54]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x58]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0xc]
    str r0, [sp, #0x58]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x5c]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x10]
    str r0, [sp, #0x5c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x60]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x14]
    str r0, [sp, #0x60]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x64]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x18]
    str r0, [sp, #0x64]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x68]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x1c]
    str r0, [sp, #0x68]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    add r2, r0, #0x0
    ldr r0, [sp, #0x6c]
    lsl r1, r1, #0x14
    lsr r2, r2, #0xc
    orr r2, r1
    add r0, r0, r2
    ldr r2, [r7, #0x20]
    str r0, [sp, #0x6c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x70]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    str r0, [sp, #0x70]
L_02081d98:
    ldr r0, [sp, #0x8]
    cmp r0, #0x0
    bne L_02081dbe
L_02081d9e:
    add r0, r5, #0x0
    bl G3X_GetClipMtx
    cmp r0, #0x0
    bne L_02081d9e
    ldr r0, [pc, #0x140]
    mov r1, #0x2
    str r1, [r0, #0x0]
    ldr r0, [sp, #0xc]
    mov r1, #0x54
    mul r1, r0
    ldr r0, [sp, #0x1c]
    add r0, r0, r1
    add r0, #0x30
    bl func_0206506c
L_02081dbe:
    ldr r0, [sp, #0x14]
    ldr r2, [r5, #0x0]
    ldrb r0, [r0, #0x2]
    asr r3, r2, #0x1f
    lsl r6, r0, #0x4
    asr r4, r6, #0x1f
    add r0, r6, #0x0
    add r1, r4, #0x0
    bl _ll_mul
    ldr r2, [sp, #0x20]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x4]
    str r0, [sp, #0x20]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x24]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x8]
    str r0, [sp, #0x24]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x28]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x10]
    str r0, [sp, #0x28]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x2c]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x14]
    str r0, [sp, #0x2c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x30]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x18]
    str r0, [sp, #0x30]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x34]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    str r0, [sp, #0x34]
    ldr r2, [r5, #0x20]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x38]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x24]
    str r0, [sp, #0x38]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x3c]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x28]
    str r0, [sp, #0x3c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x40]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x30]
    str r0, [sp, #0x40]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x44]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x34]
    str r0, [sp, #0x44]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x48]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r5, #0x38]
    str r0, [sp, #0x48]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x4c]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    str r0, [sp, #0x4c]
    ldr r0, [sp, #0x14]
    ldr r1, [pc, #0xc]
    b L_02081efc
L_02081eec:
    dcd 0x4000440
L_02081ef0:
    dcd NNS_G3dRSOnGlb+0x1400
L_02081ef4:
    dcd 0x4000450
L_02081ef8:
    dcd NNS_G3dRSOnGlb+0x1440
L_02081efc:
    add r0, r0, #0x3
    str r0, [sp, #0x14]
    ldr r0, [sp, #0x4]
    add r7, r1, r0
    ldr r0, [sp, #0x8]
    cmp r0, #0x0
    bne L_02081f14
L_02081f0a:
    add r0, r7, #0x0
    bl func_020653d8
    cmp r0, #0x0
    bne L_02081f0a
L_02081f14:
    ldr r0, [sp, #0x10]
    add r1, r0, #0x1
    ldr r0, [sp, #0x18]
    str r1, [sp, #0x10]
    cmp r1, r0
    bhs L_02081f22
    b L_02081c48
L_02081f22:
    ldr r2, [r7, #0x0]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x50]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x4]
    str r0, [sp, #0x50]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x54]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x8]
    str r0, [sp, #0x54]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x58]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0xc]
    str r0, [sp, #0x58]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x5c]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x10]
    str r0, [sp, #0x5c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x60]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x14]
    str r0, [sp, #0x60]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x64]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x18]
    str r0, [sp, #0x64]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x68]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x1c]
    str r0, [sp, #0x68]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x6c]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    ldr r2, [r7, #0x20]
    str r0, [sp, #0x6c]
    add r0, r6, #0x0
    add r1, r4, #0x0
    asr r3, r2, #0x1f
    bl _ll_mul
    ldr r2, [sp, #0x70]
    lsl r1, r1, #0x14
    lsr r0, r0, #0xc
    orr r0, r1
    add r0, r2, r0
    str r0, [sp, #0x70]
    add r0, sp, #0x50
    bl G3_LoadMtx43
    ldr r0, [pc, #0x34]
    mov r1, #0x1
    str r1, [r0, #0x0]
    add r0, sp, #0x20
    bl G3_LoadMtx43
    ldr r1, [pc, #0x28]
    mov r0, #0x0
    str r0, [r1, #0x0]
    mov r0, #0x1
    str r0, [r1, #0x10]
    mov r0, #0x2
    str r0, [r1, #0x0]
    ldr r0, [sp, #0x0]
    ldr r0, [r0, #0x0]
    ldrb r0, [r0, #0x1]
    str r0, [r1, #0xc]
    ldr r0, [sp, #0x0]
    ldr r2, [r0, #0x0]
    ldrb r0, [r2, #0x2]
    add r1, r0, #0x1
    lsl r0, r1, #0x1
    add r0, r1, r0
    add r1, r2, r0
    ldr r0, [sp, #0x0]
    str r1, [r0, #0x0]
    add sp, #0x74
    pop {r4, r5, r6, r7, pc}
L_02082038:
    dcd 0x4000440
}
#endif

// CALLDL: sends a display list embedded in the SBC
void G3d_SBCRender_00A(NNSG3dRS* rs, u32 opt) {
    u32 timing;
    BOOL cbFlag;

    cbFlag = CallBackCheck_A(rs, 0xa, &timing);
    if (!(rs->flag & 0x100) && !cbFlag) {
        u32 rel = rs->c[1] | (rs->c[2] << 8) | (rs->c[3] << 16) | (rs->c[4] << 24);
        u32 size = rs->c[5] | (rs->c[6] << 8) | (rs->c[7] << 16) | (rs->c[8] << 24);
        func_0206dd80((const u32*)(rs->c + rel), size);
    }
    CallBackCheck_C(rs, 0xa, timing);
    rs->c += 9;
}

// POSSCALE: applies the position scale of the model
void G3d_SBCRender_SCL(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x100) && !(rs->flag & 0x200)) {
        VecFx32 s;
        if (opt == 0) {
            s.x = s.y = s.z = rs->posScale;
        } else {
            s.x = s.y = s.z = rs->invPosScale;
        }
        func_0206de34(0x1b, &s, 3);
    }
    rs->c++;
}

// ENVMAP: environment mapping
void func_0206d61c(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200) && (rs->flag & 1)) {
        u32 timing;
        BOOL cbFlag;
        MtxFx33 m;
        VecFx32 s;

        if ((rs->pMatAnmResult->prmTexImage & 0xc0000000) != 0x80000000) {
            rs->pMatAnmResult->prmTexImage &= ~0xc0000000;
            rs->pMatAnmResult->prmTexImage |= 0x80000000;
            data_020c3e64[1] = rs->pMatAnmResult->prmTexImage;
            func_0206de34(data_020c3e64[0], &data_020c3e64[1], 1);
        }

        {
            u32 arg = 3;
            func_0206de34(0x10, &arg, 1);
        }

        cbFlag = CallBackCheck_A(rs, 0xc, &timing);
        if (!cbFlag) {
            fx32 w, h;
            u32 arg;

            h = rs->pMatAnmResult->origHeight;
            w = rs->pMatAnmResult->origWidth;
            s.x = w << 15;
            s.y = -h << 15;
            s.z = 0x10000;
            func_0206de34(0x1b, &s, 3);
            arg = (u16)(fx16)(w << 3) | ((u16)(fx16)(h << 3) << 16);
            func_0206de34(0x22, &arg, 1);
        }

        cbFlag = CallBackCheck_B(rs, 0xc, &timing);
        if (!cbFlag) {
            NNSG3dResMatData* mat = GetMatDataByIdxSafe(rs->pResMat, rs->c[1]);
            if (mat->flag & 0x2000) {
                const u8* p = mat->texMtx;
                if (!(mat->flag & 2)) {
                    p += 8;
                }
                if (!(mat->flag & 4)) {
                    p += 4;
                }
                if (!(mat->flag & 8)) {
                    p += 8;
                }
                func_0206de34(0x18, p, 0x10);
            }
        }

        cbFlag = CallBackCheck_C(rs, 0xc, timing);
        if (!cbFlag) {
            u32 arg2 = 2;
            u32 arg3;

            func_0206de34(0x10, &arg2, 1);
            func_0206df18(NULL, &m);
            arg3 = 3;
            func_0206de34(0x10, &arg3, 1);

            if (data_0210cf28.flag & 1) {
                func_0206de34(0x1a, &data_0210cf28.cameraMtx, 9);
                func_0206de34(0x1a, &data_0210cf28.prmBaseRot, 9);
                func_0206de34(0x1a, &m, 9);
            } else if (data_0210cf28.flag & 2) {
                func_0206de34(0x1a, &data_0210cf28.cameraMtx, 9);
                func_0206de34(0x1a, &m, 9);
            } else {
                func_0206de34(0x1a, &m, 9);
            }
        }

        {
            u32 arg = 2;
            func_0206de34(0x10, &arg, 1);
        }
    }
    rs->c += 3;
}

static inline u32 PackTexCoord(fx32 s, fx32 t) {
    return (u16)(fx16)(s >> 8) | ((u16)(fx16)(t >> 8) << 16);
}

// PRJMAP: projection mapping
void func_0206d930(NNSG3dRS* rs, u32 opt) {
    if (!(rs->flag & 0x200) && (rs->flag & 1)) {
        u32 timing;
        BOOL cbFlag;
        MtxFx43 m;
        MtxFx44 texMtx;

        func_0206df18(&m, NULL);
        {
            u32 arg = 0x1e;
            func_0206de34(0x13, &arg, 1);
        }

        if ((rs->pMatAnmResult->prmTexImage & 0xc0000000) != 0xc0000000) {
            rs->pMatAnmResult->prmTexImage &= ~0xc0000000;
            rs->pMatAnmResult->prmTexImage |= 0xc0000000;
            data_020c3e5c[1] = rs->pMatAnmResult->prmTexImage;
            func_0206de34(data_020c3e5c[0], &data_020c3e5c[1], 1);
        }

        cbFlag = CallBackCheck_A(rs, 0xd, &timing);
        if (!cbFlag) {
            fx32 w, h;

            h = rs->pMatAnmResult->origHeight;
            w = rs->pMatAnmResult->origWidth;
            data_020c3e8c._00 = w << 15;
            data_020c3e8c._11 = -h << 15;
            data_020c3e8c._30 = w << 15;
            data_020c3e8c._31 = h << 15;
            func_0206de34(0x16, &data_020c3e8c, 0x10);
        }

        cbFlag = CallBackCheck_B(rs, 0xd, &timing);
        if (!cbFlag) {
            NNSG3dResMatData* mat = GetMatDataByIdxSafe(rs->pResMat, rs->c[1]);
            if (mat->flag & 0x2000) {
                const u8* p = mat->texMtx;
                if (!(mat->flag & 2)) {
                    p += 8;
                }
                if (!(mat->flag & 4)) {
                    p += 4;
                }
                if (!(mat->flag & 8)) {
                    p += 8;
                }
                func_0206de34(0x18, p, 0x10);
            }
        }

        cbFlag = CallBackCheck_C(rs, 0xd, timing);
        if (!cbFlag) {
            u32 arg;

            if (data_0210cf28.flag & 1) {
                func_0206de34(0x1c, &data_0210cf28.unk_0e0, 3);
                func_0206de34(0x1a, &data_0210cf28.prmBaseRot, 9);
                func_0206de34(0x19, &m, 0xc);
            } else if (data_0210cf28.flag & 2) {
                func_0206de34(0x19, &m, 0xc);
            } else {
                func_0206de34(0x19, func_0206aed4(), 0xc);
                func_0206de34(0x19, &m, 0xc);
            }

            func_0206dcf0();
            REG_GFX_FIFO_MATRIX_MODE = 0;
            REG_GFX_FIFO_MATRIX_PUSH = 0;
            REG_GFX_FIFO_MATRIX_IDENTITY = 0;
            while (G3X_GetClipMtx(&texMtx)) {
            }
            REG_GFX_FIFO_MATRIX_POP = 1;
            REG_GFX_FIFO_MATRIX_MODE = 3;
            func_0206de34(0x16, &texMtx, 0x10);

            arg = PackTexCoord(texMtx._30 >> 4, texMtx._31 >> 4);
            func_0206de34(0x22, &arg, 1);
        }

        {
            u32 arg = 2;
            func_0206de34(0x10, &arg, 1);
        }
        {
            u32 arg = 0x1e;
            func_0206de34(0x14, &arg, 1);
        }
    }
    rs->c += 3;
}

// SBC command functions indexed by command number
#ifdef DQ5_PC  // (their bodies: pc/sdk/g3d_sbc_pc.c)
void func_0206c2d8(NNSG3dRS* rs, u32 opt);
void G3d_SBCRender_SKN(NNSG3dRS* rs, u32 opt);
#endif
UnkSbcFunc data_020c3f5c[32] = {
    G3d_SBCRender_NOP, G3d_SBCRender_END, func_0206ba78, func_0206bbf4, func_0206c118, func_0206c26c,
    func_0206c2d8, G3d_SBCRender_007, G3d_SBCRender_008, G3d_SBCRender_SKN, G3d_SBCRender_00A, G3d_SBCRender_SCL,
    func_0206d61c, func_0206d930,
};
#pragma thumb reset
