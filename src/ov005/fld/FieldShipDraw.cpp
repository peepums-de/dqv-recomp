// Dragon Quest V: DQIV-DECOMP's FieldShipDraw (src/ov001/fld/FieldCarrierDraw.cpp) in a
// file of its own, changed to DQV's (Thumb, ov005): the player manager's two ships
// (h302) share one wave sprite (h303, s_nami, loaded by setupNami), drawn under the
// ship being sailed while the hull bobs by s_shipWave.
#pragma ipa file
#include "ov001/fld/FieldCarrierDraw.hpp"

// the hull's rise over a wave (counter_ / 12)
static int s_shipWave[7] = {0, 1, 2, 2, 1, 0, -1};

SpriteShipCharacter FieldShipDraw::s_nami;

THUMB FieldShipDraw::FieldShipDraw()
{
}

THUMB FieldShipDraw::~FieldShipDraw()
{
}

THUMB void FieldShipDraw::setupNami()
{
    s_nami.setup("data/chr/h303.pack");
    s_nami.setDepth(4);
    s_nami.setDirection(4);
    s_nami.setShadowFlag(0);
}

THUMB void FieldShipDraw::cleanupNami()
{
    s_nami.cleanup();
}

THUMB void FieldShipDraw::setup()
{
    ship_.setup("data/chr/h302.pack", 0x28, 0x20, 0);
    ship_.setDepth(2);
    ship_.setDirection(4);
    ship_.setShadowFlag(0);
    ship_.setAnimFlag(0);
    ride_ = 0;
    counter_ = 0;
}

THUMB void FieldShipDraw::draw(dss::Vector2<int>& pos)
{
    ship_.setPosition(pos.vx, pos.vy + 6 + s_shipWave[counter_ / 12]);
    s_nami.setPosition(pos.vx, pos.vy + 0xb);
    ship_.shadow_.setPosition(pos.vx, pos.vy);
    if (ride_ != 0) {
        s_nami.setAnimFlag(2);
        s_nami.draw();
        if (SpriteCharacter::isAllCharaAnim()) {
            counter_++;
        }
    } else {
        ship_.setAnimFlag(0);
    }
    ship_.draw();
    if (counter_ == 0x54) {
        counter_ = 0;
    }
}

THUMB void FieldShipDraw::setRotate(unsigned int rot)
{
    s_nami.setDirection(rot);
    ship_.setDirection(rot);
}

THUMB void FieldShipDraw::cleanup()
{
    ship_.cleanup();
}

THUMB void FieldShipDraw::setSpritePosition(int x, int y)
{
    ship_.setPosition(x, y);
}

THUMB void FieldShipDraw::setDepth(int depth)
{
    ship_.setDepth(depth);
}

THUMB void FieldShipDraw::setShadowWH(int w, int h)
{
    ship_.setShadowWH(w, h);
}

THUMB void FieldShipDraw::setDisplayEnable(int flag)
{
    ship_.setDisplayEnable(flag);
}

THUMB int FieldShipDraw::isDisplayEnable()
{
    return ship_.isDisplayEnable();
}

THUMB void FieldShipDraw::setStayFlag(int flag)
{
    ship_.setStayFlag(flag);
}

THUMB void FieldShipDraw::setAnimFlag(int flag)
{
    ship_.setAnimFlag(flag);
}

THUMB void FieldShipDraw::setShadowFlag(int flag)
{
    ship_.setShadowFlag(flag);
}

THUMB void FieldShipDraw::setShadowDepth(int depth)
{
    ship_.shadow_.depth_ = depth;
}
