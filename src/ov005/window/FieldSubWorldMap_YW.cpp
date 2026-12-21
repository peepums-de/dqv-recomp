// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldSubWorldMap_YW.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the map of field type 3 (dq5ds_yw.tex), world 3;
// setup loads it into VRAM at once
#pragma ipa file
#include "ov001/window/UnkFieldMap.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"

THUMB FieldSubWorldMap_YW::FieldSubWorldMap_YW()
{
}

THUMB FieldSubWorldMap_YW::~FieldSubWorldMap_YW()
{
}

THUMB void FieldSubWorldMap_YW::setup()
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
    dss::sprintf_s(path, sizeof(path), "data/field/2d/dq5ds_yw.tex");
    mapSprite_.loadFile(path, 0);
    mapSprite_.setSubScreen();
    mapSprite_.setPolygonID(0x3e);
    mapSprite_.setDepth(0);
    mapSprite_.sprite_.color0Opaque_ = 1;
    mapSprite_.setAlpha(0);
    mapSprite_.freeVram();
    playerSprite_.freeVram();
    symbolSprite_.setSubScreen();
    symbolSprite_.setPolygonID(0x3e);
    symbolSprite_.setDepth(4);
    symbolSprite_.setAlpha(0);
    symbolSprite_.setSize(3, 3);
    world_ = 3;
    load();
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d904;
