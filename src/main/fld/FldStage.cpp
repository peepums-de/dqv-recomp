// Dragon Quest V: from DQIV-DECOMP's src/main/fld/FldStage.cpp, reworked as DQV has it (Thumb)
#pragma ipa file
#include "main/fld/FldStage.hpp"
#include "main/fld/FldCollision.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/data/FileLoader.hpp"
#include "main/text/TextAPI.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/script/sys/ScriptParam.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/object/DSSAObject.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"
#include "nnsys/g3d.hpp"
#include "main/dss/ModelResource.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/Matrix43.hpp"

static int drawTick;

// DQV has the file's strings after its vtable (this compiler puts them before): kept outside
extern "C" const char data_0209af64[];  // "%s"
extern "C" const char data_0209af68[];  // "%s/%s.lz"

extern "C" unsigned int func_0207e7f4(void* heap, void* block, unsigned int size);  // resizes a heap block
void** getAppHeap(DssHeap* heap);  // (UnkMemory.cpp)

THUMB FldStage::FldStage() : flags_(0)
{
    collisionFlag_ = 0;
    collisionDrawFlag_ = 0;
    unk_8b4 = 1;
    unk_8b8 = 1;
    unk_8bc = 1;
    extraObjectNum_ = 0;
    scale_.set(1, 1, 1);
    m_render = NULL;
}

THUMB FldStage::~FldStage()
{
}

THUMB void FldStage::setRender(Render* render)
{
    m_render = render;
}

THUMB void FldStage::terminate()
{
}

THUMB void FldStage::setup()
{
    unkfunc_dqv_0206a684(1);
}

// DQV: setup, the model's textures released from the data (a: in VRAM only) when a is set
THUMB void FldStage::unkfunc_dqv_0206a684(int a)
{
    if (m_render) {
        attachRender(m_render);
    }
    m_anim.setup(m_model.getAddr());
    void* model = m_model.getAddr();
    void* texture = m_texture.getAddr();
    void* coll = m_coll.getAddr();
    m_fld.Setup(model, texture, coll, (int)*getHeap0(&g_appHeap));
    unkfunc_dqv_0206a900();
    if (a) {
        unkfunc_dqv_0206a898();
    }
    dss::Fix32Vector3 scale(1, 1, 1);
    setPaletteRgbRate(0, scale);
    int color = m_fld.m_scene->backColor;
    setBackgroundColor((color & 0xff) >> 3, ((color >> 8) & 0xff) >> 3, ((color >> 16) & 0xff) >> 3);
    if (m_fld.m_coll) {
        extraObjectNum_ = 0;
    }
}

THUMB void FldStage::cleanup()
{
    setBackgroundColor(0, 0, 0);
    detachRender();
    m_fld.Final();
    m_model.cleanup();
    m_texture.cleanup();
    m_coll.cleanup();
    m_anim.cleanup();
    m_data.cleanup();
}

THUMB void FldStage::setPath(const char* path)
{
    dss::sprintf(path_, data_0209af64, path);
}

THUMB bool FldStage::isExist(char* name)
{
    char buf[0x80];
    dss::sprintf(buf, data_0209af68, path_, name);
    return dss::g_File.isExist(buf, 1) != 0;
}

THUMB void FldStage::load(char* name)
{
    char buf[0x80];
    dss::sprintf_s(buf, sizeof(buf), data_0209af68, path_, name);
    m_data.setup(buf, 1, 1);
    m_texture.setup(getArchiveFile(m_data.getAddr(), 0));
    if (getArchiveFileSize(m_data.getAddr(), 1)) {
        m_coll.setup(getArchiveFile(m_data.getAddr(), 1));
    }
    m_model.setup(getArchiveFile(m_data.getAddr(), 2));
    if (m_coll.getAddr()) {
        collisionFlag_ = 1;
    }
}

// DQV: the model's texture block (uploaded to VRAM by Setup) cut off its data:
// the model ends where its texture began, and the archive's heap block shrinks
THUMB void FldStage::unkfunc_dqv_0206a898()
{
    unsigned char* model = (unsigned char*)m_model.getAddr();
    unsigned char* tex = (unsigned char*)func_0206e8d0(model);
    unsigned int texSize = *(unsigned int*)(tex + 4);
    void** heap = getAppHeap(&g_appHeap);
    void* data = m_data.getAddr();
    func_0207e7f4(*heap, data, m_data.getSize() - texSize);
    *(unsigned short*)(model + 0xe) = 1;
    *(unsigned int*)(model + 8) = tex - model;
}

THUMB void FldStage::unkfunc_dqv_0206a8e8(int flag)
{
    if (flag) {
        flags_ |= 1;
    } else {
        flags_ &= ~1;
    }
}

// DQV: the sepia look, when asked for (flags_ bit 0)
THUMB void FldStage::unkfunc_dqv_0206a900()
{
    if (flags_ & 1) {
        applyModelPaletteSepia(getLastModelTexture());
        m_fld.SetSepia();
        m_fld.setVertexColor(0x7fff);
        flags_ &= ~1;
    }
}

THUMB void FldStage::draw()
{
    drawTick = getTick();
    resetGlbMatrix();
    m_fld.calc();
    resetGlbMatrix();
    if (collisionDrawFlag_ == 0) {
        func_0206ae30((VecFx32*)&scale_);
        m_fld.draw();
    }
    resetGlbMatrix();
    drawTick = getTick() - drawTick;
}

THUMB void FldStage::execAnime()
{
    m_anim.reloadTexture();
}

THUMB int FldStage::getDrawTick()
{
    return drawTick;
}

THUMB void resetGlbMatrix()
{
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 trans = { 0, 0, 0 };
    MtxFx33 rot;
    func_02061b88(&rot);
    func_0206ae30(&scale);
    func_02067940(&rot, &data_0210cf28.prmBaseRot);
    data_0210cf28.flag &= ~0xa4;
    func_0206ae08((dss::Fix32Vector3*)&trans);
    func_0206adcc();
}

THUMB dss::Fix32 FldStage::getCameraLimitR()
{
    return dss::Fix32(m_fld.m_scene->cameraLimitR);
}

THUMB dss::Fix32 FldStage::getCameraLimitL()
{
    return dss::Fix32(m_fld.m_scene->cameraLimitL);
}

THUMB void FldStage::eraseObject(int uid, int flag)
{
    m_fld.CollEraseMapUid(uid);
    m_fld.SetMapUidOnOff(uid, flag);
}

THUMB void FldStage::setMapUidOnOff(int uid, int flag)
{
    m_fld.SetMapUidOnOff(uid, flag);
}

THUMB int FldStage::eventAnim(int anim, int frame)
{
    if (frame == 0) {
        m_fld.setEventAnimation(anim);
        return 1;
    }
    if (m_fld.getMapObjAnimFrame(frame) == m_fld.getMapObjAnimFrameMax(frame)) {
        m_fld.setEventAnimation(anim);
        return 1;
    }
    return 0;
}

THUMB void FldStage::repop(int uid)
{
    int* list = GetMapUidObj(uid);
    for (int i = 0; i < pool_counter; i++) {
        m_fld.SetMapObjOnOff(list[i], 0);
        m_fld.SetCommonAnimation(list[i], 0);
        coll_ResetObjId(m_fld.m_coll, list[i]);
    }
}

THUMB void FldStage::commonAnim(int obj, int frame)
{
    m_fld.SetCommonAnimation(obj, frame);
}

THUMB void FldStage::animLocation(int id, int frame, int uidFlag)
{
    if (uidFlag == 1) {
        int* list = GetMapUidObj(id);
        for (int i = 0; i < pool_counter; i++) {
            setAnimLocation(list[i], frame);
        }
        return;
    }
    setAnimLocation(id, frame);
}

THUMB void FldStage::setAnimLocation(int obj, int frame)
{
    if (m_fld.IsCommonAnimationEnd(obj) == 1) {
        m_fld.SetCommonAnimation(obj, 0);
        coll_ResetObjId(m_fld.m_coll, obj);
    }
    if (frame == 0) {
        coll_EraseObjId(m_fld.m_coll, obj);
        m_fld.SetMapObjOnOff(obj, 1);
        return;
    }
    if (m_fld.GetCommonAnimationNum(obj) < frame) {
        return;
    }
    if (frame == m_fld.GetCommonAnimationNo(obj)) {
        return;
    }
    m_fld.SetCommonAnimation(obj, frame);
}

THUMB void FldStage::setAlpha(int obj, int alpha)
{
    m_fld.SetMapObjAlpha(obj, alpha, 0);
}

THUMB void FldStage::setFldColl(FldCollision* coll)
{
    coll->m_collisionFlag = &collisionFlag_;
    coll->m_fld = &m_fld;
    coll->m_coll = &m_coll;
}

THUMB bool FldStage::collGetPolygonPos(int poly, dss::Fix32Vector3* pos)
{
    COLL_POLY p;
    *pos *= 0;
    if (!coll_GetPoly(m_fld.m_coll, poly, &p)) {
        return false;
    }
    if (p.type & 1) {
        for (int i = 0; i < 4; i++) {
            pos->vx.value += p.vertex[i].x;
            pos->vy.value += p.vertex[i].y;
            pos->vz.value += p.vertex[i].z;
        }
        *pos /= 4;
    } else {
        for (int i = 0; i < 3; i++) {
            pos->vx.value += p.vertex[i].x;
            pos->vy.value += p.vertex[i].y;
            pos->vz.value += p.vertex[i].z;
        }
        *pos /= 3;
    }
    return true;
}

THUMB void FldStage::addGroupPos(int mask, dss::Fix32Vector3& add)
{
    for (int i = 0; i < m_fld.m_map->obj_num; i++) {
        fld::FLD_MAP_OBJ* obj = m_fld.GetMapObjPtr(i);
        if (obj && (obj->flag & mask)) {
            m_fld.AddMapObjPosFX32(i, (VecFx32*)&add);
        }
    }
}

THUMB void FldStage::addGroupRot(int mask, dss::Fix32Vector3& add)
{
    for (int i = 0; i < m_fld.m_map->obj_num; i++) {
        fld::FLD_MAP_OBJ* obj = m_fld.GetMapObjPtr(i);
        if (obj && (obj->flag & mask)) {
            m_fld.AddMapObjRotFX32(i, (VecFx32*)&add);
        }
    }
}

THUMB int FldStage::collCrossCheckPoly(dss::Fix32Vector3& start, dss::Fix32Vector3& end, dss::Fix32* dist, int all)
{
    VecFx32 s;
    VecFx32 e;
    fx32 d;
    s.x = start.vx.value;
    s.y = start.vy.value;
    s.z = start.vz.value;
    e.x = end.vx.value;
    e.y = end.vy.value;
    e.z = end.vz.value;

    int poly = 0;
    int ret = -1;
    fx32 min = 0x7ffffff;
    while ((poly = collCrossCheck(s, e, poly, &d)) != -1) {
        if (coll_GetSurface(m_fld.m_coll, poly) != -1 && !all) {
            poly++;
            continue;
        }
        d = absInt(d);
        if (d < min) {
            ret = poly;
            min = d;
        }
        poly++;
    }
    dist->value = min;
    return ret;
}

THUMB int FldStage::collGetPoly(int poly, COLL_POLY* out)
{
    return coll_GetPoly(m_fld.m_coll, poly, out);
}

THUMB void FldStage::setPosByObjectID(int id, dss::Fix32Vector3& pos)
{
    m_fld.SetMapObjPosFX32(id, (VecFx32*)&pos);
}

THUMB dss::Fix32Vector3 FldStage::getFx32Vector3(const VecFx32& vec)
{
    dss::Fix32Vector3 ret;
    ret.vx.value = vec.x;
    ret.vy.value = vec.y;
    ret.vz.value = vec.z;
    return ret;
}

THUMB VecFx32 FldStage::getVecFx32(const dss::Fix32Vector3& vec)
{
    VecFx32 ret;
    ret.x = vec.vx.value;
    ret.y = vec.vy.value;
    ret.z = vec.vz.value;
    return ret;
}

THUMB bool FldStage::getObjectIn(int uid, dss::Fix32Vector3& pos)
{
    int i;
    bool in = false;
    COLL_POLY poly;
    VecFx32 p = getVecFx32(pos);
    int minX = 0x7fffffff;
    int minZ = 0x7fffffff;
    int maxX = 0x80000000;
    int maxZ = 0x80000000;

    i = coll_GetPolyNoByMapObj(m_fld.m_coll, uid, 0);
    if (i != -1) do {
        in = true;
        coll_GetPoly(m_fld.m_coll, i, &poly);
        int lx = poly.bbox[0].x <= poly.bbox[1].x ? poly.bbox[0].x : poly.bbox[1].x;
        int hx = poly.bbox[0].x >= poly.bbox[1].x ? poly.bbox[0].x : poly.bbox[1].x;
        int lz = poly.bbox[0].z <= poly.bbox[1].z ? poly.bbox[0].z : poly.bbox[1].z;
        int hz = poly.bbox[0].z >= poly.bbox[1].z ? poly.bbox[0].z : poly.bbox[1].z;
        if (lx < minX) minX = lx;
        if (hx > maxX) maxX = hx;
        if (lz < minZ) minZ = lz;
        if (hz > maxZ) maxZ = hz;
        i = coll_GetPolyNoByMapObj(m_fld.m_coll, uid, i + 1);
    } while (i != -1);
    if (in == true) {
        if (p.x < minX || p.x > maxX || p.z < minZ || p.z > maxZ) {
            in = false;
        }
    }
    return in;
}

THUMB int FldStage::getObjWallPolyNo(int obj, int wall)
{
    int poly = coll_GetPolyNoByMapObj(m_fld.m_coll, obj, 0);
    if (poly == -1) {
        return -1;
    }
    poly += wall;
    if (obj != coll_GetObjId(m_fld.m_coll, poly)) {
        poly = -1;
    }
    return poly;
}

THUMB short FldStage::getObjectRotIdxY(int obj)
{
    return m_fld.GetMapObjRotFX32(obj)->y;
}

THUMB VecFx32 FldStage::getUidPos(int uid)
{
    VecFx32 pos;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    fld::FLD_MAP* map = m_fld.m_map;
    int* list = GetMapUidObj(uid);
    int count = pool_counter;
    for (int i = 0; i < count; i++) {
        pos.x += map->obj[list[i]].pos.x;
        pos.y += map->obj[list[i]].pos.y;
        pos.z += map->obj[list[i]].pos.z;
    }
    pos.x /= count;
    pos.y /= count;
    pos.z /= count;
    return pos;
}

THUMB int* FldStage::GetMapUidObj(int uid)
{
    pool_counter = 0;
    fld::FLD_MAP* map = m_fld.m_map;
    for (int i = 0; i < 128; i++) {
        obj_index[i] = -1;
    }
    if (uid <= 0) {
        return obj_index;
    }
    for (int i = 0; i < map->obj_num; i++) {
        short index = map->index[i];
        if (index >= 0 && uid == map->obj[index].uid) {
            obj_index[pool_counter] = i;
            pool_counter++;
        }
    }
    return obj_index;
}

THUMB int FldStage::IsCommonAnimationEnd(int uid)
{
    int* list = GetMapUidObj(uid);
    for (int i = 0; i < pool_counter; i++) {
        if (m_fld.IsCommonAnimationEnd(list[i]) == 0) {
            return false;
        }
    }
    return true;
}

THUMB int fldBoxTest(VecFx32* pos, VecFx32* rot, VecFx32* scale, VecFx32* box, dss::Fix32* rate)
{
    int result;
    G3_PushMtx();
    G3_Translate(pos->x, pos->y, pos->z);
    G3_RotY(FX_SinIdx((unsigned short)rot->y), FX_CosIdx((unsigned short)rot->y));
    G3_RotX(FX_SinIdx((unsigned short)rot->x), FX_CosIdx((unsigned short)rot->x));
    G3_RotZ(FX_SinIdx((unsigned short)rot->z), FX_CosIdx((unsigned short)rot->z));
    G3_Scale(scale->x, scale->y, scale->z);
    G3_Scale(rate->value, rate->value, rate->value);
    REG_GFX_FIFO_BOX_TEST = box->x;
    REG_GFX_FIFO_BOX_TEST = box->y;
    REG_GFX_FIFO_BOX_TEST = box->z;
    while (G3_GetBoxTestResult(&result)) {
    }
    G3_PopMtx(1);
    return result;
}

THUMB COLL_ADD_RESULT_TYPE FldStage::addBoxCollistion(dss::Fix32Vector3& center, short dir, dss::Fix32Vector3& vec, int& extraId, int& allocFlag)
{
    if (extraObjectNum_ == 0) {
        extraObjectNum_ = m_fld.m_map->uid_num + 100;
    }
    short objId;
    if (extraId == -1) {
        objId = extraObjectNum_;
    } else {
        objId = extraId;
    }

    // DQV: the box turned by dir (round Y)
    dss::Matrix43 rot;
    rot.unkfunc_020886d0(dir);
    dss::Fix32Vector3 p[4];
    dss::Fix32Vector3 normal;
    dss::Fix32Vector3 work;
    COLL_POLY poly;
    COLL_ADD_RESULT_TYPE ret;

    poly.obj_id = objId;
    poly.type = poly.type | 0x101;
    poly.id = 0;
    poly.flag = 0;

    // face 0
    p[0].vy = p[3].vy = vec.vy * -1;
    p[2].vy = p[1].vy = vec.vy;
    for (int i = 0; i < 4; i++) {
        p[i].vx = vec.vx * -1;
        p[i].vz = vec.vz;
    }
    p[3].vz *= -1;
    p[2].vz *= -1;
    normal.set(-FX32_ONE, 0, 0);
    normal = rot * normal;
    poly.normal = getVecFx32(normal);
    for (int i = 0; i < 4; i++) {
        work = center + rot * p[i];
        poly.vertex[i] = getVecFx32(work);
    }
    ret = coll_AddCollPoly2(extraId, 0, m_fld.m_coll, &poly, &m_fld.m_allocator, allocFlag);
    if (ret != RESULT_OK) {
        return ret;
    }

    // face 1
    for (int i = 0; i < 4; i++) {
        p[i].vx = vec.vx;
        p[i].vz = vec.vz * -1;
    }
    p[0].vx *= -1;
    p[1].vx *= -1;
    normal.set(0, 0, -FX32_ONE);
    normal = rot * normal;
    poly.normal = getVecFx32(normal);
    for (int i = 0; i < 4; i++) {
        work = center + rot * p[i];
        poly.vertex[i] = getVecFx32(work);
    }
    ret = coll_AddCollPoly2(extraId, 1, m_fld.m_coll, &poly, &m_fld.m_allocator, allocFlag);
    if (ret != RESULT_OK) {
        return ret;
    }

    // face 2
    for (int i = 0; i < 4; i++) {
        p[i].vx = vec.vx;
        p[i].vz = vec.vz;
    }
    p[0].vz *= -1;
    p[1].vz *= -1;
    normal.set(FX32_ONE, 0, 0);
    normal = rot * normal;
    poly.normal = getVecFx32(normal);
    for (int i = 0; i < 4; i++) {
        work = center + rot * p[i];
        poly.vertex[i] = getVecFx32(work);
    }
    ret = coll_AddCollPoly2(extraId, 2, m_fld.m_coll, &poly, &m_fld.m_allocator, allocFlag);
    if (ret != RESULT_OK) {
        return ret;
    }

    // face 3
    for (int i = 0; i < 4; i++) {
        p[i].vx = vec.vx;
        p[i].vz = vec.vz;
    }
    p[3].vx *= -1;
    p[2].vx *= -1;
    normal.set(0, 0, FX32_ONE);
    normal = rot * normal;
    poly.normal = getVecFx32(normal);
    for (int i = 0; i < 4; i++) {
        work = center + rot * p[i];
        poly.vertex[i] = getVecFx32(work);
    }
    ret = coll_AddCollPoly2(extraId, 3, m_fld.m_coll, &poly, &m_fld.m_allocator, allocFlag);
    if (ret != RESULT_OK) {
        return ret;
    }

    extraObjectNum_++;
    extraId = objId;
    return RESULT_OK;
}

THUMB void FldStage::addMovePosByObjNo(int obj, dss::Fix32Vector3& move)
{
    VecFx32 v = getVecFx32(move);
    m_fld.CollAddPolyPosByMapObj(obj, &v);
}

THUMB int FldStage::getCrossPolygonOtherSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int count, int* polyOut, dss::Fix32* dist, int all)
{
    int found = 0;
    fx32 d;
    VecFx32 s = getVecFx32(start);
    VecFx32 e = getVecFx32(end);
    int poly = 0;
    int ret = -1;
    fx32 min = 0x7ffffff;
    int floorNum = m_fld.m_coll->floor_poly_size;

    while ((poly = collCrossCheck(s, e, poly, &d)) != -1) {
        if (!all && poly < floorNum) {
            poly++;
            continue;
        }
        int hit = 0;
        for (int i = 0; i < count; i++) {
            int attr = coll_GetSurface(m_fld.m_coll, poly);
            if ((attr & 0xffff0000) == surface[i]) {
                hit = 1;
            }
        }
        if (hit == 1) {
            poly++;
            continue;
        }
        // DQV: hits from behind do not count
        if (d < 0) {
            poly++;
            continue;
        }
        d = absInt(d);
        if (d < min) {
            ret = poly;
            min = d;
        }
        found++;
        poly++;
    }
    *polyOut = ret;
    if (dist) {
        dist->value = min;
    }
    return found;
}
