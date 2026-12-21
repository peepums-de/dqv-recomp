// Dragon Quest V: the sugoroku_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuData::s_arg;
void* SugorokuData::s_buffer;
LevelDataTable SugorokuData::s_table;
unsigned int SugorokuData::s_storage[0x2a0];
const char* SugorokuData::s_file = "data/leveldata/dq5ds_sugoroku_data.dat";

THUMB void SugorokuData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x96) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuData::unload()
{
}
