// Dragon Quest V: the truck_rail table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* TruckRailData::s_buffer;
int TruckRailData::s_arg;
LevelDataTable TruckRailData::s_table;
const char* TruckRailData::s_file = "data/leveldata/dq5ds_truck_rail.dat";

THUMB void TruckRailData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xdd) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void TruckRailData::unload()
{
    s_table.freeBuffer(s_buffer);
}
