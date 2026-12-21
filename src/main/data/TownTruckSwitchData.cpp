// Dragon Quest V: the town_truck_switch table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* TownTruckSwitchData::s_buffer;
int TownTruckSwitchData::s_arg;
LevelDataTable TownTruckSwitchData::s_table;
const char* TownTruckSwitchData::s_file = "data/leveldata/dq5ds_town_truck_switch.dat";

THUMB void TownTruckSwitchData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xdf) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void TownTruckSwitchData::unload()
{
    s_table.freeBuffer(s_buffer);
}
