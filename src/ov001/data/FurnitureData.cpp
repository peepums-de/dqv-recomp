// Dragon Quest V: the furniture_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FurnitureData::s_arg;
void* FurnitureData::s_buffer;
LevelDataTable FurnitureData::s_table;
unsigned int FurnitureData::s_storage[0x32];
const char* FurnitureData::s_file = "data/leveldata/dq5ds_furniture_data.dat";

THUMB void FurnitureData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xb5) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void FurnitureData::unload()
{
}
