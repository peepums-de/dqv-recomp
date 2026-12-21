// Dragon Quest V: not in DQIV (DQV's copy of TownModelDraw.cpp, name invented). The town's
// model characters without animations (type 4): a ModelObjectSimple from
// data/chr/h<charaIndex>.nsbmd. The big rock's two constants are still at the top
// (unused). TownCharacterBase::getAlpha is defined here (DQV's copy at 0x021286A4).
#pragma ipa file
#include "ov000/town/TownCharacter.hpp"
#include "ov000/town/TownExtraCollManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/BaseStatus.hpp"
#include "nitro/os.hpp"
#include "main/dss/PaletteEffect.hpp"

static const dss::Fix32 bigRockSpeed(0x133);
static const dss::Fix32 collLine(0x1733);

THUMB TownObjectDraw::TownObjectDraw()
{
}

THUMB TownObjectDraw::~TownObjectDraw()
{
}

THUMB void TownObjectDraw::setup(TOWN_CHARACTER& data)
{
    TownCharacterBase::setup(data);
    loadModel();
    model_.unkfunc_020856cc(data_.position);
    dirIdx_ = 0;
    display_ = 1;
    modelIdx3d_.set(0, 0, 0);
    defaultIndex_ = data_.charaIndex;
    basePalletRate_.value = 2000;
}

THUMB void TownObjectDraw::cleanup()
{
    model_.vf04();
}

THUMB void TownObjectDraw::loadModel()
{
    OS_Wait();
    char name[128];
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.nsbmd", data_.charaIndex);
    model_.setup(name, CharaData::s_arg);
}

THUMB void TownObjectDraw::execute()
{
    TownCharacterBase::execute();
}

THUMB void TownObjectDraw::draw()
{
    if (display_) {
        model_.draw();
    }
}

THUMB void TownObjectDraw::setDisplay(int flag)
{
    display_ = flag;
}

THUMB int TownObjectDraw::isDisplay()
{
    return display_;
}

THUMB void TownObjectDraw::changePose(int pose)
{
    model_.vf04();
    data_.charaIndex = pose;
    loadModel();
    model_.unkfunc_020856cc(data_.position);
    dirIdx_ = 0;
    display_ = 1;
    modelIdx3d_.set(0, 0, 0);
}

THUMB void TownObjectDraw::restorePose()
{
    model_.vf04();
    data_.charaIndex = defaultIndex_;
    loadModel();
    model_.unkfunc_020856cc(data_.position);
}

THUMB void TownObjectDraw::requestReload()
{
    model_.vf04();
    loadModel();
    model_.unkfunc_020856cc(data_.position);
}

THUMB void TownObjectDraw::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 vector(scale, scale, scale);
    model_.unkfunc_020856bc(vector);
}

THUMB void TownObjectDraw::setPosition(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 nowPos = getPosition();
    TownExtraCollManager::getSingleton()->addMoveColl(data_.ctrlNo, type_, nowPos, pos);
    data_.position = pos;
    model_.unkfunc_020856cc(pos);
}

THUMB void TownObjectDraw::setRotation(dss::Vector3<short>& rot)
{
    model_.unkfunc_020856e0(rot);
}

THUMB dss::Fix32Vector3 TownObjectDraw::getPosition()
{
    return data_.position;
}

THUMB void TownObjectDraw::setAnimation(int flag)
{
}

THUMB void TownObjectDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    setPaletteEffectTexture(model_.modelResource_.texture_);
    dss::Fix32Vector3 rate(r, g, b);
    applyModelPaletteRgbRate(model_.modelResource_.texture_, rate);
}

THUMB void TownObjectDraw::setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate)
{
    int rr = status::BaseStatus::getClampValue(0, r, 0x1f);
    int gg = status::BaseStatus::getClampValue(0, g, 0x1f);
    int bb = status::BaseStatus::getClampValue(0, b, 0x1f);
    rate.value = dss::clamp<int>(0, rate.value, basePalletRate_.value);
    blendModelPaletteToColor(model_.modelResource_.texture_, rr, gg, bb, rate);
}

THUMB void TownObjectDraw::setDir(int dir)
{
    dirIdx_ = dir;
    dss::Vector3<short> rot;
    rot.set(0, dirIdx_, 0);
    setRotation(rot);
}

THUMB void TownObjectDraw::setPalletRate(dss::Fix32 rate)
{
    basePalletRate_ = rate;
}

THUMB unsigned char TownCharacterBase::getAlpha()
{
    return 0;
}

THUMB int TownObjectDraw::getDir()
{
    return dirIdx_;
}
