#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/fld/FLDObject.hpp"
#include "main/fld/Coll.hpp"
#include "main/object/ModelObject.hpp"
#include "main/dss/Render.hpp"
#include "main/dss/PaletteEffect.hpp"

struct FldStage;
struct FldCollision;

int fldBoxTest(VecFx32* pos, VecFx32* rot, VecFx32* scale, VecFx32* box, dss::Fix32* rate);
void resetGlbMatrix();  // DQV: not static

struct FldStage : RenderScene {
    // DQV offsets (DQV's constructor)
    int flags_;                                 // 0x008  DQV: bit 0 set by unkfunc_dqv_0206a8e8
    Render* m_render;                           // 0x00C  DQV
    DqvDataObject m_data;                       // 0x010  DQV (DQIV: LZDataObject)
    DataObject m_model;                         // 0x020
    DataObject m_texture;                       // 0x030
    DataObject m_coll;                          // 0x040
    ModelResource m_anim;                      // 0x050
    fld::FLDObject m_fld;                       // 0x05C (0x618 long in DQV)
    dss::Fix32Vector3 scale_;                   // 0x674
    int collisionFlag_;                         // 0x680
    int collisionDrawFlag_;                     // 0x684
    int exitType_;                              // 0x688
    char path_[32];                             // 0x68C
    int obj_index[128];                         // 0x6AC
    int pool_counter;                           // 0x8AC
    int extraObjectNum_;                        // 0x8B0
    int unk_8b4;                                // 0x8B4
    int unk_8b8;                                // 0x8B8
    int unk_8bc;                                // 0x8BC

    FldStage();
    ~FldStage();
    void setRender(Render* render);
    void unkfunc_dqv_0206a8e8(int flag);         // DQV: sets or clears bit 0 of flags_
    void unkfunc_dqv_0206a684(int a);            // DQV: setup; a: the model's textures cut off its data after
    void unkfunc_dqv_0206a898();                 // DQV: cuts the model's texture block off the stage data
    void unkfunc_dqv_0206a900();                 // DQV: the sepia look when flags_ bit 0 asks for it
    static int getDrawTick();                    // DQV: the last draw's ticks (a file static)
    void terminate();
    virtual void setup();
    virtual void cleanup();
    void setPath(const char* path);
    bool isExist(char* name);
    void load(char* name);
    virtual void draw();
    void execAnime();
    dss::Fix32 getCameraLimitR();
    dss::Fix32 getCameraLimitL();
    void eraseObject(int uid, int flag);
    void setMapUidOnOff(int uid, int flag);
    int eventAnim(int anim, int frame);
    void repop(int uid);
    void commonAnim(int obj, int frame);
    void animLocation(int id, int frame, int uidFlag);
    void setAnimLocation(int obj, int frame);
    void setAlpha(int obj, int alpha);
    void setFldColl(FldCollision* coll);
    bool collGetPolygonPos(int poly, dss::Fix32Vector3* pos);
    int collCrossCheckPoly(dss::Fix32Vector3& start, dss::Fix32Vector3& end, dss::Fix32* dist, int all);
    int collCrossCheckOtherNo(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int no, dss::Fix32* dist);
    void setRotObjectUid(int uid, dss::Fix32Vector3& rot);
    int collGetPoly(int poly, COLL_POLY* out);
    void setPosByObjectID(int id, dss::Fix32Vector3& pos);
    void addGroupPos(int mask, dss::Fix32Vector3& add);  // DQV: moves the map objects whose flags have a bit of mask
    void addGroupRot(int mask, dss::Fix32Vector3& add);  // DQV: turns them
    static dss::Fix32Vector3 getFx32Vector3(const VecFx32& vec);
    static VecFx32 getVecFx32(const dss::Fix32Vector3& vec);
    bool getObjectIn(int uid, dss::Fix32Vector3& pos);
    int getObjWallNo(int obj, int wall);
    int getObjWallPolyNo(int obj, int wall);
    // DQV's files disagree on the result type: TownActionCalculate.cpp sees an int
    // (it sign-extends the result), others a short (same symbol either way)
#ifndef FLDSTAGE_ROT_IDX_TYPE
#define FLDSTAGE_ROT_IDX_TYPE short
#endif
    FLDSTAGE_ROT_IDX_TYPE getObjectRotIdxY(int obj);
    VecFx32 getUidPos(int uid);
    int* GetMapUidObj(int uid);
    int IsCommonAnimationEnd(int uid);          // DQV: int (__cmd_map_animation_b tests it)
    COLL_ADD_RESULT_TYPE addBoxCollistion(dss::Fix32Vector3& center, short dir, dss::Fix32Vector3& vec, int& extraId, int& allocFlag);  // DQV: dir
    int getPolyNoBySurfaceId(int surface, int index);
    void addMovePosByObjNo(int obj, dss::Fix32Vector3& move);
    int getCrossPolygonOtherSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int count, int* poly, dss::Fix32* dist, int all);  // DQV: int surface ids

    int collCrossCheck(VecFx32& start, VecFx32& end, int poly, fx32* dist) {
        if (poly == 0) {
            m_fld.m_cross_pos = start;
            func_02062f98(&end, &start, &m_fld.m_cross_dir);
            func_020630ec(&m_fld.m_cross_dir, &m_fld.m_cross_dir);
            m_fld.m_cross_len = func_0206338c(&start, &end);
        }
        return coll_CrossCheck(m_fld.m_coll, &m_fld.m_cross_pos, &m_fld.m_cross_dir, m_fld.m_cross_len, poly, dist);
    }
};

