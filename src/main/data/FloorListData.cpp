// Dragon Quest V: the floor_list table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FloorListData::s_arg;
void* FloorListData::s_buffer;
LevelDataTable FloorListData::s_table;
unsigned int FloorListData::s_storage[0x9d4];
const char* FloorListData::s_file = "data/leveldata/dq5ds_floor_list.dat";

THUMB void FloorListData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x1) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
