// Dragon Quest V: the meisanhin_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MeisanhinData::s_arg;
void* MeisanhinData::s_buffer;
LevelDataTable MeisanhinData::s_table;
unsigned int MeisanhinData::s_storage[0x15e];
const char* MeisanhinData::s_file = "data/leveldata/dq5ds_meisanhin_data.dat";

THUMB void MeisanhinData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xe6) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void MeisanhinData::unload()
{
}
