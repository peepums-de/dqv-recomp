// PC build: portable C for the functions of
// libs/NitroSystem/src/g3d/g3d_sbc.c whose DQV body is ARM (Thumb) assembly
// (docs/PC.md): the default material setup, NODEDESC and NODEMIX (skinning)
// commands of the structured byte code. Same names and signatures; the asm
// there is the reference.
//
// Geometry commands: the material and NODEDESC functions send theirs through
// the geometry buffer (func_0206de34) as on the DS. NODEMIX writes the matrix
// command ports directly on the DS; here each of those writes is a call of
// PC_GxCommand(register address, value) (the PC host, pc/host/).
#include "../../libs/NitroSystem/src/g3d/g3d_internal.h"

extern void PC_GxCommand(u32 reg_addr, u32 value);

/* geometry command ports NODEMIX writes (the DS register addresses) */
#define GX_PORT_MTX_MODE     0x04000440
#define GX_PORT_MTX_STORE    0x0400044c
#define GX_PORT_MTX_RESTORE  0x04000450
#define GX_PORT_MTX_IDENTITY 0x04000454

/* MTX_MODE values (MTXMODE_POSITION_VECTOR is in nitro/gx.h) */
#define MTXMODE_PROJECTION      0
#define MTXMODE_POSITION        1
#define MTXMODE_POSITION_VECTOR 2

/* packed geometry commands (func_0206de34) */
#define GX_OP_MTX_STORE    0x13
#define GX_OP_MTX_RESTORE  0x14
#define GX_OP_MATERIAL     0x293130  /* DIF_AMB, SPE_EMI, POLYGON_ATTR */
#define GX_OP_TEXTURE      0x2b2a    /* TEXIMAGE_PARAM, PLTT_BASE */

/* rs->flag bits (NitroSystem's NNS_G3D_RSFLAG_*) */
#define RSFLAG_MAT_TRANSPARENT        0x002
#define RSFLAG_CURRENT_MAT_VALID      0x008
#define RSFLAG_CURRENT_NODEDESC_VALID 0x010
#define RSFLAG_OPT_RECORD             0x080   /* recompute and record even when a recorded result exists */
#define RSFLAG_OPT_NOGECMD            0x100   /* compute only, send no geometry command */
#define RSFLAG_OPT_SKIP_SBCMTXCALC    0x400   /* NODEDESC only keeps the matrix stack consistent */

/* callback command numbers (rs->cbVecFunc) */
#define SBC_CB_MAT      4
#define SBC_CB_NODEDESC 6

/* SBC command option bits */
#define SBC_OPT_20 0x20
#define SBC_OPT_40 0x40
#define SBC_OPT_60 0x60

/* DQV's NitroSystem checks every lookup for NULL and the index (as g3d_sbc.c) */
static inline void* GetResDataByIdxSafe(const NNSG3dResDict* dict, u32 idx)
{
    if (dict != NULL && idx < dict->numEntry) {
        UnkResDictEntryHeader* p = (UnkResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
        return (void*)((u8*)&p->data[0] + p->sizeUnit * idx);
    }
    return NULL;
}

static inline NNSG3dResMatData* GetMatDataByIdxSafe(const NNSG3dResMat* mat, u32 idx)
{
    if (mat != NULL) {
        const u32* p = (const u32*)GetResDataByIdxSafe(&mat->dict, idx);
        if (p != NULL) {
            return (NNSG3dResMatData*)((u8*)mat + *p);
        }
    }
    return NULL;
}

static inline UnkResNodeData* GetNodeDataByIdxSafe(const NNSG3dResDict* info, u32 idx)
{
    if (info != NULL) {
        const u32* p = (const u32*)GetResDataByIdxSafe(info, idx);
        if (p != NULL) {
            return (UnkResNodeData*)((u8*)info + *p);
        }
    }
    return NULL;
}

static inline BOOL BitVecCheck(const u32* vec, u32 idx)
{
    return (vec[idx >> 5] & (1u << (idx & 0x1f))) != 0;
}

static inline void BitVecSet(u32* vec, u32 idx)
{
    vec[idx >> 5] |= 1u << (idx & 0x1f);
}

/* Sends one packed command with one parameter through the geometry buffer. */
static inline void SendOp1(u32 op, u32 arg)
{
    func_0206de34(op, &arg, 1);
}

// mask per 3-bit material flag field value (data_020ba5c0 in g3d_sbc.c)
static const u32 s_MatColorMask[8] = {0x00000000, 0x00007fff, 0x7fff0000, 0x7fff7fff,
                                      0x00008000, 0x0000ffff, 0x7fff8000, 0x7fffffff};
// for each pivot index the 4 other matrix elements set by a pivot-compressed rotation (data_020ba5e0)
static const u8 s_PivotUtil[9][4] = {{4, 5, 7, 8}, {3, 5, 6, 8}, {3, 4, 6, 7}, {1, 2, 7, 8}, {0, 2, 6, 8},
                                     {0, 1, 6, 7}, {1, 2, 4, 5}, {0, 2, 3, 5}, {0, 1, 3, 4}};

typedef struct UnkEvpMtx {
    MtxFx43 m;    // 0x00
    MtxFx33 invN; // 0x30
} UnkEvpMtx;

/* Builds the material result of material idxMat from the resource, the global defaults and the material animation. */
static NNSG3dMatAnmResult* SetupMatResult(NNSG3dRS* rs, u32 opt, const NNSG3dResMatData* mat, u32 idxMat)
{
    NNSG3dMatAnmResult* matCache = rs->pRenderObj->recMatAnm;
    NNSG3dMatAnmResult* pResult;
    NNSG3dRenderObj* obj;

    if (matCache != NULL && !(rs->flag & RSFLAG_OPT_RECORD)) {
        return &matCache[idxMat];
    }
    if ((opt == SBC_OPT_20 || opt == SBC_OPT_40) && BitVecCheck(rs->isMatCached, idxMat)) {
        return (matCache != NULL) ? &matCache[idxMat] : &NNS_G3dRSOnGlb.matCache[idxMat];
    }

    if (matCache != NULL) {
        BitVecSet(rs->isMatCached, idxMat);
        pResult = &rs->pRenderObj->recMatAnm[idxMat];
    } else if (opt == SBC_OPT_40) {
        BitVecSet(rs->isMatCached, idxMat);
        pResult = &NNS_G3dRSOnGlb.matCache[idxMat];
    } else {
        pResult = &rs->tmpMatAnmResult;
    }

    pResult->flag = 0;
    if (GetMatDataByIdxSafe(rs->pResMat, idxMat)->flag & 0x20) {
        pResult->flag |= 0x20;
    }

    {
        u32 mask = s_MatColorMask[(mat->flag >> 6) & 7];
        pResult->prmMatColor0 = (data_0210cf28.prmMatColor0 & ~mask) | (mat->diffAmb & mask);
    }
    {
        u32 mask = s_MatColorMask[(mat->flag >> 9) & 7];
        pResult->prmMatColor1 = (data_0210cf28.prmMatColor1 & ~mask) | (mat->specEmi & mask);
    }
    pResult->prmPolygonAttr = (data_0210cf28.prmPolygonAttr & ~mat->polyAttrMask) | (mat->polyAttr & mat->polyAttrMask);
    pResult->prmTexImage = mat->texImageParam;
    pResult->prmTexPltt = mat->texPlttBase;

    if (mat->flag & 1) {
        /* texture matrix: scale, rotation, translation, each optional */
        const u8* p = mat->texMtx;

        if (!(mat->flag & 2)) {
            pResult->scaleS = ((const fx32*)p)[0];
            pResult->scaleT = ((const fx32*)p)[1];
            p += 8;
        } else {
            pResult->flag |= 1;
        }

        if (!(mat->flag & 4)) {
            pResult->rotSin = ((const fx16*)p)[0];
            pResult->rotCos = ((const fx16*)p)[1];
            p += 4;
        } else {
            pResult->flag |= 2;
        }

        if (!(mat->flag & 8)) {
            pResult->transS = ((const fx32*)p)[0];
            pResult->transT = ((const fx32*)p)[1];
        } else {
            pResult->flag |= 4;
        }
        pResult->flag |= 8;
    }

    obj = rs->pRenderObj;
    if (obj->anmMat != NULL && BitVecCheck(obj->hintMatAnmExist, idxMat)) {
        obj->funcBlendMat(pResult, obj->anmMat, idxMat);
    }

    if (pResult->flag & 0x18) {
        pResult->origWidth = mat->origWidth;
        pResult->origHeight = mat->origHeight;
        pResult->magW = mat->magW;
        pResult->magH = mat->magH;
    }
    return pResult;
}

// Default material setup
void func_0206bcc0(NNSG3dRS* rs, u32 opt, const NNSG3dResMatData* mat, u32 idxMat)
{
    u32 timing;
    BOOL cbFlag;

    rs->currentMat = (u8)idxMat;
    rs->flag |= RSFLAG_CURRENT_MAT_VALID;
    rs->pMatAnmResult = &rs->tmpMatAnmResult;

    cbFlag = CallBackCheck_A(rs, SBC_CB_MAT, &timing);
    if (!cbFlag) {
        rs->pMatAnmResult = SetupMatResult(rs, opt, mat, idxMat);
    }

    cbFlag = CallBackCheck_B(rs, SBC_CB_MAT, &timing);
    if (!cbFlag) {
        NNSG3dMatAnmResult* r = rs->pMatAnmResult;

        if (r->prmPolygonAttr & 0x1f0000) {
            /* not fully transparent (alpha != 0) */
            if (r->flag & 0x20) {
                r->prmPolygonAttr &= ~0x1f0000;
            }
            rs->flag &= ~RSFLAG_MAT_TRANSPARENT;
            if (!(rs->flag & RSFLAG_OPT_NOGECMD)) {
                u32 args[6];

                args[0] = r->prmMatColor0;
                args[1] = r->prmMatColor1;
                args[2] = r->prmPolygonAttr;
                args[3] = GX_OP_TEXTURE;
                args[4] = r->prmTexImage;
                args[5] = r->prmTexPltt;
                func_0206de34(GX_OP_MATERIAL, args, 6);
                if (r->flag & 0x18) {
                    rs->funcTexMtx(r);
                }
            }
        } else {
            rs->flag |= RSFLAG_MAT_TRANSPARENT;
        }
    }
    CallBackCheck_C(rs, SBC_CB_MAT, timing);
}

/* Builds the joint result of node idxNode from the model's node data (no joint animation). */
static void SetupNodeFromModel(NNSG3dRS* rs, NNSG3dJntAnmResult* pResult, u32 idxNode)
{
    UnkResNodeData* nd = GetNodeDataByIdxSafe(rs->pResNodeInfo, idxNode);
    const u8* p = (const u8*)(nd + 1);

    if (nd->flag & 1) {
        pResult->flag |= 4;
    } else {
        pResult->trans.x = ((const fx32*)p)[0];
        pResult->trans.y = ((const fx32*)p)[1];
        pResult->trans.z = ((const fx32*)p)[2];
        p += 12;
    }

    if (nd->flag & 2) {
        pResult->flag |= 2;
    } else if (nd->flag & 8) {
        /* pivot-compressed rotation */
        u32 idxPivot = (nd->flag & 0xf0) >> 4;
        fx32 A = ((const fx16*)p)[0];
        fx32 B = ((const fx16*)p)[1];
        fx32* m = (fx32*)&pResult->rot;

        MI_CpuClear24(&pResult->rot);
        m[idxPivot] = (nd->flag & 0x100) ? -FX32_ONE : FX32_ONE;
        m[s_PivotUtil[idxPivot][0]] = A;
        m[s_PivotUtil[idxPivot][1]] = B;
        m[s_PivotUtil[idxPivot][2]] = (nd->flag & 0x200) ? -B : B;
        m[s_PivotUtil[idxPivot][3]] = (nd->flag & 0x400) ? -A : A;
        p += 4;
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
        p += 16;
    }

    rs->funcJntScale(pResult, p, rs->c, nd->flag);
}

// NODEDESC: calculates the matrix of a node
void func_0206c2d8(NNSG3dRS* rs, u32 opt)
{
    u32 cmdLen = 4;
    u32 idxNode = rs->c[1];
    u32 timing;
    BOOL cbFlag;

    rs->currentNodeDesc = (u8)idxNode;
    rs->flag |= RSFLAG_CURRENT_NODEDESC_VALID;

    if (rs->flag & RSFLAG_OPT_SKIP_SBCMTXCALC) {
        if (opt == SBC_OPT_40 || opt == SBC_OPT_60) {
            cmdLen++;
        }
        if (opt == SBC_OPT_20 || opt == SBC_OPT_60) {
            cmdLen++;
            if (!(rs->flag & RSFLAG_OPT_NOGECMD)) {
                SendOp1(GX_OP_MTX_RESTORE, rs->c[4]);
            }
        }
        rs->c += cmdLen;
        return;
    }

    if (opt == SBC_OPT_40 || opt == SBC_OPT_60) {
        /* restore the parent's matrix first */
        u32 idxRestore = (opt == SBC_OPT_40) ? rs->c[4] : rs->c[5];

        cmdLen++;
        if (!(rs->flag & RSFLAG_OPT_NOGECMD)) {
            SendOp1(GX_OP_MTX_RESTORE, idxRestore);
        }
    }

    rs->pJntAnmResult = &rs->tmpJntAnmResult;
    cbFlag = CallBackCheck_A(rs, SBC_CB_NODEDESC, &timing);
    if (!cbFlag) {
        NNSG3dJntAnmResult* pResult;
        BOOL done;

        if (rs->pRenderObj->recJntAnm != NULL) {
            pResult = &rs->pRenderObj->recJntAnm[idxNode];
            done = (rs->flag & RSFLAG_OPT_RECORD) ? FALSE : TRUE;
        } else {
            pResult = &rs->tmpJntAnmResult;
            done = FALSE;
        }

        if (!done) {
            NNSG3dRenderObj* obj;

            pResult->flag = 0;
            obj = rs->pRenderObj;
            if (obj->anmJnt == NULL || !obj->funcBlendJnt(pResult, obj->anmJnt, idxNode)) {
                SetupNodeFromModel(rs, pResult, idxNode);
            }
        }
        rs->pJntAnmResult = pResult;
    }

    cbFlag = CallBackCheck_B(rs, SBC_CB_NODEDESC, &timing);
    if (!cbFlag && !(rs->flag & RSFLAG_OPT_NOGECMD)) {
        rs->funcJntMtx(rs->pJntAnmResult);
    }
    rs->pJntAnmResult = NULL;

    cbFlag = CallBackCheck_C(rs, SBC_CB_NODEDESC, timing);
    if (opt == SBC_OPT_20 || opt == SBC_OPT_60) {
        /* store the node's matrix */
        cmdLen++;
        if (!cbFlag && !(rs->flag & RSFLAG_OPT_NOGECMD)) {
            SendOp1(GX_OP_MTX_STORE, rs->c[4]);
        }
    }
    rs->c += cmdLen;
}

/* w * x in fx32 with a 64-bit product (the asm's _ll_mul), keeping the low 32 bits of the result */
static inline fx32 WMul(fx64 w, fx32 x)
{
    return (fx32)((w * x) >> 12);
}

static void AddWeighted33(MtxFx33* sum, fx64 w, const MtxFx33* n)
{
    sum->_00 += WMul(w, n->_00);
    sum->_01 += WMul(w, n->_01);
    sum->_02 += WMul(w, n->_02);
    sum->_10 += WMul(w, n->_10);
    sum->_11 += WMul(w, n->_11);
    sum->_12 += WMul(w, n->_12);
    sum->_20 += WMul(w, n->_20);
    sum->_21 += WMul(w, n->_21);
    sum->_22 += WMul(w, n->_22);
}

/* the 4x3 part of a 4x4 matrix */
static void AddWeighted43From44(MtxFx43* sum, fx64 w, const MtxFx44* m)
{
    sum->_00 += WMul(w, m->_00);
    sum->_01 += WMul(w, m->_01);
    sum->_02 += WMul(w, m->_02);
    sum->_10 += WMul(w, m->_10);
    sum->_11 += WMul(w, m->_11);
    sum->_12 += WMul(w, m->_12);
    sum->_20 += WMul(w, m->_20);
    sum->_21 += WMul(w, m->_21);
    sum->_22 += WMul(w, m->_22);
    sum->_30 += WMul(w, m->_30);
    sum->_31 += WMul(w, m->_31);
    sum->_32 += WMul(w, m->_32);
}

// NODEMIX: blends the envelope matrices of several joints
// c[1]: matrix stack slot for the result, c[2]: number of joints,
// then per joint: stack slot of its matrix, joint index, weight (0-255 -> fx32 by << 4)
void G3d_SBCRender_SKN(NNSG3dRS* rs, u32 opt)
{
    NNSG3dResMdl* mdl = rs->pRenderObj->resMdl;
    const UnkEvpMtx* evp = (const UnkEvpMtx*)((u8*)mdl + mdl->ofsEvpMtx);
    u32 numMtx = rs->c[2];
    const u8* p = rs->c + 3;
    fx64 w = 0;
    const MtxFx33* pN = NULL;
    u32 i;
    struct {
        MtxFx43 m;
        MtxFx33 n;
    } sum;
    MtxFx43 sumN;

    MI_CpuFill(0, &sum, sizeof(sum));

    func_0206dcf0();  /* flush the geometry buffer: the ports are written directly below */
    PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_PROJECTION);
    PC_GxCommand(GX_PORT_MTX_STORE, 1);
    PC_GxCommand(GX_PORT_MTX_IDENTITY, 0);
    PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_POSITION_VECTOR);

    for (i = 0; i < numMtx; i++) {
        u32 idxJnt = p[1];
        BOOL cached = BitVecCheck(rs->isScaleCacheOne, idxJnt);
        UnkEvpCache* cache = &NNS_G3dRSOnGlb.evpCache[idxJnt];

        if (!cached) {
            /* the joint's matrix times its envelope matrix, computed by the geometry engine */
            BitVecSet(rs->isScaleCacheOne, idxJnt);
            PC_GxCommand(GX_PORT_MTX_RESTORE, p[0]);
            PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_POSITION);
            func_02065050(&evp[idxJnt].m);
        }

        /* the previous joint's normal matrix, read after this joint's commands were sent (as the asm) */
        if (i != 0) {
            AddWeighted33(&sum.n, w, pN);
        }

        if (!cached) {
            while (G3X_GetClipMtx(&cache->m)) {
            }
            PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_POSITION_VECTOR);
            func_0206506c(&evp[idxJnt].invN);
        }

        w = (fx64)(p[2] << 4);
        AddWeighted43From44(&sum.m, w, &cache->m);
        p += 3;

        pN = &NNS_G3dRSOnGlb.evpCache[idxJnt].n;
        if (!cached) {
            while (func_020653d8((MtxFx33*)pN)) {
            }
        }
    }

    /* the last joint's normal matrix (the asm reads pN even when there was no joint; w is 0 then) */
    if (numMtx != 0) {
        AddWeighted33(&sum.n, w, pN);
    }

    /* The DS loads the 3x3 sum as a 4x3 matrix whose last row is the 3 words
       after it on the stack (the vector matrix ignores it): here 0. */
    sumN._00 = sum.n._00;
    sumN._01 = sum.n._01;
    sumN._02 = sum.n._02;
    sumN._10 = sum.n._10;
    sumN._11 = sum.n._11;
    sumN._12 = sum.n._12;
    sumN._20 = sum.n._20;
    sumN._21 = sum.n._21;
    sumN._22 = sum.n._22;
    sumN._30 = 0;
    sumN._31 = 0;
    sumN._32 = 0;

    G3_LoadMtx43(&sumN);
    PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_POSITION);
    G3_LoadMtx43(&sum.m);
    PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_PROJECTION);
    PC_GxCommand(GX_PORT_MTX_RESTORE, 1);
    PC_GxCommand(GX_PORT_MTX_MODE, MTXMODE_POSITION_VECTOR);
    PC_GxCommand(GX_PORT_MTX_STORE, rs->c[1]);
    rs->c += (rs->c[2] + 1) * 3;
}
