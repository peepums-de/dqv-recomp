// Dragon Quest V: from DQIV-DECOMP's src/ov006/book/BookSystem.cpp, changed to DQV's
#include "ov006/BookSystem.hpp"
#include "main/dss/RenderObject.hpp"
#include "ov006/BookCamera.hpp"
#include "ov006/BookMonsterDraw.hpp"
#include "ov016/MaterielMenu_PICTUREBOOK/MaterielMenu_PICTUREBOOK.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/data/LevelData.hpp"

THUMB BookSystem::BookSystem()
{
}

THUMB BookSystem::~BookSystem()
{
}

THUMB BookSystem* BookSystem::getSingleton()
{
    static BookSystem m_singleton;
    return &m_singleton;
}

THUMB void BookSystem::initialize()
{
    char path[128];
    dss::Fix32 scl;
    scl.value = 0x120;
    DSSAObject::setDefaultScale(scl);
    DSSAObject::setPriority(1);
    EffectParamData::load();
    MonsterAnimData::load();
    render_.setupRender();
    BookCamera::getSingleton()->initialize();
    BookMonsterDraw::getSingleton()->initialize();
    monsterNo_ = 0;
    BookMonsterDraw::getSingleton()->setup(0);
    gMaterielMenu_PICTUREBOOK_ROOT.open();
    scl.value = 0x120;
    DSSAObject::setDefaultScale(scl);
    DSSAObject::setPriority(1);
    dss::sprintf_s(path, sizeof(path), "data/2d/map/encyclopedia.tex");
    sprite_.loadFile(path, 0);
    sprite_.setMainScreen();
    sprite_.setAlpha(0x1f);
    sprite_.setPolygonID(0x20);
}

THUMB void BookSystem::terminate()
{
    BookMonsterDraw::getSingleton()->terminate();
    BookCamera::getSingleton()->terminate();
    render_.cleanupRender();
    sprite_.unload();
    EffectParamData::unload();
    MonsterAnimData::unload();
}

THUMB void BookSystem::execute()
{
    if (gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_) {
        BookMonsterDraw::getSingleton()->execute();
    }
}

THUMB void BookSystem::draw()
{
    BookCamera::getSingleton()->draw();
    render_.drawAll();
    if (gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_) {
        BookMonsterDraw::getSingleton()->draw();
    }
    setupOrtho2DBackground();
    sprite_.draw();
}
