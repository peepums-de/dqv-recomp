// Dragon Quest V: not in DQIV. The world map's carrier at the player manager's
// +0xDFC (Thumb, ov005): h309 (64x64 frames) over h310, both moved by the offset
// unkvirt_18 sets and the first raised by unkvirt_1c.
#pragma ipa file
#include "ov001/fld/FieldCarrierDraw.hpp"

THUMB DqvFieldCarrier021290a4::DqvFieldCarrier021290a4()
{
}

THUMB DqvFieldCarrier021290a4::~DqvFieldCarrier021290a4()
{
}

THUMB void DqvFieldCarrier021290a4::unkvirt_18(int a, int b)
{
    offsetX_ = a;
    offsetY_ = b;
}

THUMB void DqvFieldCarrier021290a4::unkvirt_1c(int a)
{
    high_ = a;
}

THUMB void DqvFieldCarrier021290a4::setup()
{
    body_.setup("data/chr/h309.pack", 0x40, 0x40, 0);
    body_.setDepth(6);
    body_.setShadowFlag(0);
    shadow_.setup("data/chr/h310.pack", 0x20, 0x20, 0);
    shadow_.setDepth(6);
    shadow_.setShadowFlag(0);
    shadow_.setAlpha(0x10);
    shadow_.setPolygonID(0x1f);
    high_ = 0;
    offsetX_ = 0;
    offsetY_ = 0;
}

THUMB void DqvFieldCarrier021290a4::setRotate(unsigned int rot)
{
    body_.setDirection(rot);
    shadow_.setDirection(rot);
}

THUMB void DqvFieldCarrier021290a4::draw(dss::Vector2<int>& pos)
{
    if (high_ != 0) {
        body_.setPosition(pos.vx + offsetX_, offsetY_ + (pos.vy - high_ + 0xc));
        body_.draw();
        shadow_.setPosition(pos.vx + offsetX_, offsetY_ + (pos.vy + 0xc));
        shadow_.draw();
    } else {
        body_.setPosition(pos.vx + offsetX_, offsetY_ + (pos.vy + 0xc));
        body_.draw();
        shadow_.setPosition(pos.vx + offsetX_, offsetY_ + (pos.vy + 0xc));
        shadow_.draw();
    }
}

THUMB void DqvFieldCarrier021290a4::cleanup()
{
    body_.cleanup();
    shadow_.cleanup();
}

THUMB void DqvFieldCarrier021290a4::setSpritePosition(int x, int y)
{
    body_.setPosition(x, y);
    shadow_.setPosition(x, y);
}

THUMB void DqvFieldCarrier021290a4::setDepth(int depth)
{
    body_.setDepth(depth + 1);
    shadow_.setDepth(depth);
}

THUMB void DqvFieldCarrier021290a4::setShadowWH(int w, int h)
{
    shadow_.setShadowWH(w, h);
}

THUMB void DqvFieldCarrier021290a4::setDisplayEnable(int flag)
{
    body_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

THUMB int DqvFieldCarrier021290a4::isDisplayEnable()
{
    return body_.isDisplayEnable();
}

THUMB void DqvFieldCarrier021290a4::setStayFlag(int flag)
{
    body_.setStayFlag(flag);
}

THUMB void DqvFieldCarrier021290a4::setAnimFlag(int flag)
{
    body_.setAnimFlag(flag);
    shadow_.setAnimFlag(flag);
}

THUMB void DqvFieldCarrier021290a4::setShadowFlag(int flag)
{
    shadow_.setShadowFlag(flag);
}

THUMB void DqvFieldCarrier021290a4::setShadowDepth(int depth)
{
    body_.setDepth(depth + 1);
    shadow_.setDepth(depth);
}
