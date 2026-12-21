// Dragon Quest V: not in DQIV (its FieldBalloonDraw is the nearest). The world
// map's carrier at the player manager's +0xB1C (Thumb, ov005): h304 drawn high_
// pixels above its shadow h305, both turned and shown together.
#pragma ipa file
#include "ov001/fld/FieldCarrierDraw.hpp"

THUMB DqvFieldCarrier02128174::DqvFieldCarrier02128174()
{
}

THUMB DqvFieldCarrier02128174::~DqvFieldCarrier02128174()
{
}

THUMB void DqvFieldCarrier02128174::setHigh(int high)
{
    high_ = high;
}

THUMB void DqvFieldCarrier02128174::setup()
{
    body_.setup("data/chr/h304.pack", 0x20, 0x20, 0);
    body_.setDepth(4);
    body_.setDirection(4);
    body_.setShadowFlag(0);
    shadow_.setup("data/chr/h305.pack", 0x20, 0x20, 0);
    shadow_.setDepth(3);
    shadow_.setAlpha(0x10);
    shadow_.setDirection(4);
    shadow_.setShadowFlag(0);
    shadow_.setPolygonID(0x1f);
    unk_1c8 = 0;
    high_ = 0;
}

THUMB void DqvFieldCarrier02128174::draw(dss::Vector2<int>& pos)
{
    body_.setPosition(pos.vx, pos.vy - high_);
    shadow_.setPosition(pos.vx, pos.vy);
    body_.draw();
    shadow_.draw();
}

THUMB void DqvFieldCarrier02128174::setRotate(unsigned int rot)
{
    shadow_.setDirection(rot);
    body_.setDirection(rot);
}

THUMB void DqvFieldCarrier02128174::cleanup()
{
    body_.cleanup();
    shadow_.cleanup();
}

THUMB void DqvFieldCarrier02128174::setSpritePosition(int x, int y)
{
    body_.setPosition(x, y);
    shadow_.setPosition(x, y);
}

THUMB void DqvFieldCarrier02128174::setDepth(int depth)
{
    body_.setDepth(depth);
}

THUMB void DqvFieldCarrier02128174::setShadowWH(int w, int h)
{
}

THUMB void DqvFieldCarrier02128174::setDisplayEnable(int flag)
{
    body_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

THUMB int DqvFieldCarrier02128174::isDisplayEnable()
{
    return body_.isDisplayEnable();
}

THUMB void DqvFieldCarrier02128174::setStayFlag(int flag)
{
}

THUMB void DqvFieldCarrier02128174::setAnimFlag(int flag)
{
    body_.setAnimFlag(flag);
    shadow_.setAnimFlag(flag);
}

THUMB void DqvFieldCarrier02128174::setShadowFlag(int flag)
{
    shadow_.setDisplayEnable(flag);
}

THUMB void DqvFieldCarrier02128174::setShadowDepth(int depth)
{
    shadow_.setDepth(depth);
}
