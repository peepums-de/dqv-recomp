// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownModelDraw.cpp, changed to DQV's
// DQV loads data/chr/h<charaIndex>.nsbmd (no name table), sets a light for three models,
// adds setScale and drops the big rock (its two constants stay).
#pragma ipa file
#include "ov000/town/TownCharacter.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "main/data/FileLoader.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/BaseStatus.hpp"
#include "nitro/os.hpp"
#include "main/dss/PaletteEffect.hpp"

static const dss::Fix32 bigRockSpeed(0x133);
static const dss::Fix32 collLine(0x1733);
// DQV: the light vectors of models 0x201, 0x206 and 0x5F
static const dss::Vector3<dss::Fix16> lightVector201(0.363281f, -0.726563f, -0.578125f);
static const dss::Vector3<dss::Fix16> lightVector206(0.30313f, 0.30313f, -0.903451f);
static const dss::Vector3<dss::Fix16> lightVector5f(0.363281f, -0.726563f, -0.578125f);

THUMB TownModelDraw::TownModelDraw()
{
}

THUMB TownModelDraw::~TownModelDraw()
{
}

THUMB void TownModelDraw::setup(TOWN_CHARACTER& data)
{
    TownCharacterBase::setup(data);
    loadModel();
    switch (data_.charaIndex) {
    case 0x201: {
        model_.setLightColor(1, 0x739f);
        dss::Vector3<dss::Fix16> light = lightVector201;
        model_.setLightVector(1, &light);
        break;
    }
    case 0x206: {
        model_.setLightColor(2, 0x7fff);
        dss::Vector3<dss::Fix16> light = lightVector206;
        model_.setLightVector(2, &light);
        break;
    }
    case 0x5f: {
        model_.setLightColor(1, 0x739f);
        dss::Vector3<dss::Fix16> light = lightVector5f;
        model_.setLightVector(1, &light);
        break;
    }
    }
    model_.start(1);
    model_.setPosition(data_.position);
    dirIdx_ = 0;
    display_ = 1;
    modelIdx3d_.set(0, 0, 0);
    defaultIndex_ = data_.charaIndex;
    basePalletRate_.value = 2000;
}

THUMB void TownModelDraw::cleanup()
{
    model_.cleanup(1);
}

THUMB void TownModelDraw::loadModel()
{
    int anim = 0;
    OS_Wait();
    char name[128];
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.nsbmd", data_.charaIndex);
    model_.setup(name, 0, CharaData::s_arg);
    int i = 0;
    int found;
    do {
        found = 0;
        dss::sprintf_s(name, sizeof(name), "data/chr/h%03d_%02d.nsbma", data_.charaIndex, i);
        if (dss::g_File.isExist(name, CharaData::s_arg)) {
            found = 1;
            model_.unkfunc_020587d4(name, anim, CharaData::s_arg);
            anim++;
        }
        dss::sprintf_s(name, sizeof(name), "data/chr/h%03d_%02d.nsbta", data_.charaIndex, i);
        if (dss::g_File.isExist(name, CharaData::s_arg)) {
            found = 1;
            model_.unkfunc_020587d4(name, anim, CharaData::s_arg);
            anim++;
        }
        dss::sprintf_s(name, sizeof(name), "data/chr/h%03d_%02d.nsbca", data_.charaIndex, i);
        if (dss::g_File.isExist(name, CharaData::s_arg)) {
            found = 1;
            model_.unkfunc_020587d4(name, anim, CharaData::s_arg);
            anim++;
        }
        i++;
    } while (found);
}

THUMB void TownModelDraw::execute()
{
    TownCharacterBase::execute();
}

THUMB void TownModelDraw::draw()
{
    if (display_) {
        model_.draw();
    }
}

THUMB void TownModelDraw::setDisplay(int flag)
{
    display_ = flag;
}

THUMB int TownModelDraw::isDisplay()
{
    return display_;
}

THUMB void TownModelDraw::changePose(int pose)
{
    model_.cleanup(1);
    data_.charaIndex = pose;
    loadModel();
    model_.start(1);
    model_.setPosition(data_.position);
    dirIdx_ = 0;
    display_ = 1;
    modelIdx3d_.set(0, 0, 0);
}

THUMB void TownModelDraw::restorePose()
{
    model_.cleanup(1);
    data_.charaIndex = defaultIndex_;
    loadModel();
    model_.start(1);
    model_.setPosition(data_.position);
}

THUMB void TownModelDraw::requestReload()
{
    int anim = model_.m_animation_index;
    model_.cleanup(1);
    loadModel();
    model_.start(1);
    model_.setPosition(data_.position);
    model_.startAnimation(anim, 1);
}

THUMB void TownModelDraw::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 vector(scale, scale, scale);
    model_.setScale(vector);
}

THUMB void TownModelDraw::setAnimation(int flag)
{
    if (flag == 2) {
        flag = 0;
    }
    model_.pause(flag == 0);
}

THUMB void TownModelDraw::setPosition(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 nowPos = getPosition();
    TownExtraCollManager::getSingleton()->addMoveColl(data_.ctrlNo, type_, nowPos, pos);
    data_.position = pos;
    model_.setPosition(pos);
}

THUMB void TownModelDraw::setRotation(dss::Vector3<short>& rot)
{
    model_.setRotationIdx(rot);
}

THUMB dss::Fix32Vector3 TownModelDraw::getPosition()
{
    return data_.position;
}

THUMB void TownModelDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    setPaletteEffectTexture(model_.modelResource_.texture_);
    dss::Fix32Vector3 rate(r, g, b);
    applyModelPaletteRgbRate(model_.modelResource_.texture_, rate);
}

THUMB void TownModelDraw::setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate)
{
    int rr = status::BaseStatus::getClampValue(0, r, 0x1f);
    int gg = status::BaseStatus::getClampValue(0, g, 0x1f);
    int bb = status::BaseStatus::getClampValue(0, b, 0x1f);
    rate.value = dss::clamp<int>(0, rate.value, basePalletRate_.value);
    blendModelPaletteToColor(model_.modelResource_.texture_, rr, gg, bb, rate);
}

THUMB void TownModelDraw::setMotion(int motion, int loop)
{
    setAnimation(1);
    model_.startAnimation(motion, loop);
}

THUMB bool TownModelDraw::isMotion()
{
    return model_.m_play_flag == 0;
}

THUMB void TownModelDraw::setDir(int dir)
{
    dirIdx_ = dir;
    dss::Vector3<short> rot;
    rot.set(0, dirIdx_, 0);
    setRotation(rot);
}

THUMB void TownModelDraw::setPalletRate(dss::Fix32 rate)
{
    basePalletRate_ = rate;
}

THUMB int TownModelDraw::getDir()
{
    return dirIdx_;
}
