// Dragon Quest V: the floor_param table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FloorParamData::s_arg;
void* FloorParamData::s_buffer;
LevelDataTable FloorParamData::s_table;
unsigned int FloorParamData::s_storage[0x1e];
const char* FloorParamData::s_file = "data/leveldata/dq5ds_floor_param.dat";

THUMB void FloorParamData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x1b) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
