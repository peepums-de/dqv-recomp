// Dragon Quest V: from DQIV-DECOMP's src/ov003/status/ExcelParamBis.cpp, changed to DQV's
// DQV: the battle's tables are LevelDataTables loaded here (DQIV kept them
// in the file as excel arrays)
#include "ov003/status/ExcelParamBis.hpp"
#include "ov003/btl/BattleCamera.hpp"
#include "main/data/LevelData.hpp"

THUMB void status::ExcelParamBis::setupBattle(DqvBattleTables *setup)
{
    BattleCameraFile::load();
    EffectParamData::load();
    MonsterAnimData::load();
}

THUMB void status::ExcelParamBis::cleanupBattle(DqvBattleTables *clean)
{
    EffectParamData::unload();
    MonsterAnimData::unload();
}
