// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownCharacterDraw.cpp, changed to DQV's
#pragma ipa file
#include "ov000/town/TownCharacter.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/data/LevelData.hpp"
#include "nitro/os.hpp"

// DQV: character number 999 has no graphics (nothing is loaded or drawn)
static const int NO_CHARACTER = 999;

THUMB TownCharacterDraw::TownCharacterDraw()
{
}

THUMB TownCharacterDraw::~TownCharacterDraw()
{
}

THUMB void TownCharacterDraw::setup(TOWN_CHARACTER& data)
{
    TownCharacterBase::setup(data);
    if (data_.charaIndex == NO_CHARACTER) {
        return;
    }
    if (CharaData::get(charaData_)->unk03 < 0x20) {
        CharaData::get(charaData_)->unk03 = 0x20;
    }
    int size = CharaData::get(charaData_)->unk02;
    character_.setSize(CharaData::get(charaData_)->unk03, size);
    char name[128];
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.pack", data_.charaIndex);
    character_.setup(name, CharaData::s_arg);
    character_.setPosition(data_.position);
    character_.setRotate(data_.dir);
    character_.setRender(render_);
    BillboardCharacter::setCamera(camera_);
}

THUMB void TownCharacterDraw::execute()
{
    TownCharacterBase::execute();
}

THUMB void TownCharacterDraw::cleanup()
{
    if (data_.charaIndex == NO_CHARACTER) {
        return;
    }
    data_.enable = 0;
    if (dataObject_.getAddr()) {
        restorePose();
    }
    character_.cleanup();
}

THUMB void TownCharacterDraw::setDir(int dir)
{
    data_.dir = dir;
    character_.setRotate(dir);
}

THUMB int TownCharacterDraw::getDir()
{
    return data_.dir;
}

THUMB void TownCharacterDraw::draw()
{
}

THUMB void TownCharacterDraw::setDisplay(int flag)
{
    character_.setDisplayEnable(flag);
}

THUMB int TownCharacterDraw::isDisplay()
{
    return character_.isDisplayEnable();
}

THUMB void TownCharacterDraw::setShadow(int flag)
{
    character_.setShadowFlag(flag);
}

THUMB void TownCharacterDraw::setAnimation(int flag)
{
    if ((bool)(data_.flag.flag_ & 0x8000) == true && flag != 0) {
        return;
    }
    character_.setAnimFlag(flag);
}

THUMB void TownCharacterDraw::setNearCharacter(int flag)
{
    character_.setNearFlag(flag);
}

THUMB void TownCharacterDraw::setWriggleCharacter(int flag)
{
    character_.setWriggleFlag(flag);
}

THUMB void TownCharacterDraw::setPosition(dss::Fix32Vector3& pos)
{
    data_.position = pos;
    character_.setPosition(pos);
}

THUMB void TownCharacterDraw::setSleepCharacter(int flag)
{
    type_ = flag == 1 ? TOWN_CHARACTER_SLEEP : TOWN_CHARACTER_NORMAL;
    character_.setSleepFlag(flag);
}

THUMB void TownCharacterDraw::changePose(int pose)
{
    if (data_.charaIndex == NO_CHARACTER) {
        return;
    }
    character_.freeTexture();
    if (dataObject_.getAddr()) {
        dataObject_.cleanup();
    }
    char name[128];
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.pack", pose);
    OS_Wait();
    dataObject_.setup(name, CharaData::s_arg, 0);
    character_.setTexture(dataObject_.getAddr());
    data_.charaIndex = pose;
}

THUMB void TownCharacterDraw::restorePose()
{
    if (data_.charaIndex == NO_CHARACTER) {
        return;
    }
    character_.freeTexture();
    if (dataObject_.getAddr()) {
        dataObject_.cleanup();
    }
    character_.resetTexture();
}

THUMB void TownCharacterDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    setRGB.set(r, g, b);
    character_.setPaletteAnim(1);
    character_.setPaletteRgbRate(&setRGB);
}

THUMB bool TownCharacterDraw::isEndPalletRate()
{
    if (rgbFrame_ == 0) {
        dss::Fix32Vector3 rate;
        rate.vx.value = rate.vy.value = rate.vz.value = 0x1000;
        character_.setPaletteRgbRate(&rate);
    } else if (rgbFrame_ == -1) {
        character_.setPaletteAnim(0);
        return true;
    }
    return false;
}

THUMB void TownCharacterDraw::setBoxTestOff(int flag)
{
    character_.setBoxTestOff(flag);
}

THUMB void TownCharacterDraw::unkVirtual_50(int a, int b)
{
    character_.unkfunc_dqv_020579e8(a, b);
}

THUMB int TownCharacterDraw::unkVirtual_54()
{
    return character_.unkfunc_dqv_020579d0();
}

THUMB void TownCharacterDraw::setColor(int r, int g, int b)
{
    character_.setColor((unsigned short)(r | (g << 5) | (b << 10)));
}

THUMB void TownCharacterDraw::setDrawDir(unsigned short dir)
{
    character_.setRotate(dir);
}

THUMB void TownCharacterDraw::requestReload()
{
    character_.reload();
}

THUMB unsigned char TownCharacterDraw::getAlpha()
{
    return character_.alpha_;
}

THUMB void TownCharacterDraw::setAlpha(unsigned char alpha)
{
    character_.setAlpha(alpha);
}
