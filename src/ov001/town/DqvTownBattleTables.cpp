// Dragon Quest V: not in DQIV. The town's part of the battle's tables
// (DqvBattleTables, main's data_020D3D40; Thumb, ov001): TownSystem::initialize
// loads the town's level data tables and its terminate frees them.
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB void DqvBattleTables::unkfunc_dqv_0214e1a4()
{
    FogData::load();
    BackColorData::load();
    ColorCorrectData::load();
    FurnitureData::load();
    FurnitureParamData::load();
    MirrorMessageData::load();
    BoobyTrapData::load();
    MapCameraData::load();
}

THUMB void DqvBattleTables::unkfunc_dqv_0214e1c8()
{
    FogData::unload();
    BackColorData::unload();
    ColorCorrectData::unload();
    FurnitureData::unload();
    FurnitureParamData::unload();
    MirrorMessageData::unload();
    BoobyTrapData::unload();
    MapCameraData::unload();
}
