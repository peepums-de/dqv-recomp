// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldSubWorldMap.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the base of the maps of the other
// worlds (no setup(Render*), no ortho setup in draw; the player's point first)
#include "ov001/window/UnkFieldMap.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"

THUMB FieldSubWorldMap::FieldSubWorldMap()
{
}

THUMB FieldSubWorldMap::~FieldSubWorldMap()
{
}

THUMB void FieldSubWorldMap::cleanup()
{
    playerSprite_.unload();
    mapSprite_.unload();
}

THUMB void FieldSubWorldMap::draw()
{
    mapSprite_.draw();
    drawSymbols(world_);
    playerSprite_.draw();
}

THUMB void FieldSubWorldMap::load()
{
    playerSprite_.allocVram();
    playerSprite_.transferToVram();
    mapSprite_.allocVram();
    mapSprite_.transferToVram();
}

THUMB void FieldSubWorldMap::clear()
{
    mapSprite_.freeVram();
    playerSprite_.freeVram();
}

THUMB void FieldSubWorldMap::setAlpha(unsigned char alpha)
{
    mapSprite_.setAlpha(alpha);
    playerSprite_.setAlpha(alpha);
    symbolSprite_.setAlpha(alpha);
}

THUMB void FieldSubWorldMap::playerMapPosition()
{
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    dss::Vector2<int> mapPos = convertMapPos(pos.vx.value, pos.vy.value);
    playerSprite_.setSize(0x10, 0x10);
    playerSprite_.setPosition(mapPos.vx, mapPos.vy - 0x10);
}

THUMB dss::Vector2<int> FieldSubWorldMap::convertMapPos(int x, int y)
{
    dss::Vector2<int> pos;
    pos.vx = (x - 0x400000) / 0x6666 + 0x30;
    pos.vy = (y - 0x400000) / 0x6666 + 0x10;
    return pos;
}

#include "main/dss/DssVectorDefault.hpp"
