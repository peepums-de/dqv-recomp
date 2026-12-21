// Dragon Quest V: from DQIV-DECOMP's libs/NitroSystem/src/g3d/g3d_mdl.c, compiled as Thumb as in DQV
#include "g3d_internal.h"
#pragma thumb on

/* DQV's NitroSystem checks every lookup for NULL (DQIV's does not) */
static inline NNSG3dResMat* GetMat(const NNSG3dResMdl* mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat*)((u8*)mdl + mdl->ofsMat);
    }
    return NULL;
}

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

// Sets or clears flag bits of all the materials of a model
void func_0206e424(NNSG3dResMdl* mdl, BOOL enable, u32 flag) {
    u32 numMat;
    u32 i;
    NNSG3dResMat* mat;

    numMat = mdl->info.numMat;  /* DQV: read first */
    mat = GetMat(mdl);

    for (i = 0; i < numMat; i++) {
        NNSG3dResMatData* data = GetMatDataByIdxSafe(mat, i);
        if (enable) {
            data->flag |= flag;
        } else {
            data->flag &= ~flag;
        }
    }
}

// Sets or clears polygon attribute mask bits of all the materials of a model
void func_0206e484(NNSG3dResMdl* mdl, BOOL enable, u32 flag) {
    u32 numMat;
    u32 i;
    NNSG3dResMat* mat;

    numMat = mdl->info.numMat;  /* DQV: read first */
    mat = GetMat(mdl);

    for (i = 0; i < numMat; i++) {
        NNSG3dResMatData* data = GetMatDataByIdxSafe(mat, i);
        if (enable) {
            data->polyAttrMask |= flag;
        } else {
            data->polyAttrMask &= ~flag;
        }
    }
}

// Sets the diffuse color of a material
void func_0206e4e4(NNSG3dResMdl* mdl, u32 matID, u16 col) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    data->diffAmb = (data->diffAmb & ~0x7fff) | col;
}

// Sets the ambient color of a material
void func_0206e528(NNSG3dResMdl* mdl, u32 matID, u16 col) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    data->diffAmb = (data->diffAmb & ~0x7fff0000) | (col << 16);
}

// Sets the specular color of a material
void func_0206e56c(NNSG3dResMdl* mdl, u32 matID, u16 col) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    data->specEmi = (data->specEmi & ~0x7fff) | col;
}

// Sets the emission color of a material
void func_0206e5b0(NNSG3dResMdl* mdl, u32 matID, u16 col) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    data->specEmi = (data->specEmi & ~0x7fff0000) | (col << 16);
}

// Sets the alpha of a material
void func_0206e5f4(NNSG3dResMdl* mdl, u32 matID, u32 alpha) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    data->polyAttr = (data->polyAttr & ~0x1f0000) | (alpha << 16);
}

// Gets the alpha of a material
u32 func_0206e630(const NNSG3dResMdl* mdl, u32 matID) {
    NNSG3dResMatData* data = GetMatDataByIdxSafe(GetMat(mdl), matID);
    return (data->polyAttr & 0x1f0000) >> 16;
}
#pragma thumb reset
