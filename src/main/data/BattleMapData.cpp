// Dragon Quest V: the battle_map table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BattleMapData::s_arg;
void* BattleMapData::s_buffer;
LevelDataTable BattleMapData::s_table;
unsigned int BattleMapData::s_storage[0x1c2];
const char* BattleMapData::s_file = "data/leveldata/dq5ds_battle_map.dat";

THUMB void BattleMapData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x71) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
