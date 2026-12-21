// Dragon Quest V: the furniture_list table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* FurnitureListData::s_buffer;
int FurnitureListData::s_arg;
LevelDataTable FurnitureListData::s_table;
const char* FurnitureListData::s_file = "data/leveldata/dq5ds_furniture_list.dat";

THUMB void FurnitureListData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xb4) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void FurnitureListData::unload()
{
    s_table.freeBuffer(s_buffer);
}
