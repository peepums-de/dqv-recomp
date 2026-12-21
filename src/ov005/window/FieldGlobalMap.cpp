// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldGlobalMap.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the parchment map of the world with
// the player's point (point_s.tex); setup loads it into VRAM at once
#pragma ipa file
#include "ov001/window/UnkFieldMap.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"

THUMB FieldGlobalMap::FieldGlobalMap()
{
}

THUMB FieldGlobalMap::~FieldGlobalMap()
{
}

THUMB void FieldGlobalMap::cleanup()
{
    playerSprite_.unload();
    window::GlobalMap::cleanup();
}

THUMB void FieldGlobalMap::setup()
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/field/2d/point_s.tex");
    playerSprite_.loadFile(path, 0);
    playerSprite_.setSubScreen();
    playerSprite_.setPolygonID(0x34);
    playerSprite_.setDepth(0xa);
    playerSprite_.setAlpha(0);
    playerSprite_.setEnabled(1);
    playerSprite_.setTexCoords(0, 0, 0x10, 0x10);
    playerSprite_.setSize(0x10, 0x10);
    playerSprite_.freeVram();
    window::GlobalMap::setup();
    load();
}

THUMB void FieldGlobalMap::playerMapPosition()
{
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    dss::Vector2<int> mapPos = convertMapPos(pos.vx.value, pos.vy.value);
    playerSprite_.setPosition(mapPos.vx, mapPos.vy - 0xe);
}

THUMB void FieldGlobalMap::setAlpha(unsigned char alpha)
{
    playerSprite_.setAlpha(alpha);
    window::GlobalMap::setAlpha(alpha);
}

THUMB void FieldGlobalMap::draw()
{
    window::GlobalMap::draw();
    playerSprite_.draw();
}

THUMB void FieldGlobalMap::load()
{
    playerSprite_.allocVram();
    playerSprite_.transferToVram();
    window::GlobalMap::load();
}

THUMB void FieldGlobalMap::clear()
{
    window::GlobalMap::clear();
    playerSprite_.freeVram();
}
