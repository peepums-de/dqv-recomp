// Dragon Quest V: the player_carriage table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PlayerCarriageData::s_buffer;
int PlayerCarriageData::s_arg;
LevelDataTable PlayerCarriageData::s_table;
const char* PlayerCarriageData::s_file = "data/leveldata/dq5ds_player_carriage.dat";

THUMB void PlayerCarriageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xd3) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PlayerCarriageData::unload()
{
    s_table.freeBuffer(s_buffer);
}
