// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownMonsterDraw.cpp, changed to DQV's
// DQV's town monsters load their own texture (h%03d.tex.lz) and animation
// (h%03d.anm.lz); 0x204/0x205/0x219 drop the texture file after copying its header.
#pragma ipa file
#include "ov000/town/TownCharacter.hpp"
#include "main/data/LevelData.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/Display.hpp"
#include "ov000/town/TownCamera.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/dss/PaletteEffect.hpp"

THUMB TownMonsterDraw::TownMonsterDraw()
{
}

THUMB TownMonsterDraw::~TownMonsterDraw()
{
}

THUMB void TownMonsterDraw::setup(TOWN_CHARACTER& data)
{
    char path[128];
    TownCharacterBase::setup(data);
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.tex.lz", data_.charaIndex);
    textureData_.setup(path, CharaData::s_arg, 1);
    TextureObject* texture = (TextureObject*)textureData_.getAddr();
    texture->setupVram(1);
    dss::memcpy(&texture_, texture, sizeof(TextureObject));
    if (data_.charaIndex == 0x204 || data_.charaIndex == 0x205 || data_.charaIndex == 0x219) {
        textureData_.cleanup();
    }
    if (data_.charaIndex != 0x219) {
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.anm.lz", data_.charaIndex);
        animData_.setup(path, CharaData::s_arg, 1);
        monster_.setupTexture(&texture_, &animData_);
    } else {
        monster_.setupTexture(&texture_, "data/chr/mild_c_%02d.dssa", 0x10);
    }
    monster_.setPosition(data_.position);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    display_ = 1;
    monster_.pause(0);
    defaultIndex_ = data_.charaIndex;
}

THUMB void TownMonsterDraw::cleanup()
{
    if (data_.enable) {
        data_.enable = 0;
        monster_.cleanup();
        animData_.cleanup();
        if (data_.charaIndex != 0x204 && data_.charaIndex != 0x205 && data_.charaIndex != 0x219) {
            textureData_.cleanup();
        }
    }
}

THUMB void TownMonsterDraw::execute()
{
    TownCharacterBase::execute();
}

THUMB void TownMonsterDraw::draw()
{
    if (!display_) {
        return;
    }
    DSSAObject::calcType_ = 0;
    bool even = (getDisplayFrame() & 1) == 0;
    TownCamera* camera = TownCamera::getSingleton();
    setCamera(!even ? &camera->camera_.m_camera0 : &camera->camera_.m_camera1);
    monster_.draw();
    dss::Fix32Vector3 pos = *monster_.getPosition();
    DSSAObject::calcType_ = 1;
}

ARM void TownMonsterDraw::setCamera(dss::Camera* camera)
{
    DSSAObjectWithCamera::camera_ = camera;
}

THUMB void TownMonsterDraw::setDisplay(int flag)
{
    display_ = flag;
}

THUMB int TownMonsterDraw::isDisplay()
{
    return display_;
}

THUMB void TownMonsterDraw::setNearCharacter(int flag)
{
    if (flag == 1) {
        monster_.setCameraType(DSSAObjectWithCamera::Normal2);
    } else {
        monster_.setCameraType(DSSAObjectWithCamera::Standard);
        monster_.setScale(DSSAObject::getDefaultScale2());
    }
}

THUMB void TownMonsterDraw::setAnimation(int flag)
{
    if (flag == 2) {
        flag = 0;
    }
    monster_.pause(flag == 0);
}

THUMB void TownMonsterDraw::setPosition(dss::Fix32Vector3& pos)
{
    data_.position = pos;
    monster_.setPosition(pos);
}

THUMB void TownMonsterDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    TextureObject* palette = monster_.texture_;
    dss::Fix32 rate[3];
    rate[0] = r;
    rate[1] = g;
    rate[2] = b;
    applyTexturePaletteRgbRate(palette, rate);
}

THUMB void TownMonsterDraw::setMotion(int motion, int loop)
{
    monster_.start(motion, loop);
}

THUMB bool TownMonsterDraw::isMotion()
{
    return monster_.currentAnimationIndex_ == 0;
}

THUMB void TownMonsterDraw::setDir(int dir)
{
}

THUMB int TownMonsterDraw::getDir()
{
    return 0;
}

THUMB void TownMonsterDraw::changePose(int pose)
{
    monster_.cleanup();
    data_.charaIndex = pose;
    monster_.setupData(&textureData_, &animData_);
    monster_.setPosition(data_.position);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    display_ = 1;
    monster_.pause(0);
}

THUMB void TownMonsterDraw::restorePose()
{
    monster_.cleanup();
    data_.charaIndex = defaultIndex_;
    monster_.setupData(&textureData_, &animData_);
    monster_.setPosition(data_.position);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    monster_.pause(0);
}

THUMB void TownMonsterDraw::requestReload()
{
    int anim = monster_.currentAnimationIndex_;
    monster_.cleanup();
    monster_.setupData(&textureData_, &animData_);
    monster_.setPosition(data_.position);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    monster_.pause(0);
    monster_.start(anim, 1);
}

THUMB void TownMonsterDraw::setScale(dss::Fix32 scale)
{
    monster_.setScale(scale);
}

THUMB void TownMonsterDraw::setAlpha(unsigned char alpha)
{
    ((DSSACharacter*)&monster_)->setAlpha(alpha);
}
