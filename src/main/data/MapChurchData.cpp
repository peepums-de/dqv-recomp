// Dragon Quest V: the map_church table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MapChurchData::s_arg;
void* MapChurchData::s_buffer;
LevelDataTable MapChurchData::s_table;
unsigned int MapChurchData::s_storage[0xf5];
const char* MapChurchData::s_file = "data/leveldata/dq5ds_map_church.dat";

THUMB void MapChurchData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x13) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void MapChurchData::unload()
{
}
