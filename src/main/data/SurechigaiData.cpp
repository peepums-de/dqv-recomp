// Dragon Quest V: the surechigai_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SurechigaiData::s_arg;
void* SurechigaiData::s_buffer;
LevelDataTable SurechigaiData::s_table;
unsigned int SurechigaiData::s_storage[0x80];
const char* SurechigaiData::s_file = "data/leveldata/dq5ds_surechigai_data.dat";

THUMB void SurechigaiData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xe7) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void SurechigaiData::unload()
{
}
