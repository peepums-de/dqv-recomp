// Dragon Quest V: the furniture_param table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FurnitureParamData::s_arg;
void* FurnitureParamData::s_buffer;
LevelDataTable FurnitureParamData::s_table;
unsigned int FurnitureParamData::s_storage[0x1c2];
const char* FurnitureParamData::s_file = "data/leveldata/dq5ds_furniture_param.dat";

THUMB void FurnitureParamData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xb6) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void FurnitureParamData::unload()
{
}
