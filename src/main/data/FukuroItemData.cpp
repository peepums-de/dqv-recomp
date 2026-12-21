// Dragon Quest V: the fukuro_item table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* FukuroItemData::s_buffer;
int FukuroItemData::s_arg;
LevelDataTable FukuroItemData::s_table;
const char* FukuroItemData::s_file = "data/leveldata/dq5ds_fukuro_item.dat";

THUMB void FukuroItemData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x8c) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void FukuroItemData::unload()
{
    s_table.freeBuffer(s_buffer);
}
