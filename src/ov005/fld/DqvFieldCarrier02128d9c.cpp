// Dragon Quest V: not in DQIV. The world map's carrier at the player manager's
// +0xCEC (Thumb, ov005): the sky castle (tenkujo.tex) on its cloud (kumo.tex)
// above its shadow (tenkukage.tex); raised, the cloud swells every other second.
#pragma ipa file
#include "ov001/fld/FieldCarrierDraw.hpp"

// where the cloud sits under the castle
static int s_kumoOffset[2] = {1, 0x12};

THUMB DqvFieldCarrier02128d9c::DqvFieldCarrier02128d9c()
{
    displayEnable_ = 0;
    animFlag_ = 0;
}

THUMB DqvFieldCarrier02128d9c::~DqvFieldCarrier02128d9c()
{
}

THUMB void DqvFieldCarrier02128d9c::setHigh(int high)
{
    high_ = high;
}

THUMB void DqvFieldCarrier02128d9c::setup()
{
    kumo_.loadFile("data/chr/kumo.tex", 0);
    kumo_.setDepth(2);
    kumo_.setMainScreen();
    kumo_.setSize(0x40, 0x28);
    kumo_.setTexCoords(0, 0, 0x40, 0x28);
    kumo_.setPolygonID(0x1f);
    shadow_.loadFile("data/chr/tenkukage.tex", 0);
    shadow_.setDepth(2);
    shadow_.setAlpha(0x10);
    shadow_.setMainScreen();
    shadow_.setPolygonID(0x1f);
    castle_.loadFile("data/chr/tenkujo.tex", 0);
    castle_.setDepth(2);
    castle_.setMainScreen();
    castle_.setPolygonID(0x1f);
    high_ = 0;
    counter_ = 0;
    setShadowFlag(0);
}

THUMB void DqvFieldCarrier02128d9c::setRotate(unsigned int rot)
{
}

THUMB void DqvFieldCarrier02128d9c::draw(dss::Vector2<int>& pos)
{
    if (high_ != 0) {
        int swell = counter_ < 60 ? 1 : 0;
        kumo_.setSize(swell * 2 + 0x40, swell * 2 + 0x28);
        kumo_.setPosition(pos.vx + s_kumoOffset[0] - 0x20 - swell, s_kumoOffset[1] + (pos.vy - high_) - 0x30 - swell);
        castle_.setPosition(pos.vx - 0x20, pos.vy - high_ - 0x30);
        shadow_.setPosition(pos.vx - 0x10, pos.vy - 0x14);
        counter_++;
        if (counter_ >= 0x78) {
            counter_ = 0;
        }
        castle_.draw();
        kumo_.draw();
        shadow_.draw();
    } else {
        castle_.setPosition(pos.vx - 0x20, pos.vy - 0x30);
        kumo_.setPosition(pos.vx + s_kumoOffset[0] - 0x20, pos.vy + s_kumoOffset[1] - 0x30);
        shadow_.setPosition(pos.vx - 0x10, pos.vy - 0x14);
        castle_.setDepth(2);
        kumo_.setDepth(2);
        shadow_.setDepth(2);
        castle_.draw();
        kumo_.draw();
    }
}

THUMB void DqvFieldCarrier02128d9c::cleanup()
{
    castle_.unload();
    shadow_.unload();
    kumo_.unload();
}

THUMB void DqvFieldCarrier02128d9c::setSpritePosition(int x, int y)
{
    castle_.setPosition(x, y);
    kumo_.setPosition(x, y);
    shadow_.setPosition(x, y);
}

THUMB void DqvFieldCarrier02128d9c::setDepth(int depth)
{
    castle_.setDepth(depth + 2);
    kumo_.setDepth(depth + 1);
    shadow_.setDepth(depth);
}

THUMB void DqvFieldCarrier02128d9c::setShadowWH(int w, int h)
{
    shadow_.setSize(w, h);
}

THUMB void DqvFieldCarrier02128d9c::setDisplayEnable(int flag)
{
    displayEnable_ = flag;
}

THUMB int DqvFieldCarrier02128d9c::isDisplayEnable()
{
    return displayEnable_;
}

THUMB void DqvFieldCarrier02128d9c::setStayFlag(int flag)
{
}

THUMB void DqvFieldCarrier02128d9c::setAnimFlag(int flag)
{
    animFlag_ = flag;
}

THUMB void DqvFieldCarrier02128d9c::setShadowFlag(int flag)
{
    shadow_.setEnabled(flag);
    kumo_.setEnabled(flag);
}

THUMB void DqvFieldCarrier02128d9c::setShadowDepth(int depth)
{
    shadow_.setDepth(depth);
}

THUMB void DqvFieldCarrier02128d9c::setAlpha(unsigned char alpha)
{
    kumo_.setAlpha(alpha);
}
