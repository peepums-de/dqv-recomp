// Dragon Quest V: the truck_goal table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* TruckGoalData::s_buffer;
int TruckGoalData::s_arg;
LevelDataTable TruckGoalData::s_table;
const char* TruckGoalData::s_file = "data/leveldata/dq5ds_truck_goal.dat";

THUMB void TruckGoalData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xde) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void TruckGoalData::unload()
{
    s_table.freeBuffer(s_buffer);
}
