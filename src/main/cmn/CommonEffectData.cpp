// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/CommonEffectData.cpp, changed to DQV's
#pragma ipa file
#include "main/cmn/CommonEffectData.hpp"
#include "main/cmn/CommonEffectResource.hpp"
#include "main/cmn/CommonEffect.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/script/sys/ScriptParam.hpp"

THUMB cmn::CommonEffectResource::CommonEffectResource()
{
}

THUMB cmn::CommonEffectResource::~CommonEffectResource()
{
}

THUMB void cmn::CommonEffectResource::initialize()
{
    maxStorage_ = 5;
    ResourceStorage::initialize();
}

THUMB void cmn::CommonEffectResource::terminate()
{
    ResourceStorage::terminate();
}

THUMB cmn::CommonEffectData* cmn::CommonEffectResource::getResource(int id)
{
    return &storage_[ResourceStorage::getResource(id)];
}

THUMB int cmn::CommonEffectResource::loadResource(int id)
{
    int area = getEmptyArea();
    storage_[area].setup(id);
    return area;
}

THUMB void cmn::CommonEffectResource::releaseResource(int id)
{
    storage_[getResourceArea(id)].cleanup();
}

THUMB int cmn::CommonEffectResource::getResourceStock()
{
    int stock = 0;
    for (unsigned int i = 0; i < 5; i++) {
        if (!storage_[i].isEnable()) {
            stock++;
        }
    }
    return stock;
}

THUMB cmn::CommonEffectSimple::CommonEffectSimple()
{
    effectData_ = 0;
}

THUMB cmn::CommonEffectSimple::~CommonEffectSimple()
{
}

THUMB int cmn::CommonEffectSimple::isEnable()
{
    return effectData_ != 0;
}

THUMB cmn::CommonEffectFlat::CommonEffectFlat()
{
}

THUMB cmn::CommonEffectFlat::~CommonEffectFlat()
{
}

THUMB void cmn::CommonEffectFlat::setup(CommonEffectData* data, int flag)
{
    effectData_ = data;
    texture_ = data->getTextureData();
    dssaEffect_.setup(effectData_->getAnimationData());
    dssaEffect_.setTexture(texture_);
    dssaEffect_.type_ = DSSAObjectWithCamera::Near;
    if (effectData_->isPamEnable()) {
        paletteAnim_.anim_.setup(effectData_->getPaletteAnimData());
        paletteAnim_.texture_ = (TextureObject*)texture_;
        paletteAnim_.colorCount_ = paletteAnim_.anim_.getColorCount();
    }
    rate_.value = 0x1000;
}

THUMB void cmn::CommonEffectFlat::cleanup(int flag)
{
    if (!isEnable()) {
        return;
    }
    paletteAnim_.unkfunc_0205b648();
    dssaEffect_.cleanup();
    effectData_ = 0;
}

THUMB void cmn::CommonEffectFlat::draw()
{
    dssaEffect_.draw();
    dssaEffect_.execute();
    if (effectData_->isPamEnable()) {
        paletteAnim_.unkfunc_0205b44c();
    }
}

THUMB void cmn::CommonEffectFlat::setPosition(dss::Fix32Vector3& position)
{
    dssaEffect_.setPosition(position);
}

THUMB void cmn::CommonEffectFlat::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 one(1, 1, 1);
    dssaEffect_.setScale(one * scale);
    rate_ = scale;
}

THUMB void cmn::CommonEffectFlat::setDisplayType(int type)
{
    dssaEffect_.type_ = (DSSAObjectWithCamera::CameraType)type;
}

THUMB void cmn::CommonEffectFlat::start()
{
    dssaEffect_.start(0);
    if (effectData_->isPamEnable()) {
        paletteAnim_.unkfunc_0205b3d0();
    }
}

THUMB int cmn::CommonEffectFlat::isEnd()
{
    return dssaEffect_.isEnd();
}

THUMB cmn::CommonEffectCubic::CommonEffectCubic()
{
}

THUMB cmn::CommonEffectCubic::~CommonEffectCubic()
{
}

THUMB void cmn::CommonEffectCubic::setup(CommonEffectData* data, int flag)
{
    int count = 0;
    effectData_ = data;
    model_.setup(data->getModelData(), flag);
    for (int i = 0; i < 4; i++) {
        if (effectData_->getAnimData(count)) {
            model_.unkfunc_0205887c(effectData_->getAnimData(count), count);
            count++;
        }
    }
    rate_.value = 0x1000;
}

THUMB void cmn::CommonEffectCubic::cleanup(int flag)
{
    if (!isEnable()) {
        return;
    }
    model_.cleanup(flag);
    effectData_ = 0;
}

THUMB void cmn::CommonEffectCubic::draw()
{
    model_.draw();
}

THUMB void cmn::CommonEffectCubic::setPosition(dss::Fix32Vector3& position)
{
    model_.setPosition(position);
}

THUMB void cmn::CommonEffectCubic::setScale(dss::Fix32 scale)
{
    model_.setScale(scale);
    rate_ = scale;
}

THUMB void cmn::CommonEffectCubic::start()
{
    model_.start(0);
}

THUMB int cmn::CommonEffectCubic::isEnd()
{
    return model_.m_play_flag == 0;
}

THUMB void cmn::CommonEffectCubic::setDisplayType(int type)
{
    model_.type_ = (ModelObjectWithCamera::CameraType)type;
}

THUMB cmn::CommonEffectScreen::CommonEffectScreen()
{
}

THUMB cmn::CommonEffectScreen::~CommonEffectScreen()
{
}

THUMB void cmn::CommonEffectScreen::setup(CommonEffectData* data, int flag)
{
    effectData_ = data;
    texture_ = data->getTextureData();
    dssaEffect_.setup(effectData_->getAnimationData());
    dssaEffect_.setTexture(texture_);
    if (effectData_->isPamEnable()) {
        paletteAnim_.anim_.setup(effectData_->getPaletteAnimData());
        paletteAnim_.texture_ = (TextureObject*)texture_;
        paletteAnim_.colorCount_ = paletteAnim_.anim_.getColorCount();
    }
    rate_.value = 0x1000;
}

THUMB void cmn::CommonEffectScreen::cleanup(int flag)
{
    if (!isEnable()) {
        return;
    }
    paletteAnim_.unkfunc_0205b648();
    dssaEffect_.cleanup();
    effectData_ = 0;
}

THUMB void cmn::CommonEffectScreen::draw()
{
    dssaEffect_.draw();
    dssaEffect_.execute();
    if (effectData_->isPamEnable()) {
        paletteAnim_.unkfunc_0205b44c();
    }
}

THUMB void cmn::CommonEffectScreen::setPosition(dss::Fix32Vector3& position)
{
    dssaEffect_.setPosition(position);
}

THUMB void cmn::CommonEffectScreen::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 one(1, 1, 1);
    dssaEffect_.setScale(one * scale);
    rate_ = scale;
}

THUMB void cmn::CommonEffectScreen::setDisplayType(int type)
{
}

THUMB void cmn::CommonEffectScreen::start()
{
    dssaEffect_.start(0);
    if (effectData_->isPamEnable()) {
        paletteAnim_.unkfunc_0205b3d0();
    }
}

THUMB int cmn::CommonEffectScreen::isEnd()
{
    return dssaEffect_.isEnd();
}

ARM int cmn::CommonEffectCubic::getType()
{
    return 1;
}

ARM int cmn::CommonEffectScreen::getType()
{
    return 2;
}

ARM int cmn::CommonEffectFlat::getType()
{
    return 0;
}

THUMB cmn::CommonEffectData::CommonEffectData()
{
}

THUMB cmn::CommonEffectData::~CommonEffectData()
{
}

THUMB void cmn::CommonEffectData::setup(int index)
{
    char path[0x80];
    if (index < 10000) {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03d.lz", index);
    } else {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03db.lz", index - 10000);
    }
    effectData_.setup(path, 1, 1);
    m_effect_type = *(int*)getArchiveFile(effectData_.getAddr(), 0);
    if (m_effect_type == 0) {
        setupTexture();
    }
}

THUMB void cmn::CommonEffectData::setupTexture()
{
    ((TextureObject*)(getTextureData()))->setupVram(0);
}

THUMB void cmn::CommonEffectData::cleanup()
{
    if (isEnable()) {
        if (m_effect_type == 0) {
            cleanupTexture();
        }
        effectData_.cleanup();
    }
}

THUMB void cmn::CommonEffectData::cleanupTexture()
{
    ((TextureObject*)(getTextureData()))->freeVram();
}

THUMB void* cmn::CommonEffectData::getTextureData()
{
    return getArchiveFile(effectData_.getAddr(), 1);
}

THUMB void* cmn::CommonEffectData::getAnimationData()
{
    return getArchiveFile(effectData_.getAddr(), 2);
}

THUMB void* cmn::CommonEffectData::getPaletteAnimData()
{
    if (!isPamEnable()) {
        return 0;
    }
    return getArchiveFile(effectData_.getAddr(), 3);
}

THUMB int cmn::CommonEffectData::isPamEnable()
{
    return getArchiveFileCount(effectData_.getAddr()) > 3;
}

THUMB void* cmn::CommonEffectData::getModelData()
{
    return getArchiveFile(effectData_.getAddr(), 1);
}

THUMB void* cmn::CommonEffectData::getAnimData(int index)
{
    if (getArchiveFileCount(effectData_.getAddr()) > index + 2) {
        return getArchiveFile(effectData_.getAddr(), index + 2);
    }
    return 0;
}

THUMB int cmn::CommonEffectData::isEnable()
{
    return effectData_.getAddr() != 0;
}

THUMB int cmn::CommonEffectData::getEffectType()
{
    return m_effect_type;
}

THUMB int cmn::CommonEffectData::isSecondEffect(int index)
{
    char path[0x100];
    dss::sprintf_s(path, 0x80, "data/effect/effect%03db.lz", index);
    return dss::g_File.isExist(path, 1);
}
