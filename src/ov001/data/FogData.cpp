// Dragon Quest V: the fog_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FogData::s_arg;
void* FogData::s_buffer;
LevelDataTable FogData::s_table;
unsigned int FogData::s_storage[0xf];
const char* FogData::s_file = "data/leveldata/dq5ds_fog_data.dat";

THUMB void FogData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xf) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void FogData::unload()
{
}
