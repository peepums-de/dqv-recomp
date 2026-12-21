// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldSubWorldMap_GW.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the map of field types 1 and 2 (dq5ds_fw.tex), the world number its field type;
// setup loads it into VRAM at once
#pragma ipa file
#include "ov001/window/UnkFieldMap.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"

THUMB FieldSubWorldMap_GW::FieldSubWorldMap_GW()
{
}

THUMB FieldSubWorldMap_GW::~FieldSubWorldMap_GW()
{
}

THUMB void FieldSubWorldMap_GW::setup()
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/field/2d/point_s.tex");
    playerSprite_.loadFile(path, 0);
    playerSprite_.setSubScreen();
    playerSprite_.setPolygonID(0x34);
    playerSprite_.setTexCoords(0, 0, 0x10, 0x10);
    playerSprite_.setDepth(0xa);
    playerSprite_.setAlpha(0);
    playerSprite_.setEnabled(1);
    dss::sprintf_s(path, sizeof(path), "data/field/2d/dq5ds_fw.tex");
    mapSprite_.loadFile(path, 0);
    mapSprite_.setSubScreen();
    mapSprite_.setPolygonID(0x3e);
    mapSprite_.setDepth(0);
    mapSprite_.setAlpha(0);
    mapSprite_.freeVram();
    playerSprite_.freeVram();
    symbolSprite_.setSubScreen();
    symbolSprite_.setPolygonID(0x3e);
    symbolSprite_.setDepth(4);
    symbolSprite_.setAlpha(0);
    symbolSprite_.setSize(3, 3);
    world_ = data_0209d6cc.getFieldType();
    load();
}
