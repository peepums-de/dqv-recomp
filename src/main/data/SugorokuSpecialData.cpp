// Dragon Quest V: the sugoroku_special table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuSpecialData::s_arg;
void* SugorokuSpecialData::s_buffer;
LevelDataTable SugorokuSpecialData::s_table;
unsigned int SugorokuSpecialData::s_storage[0x40];
const char* SugorokuSpecialData::s_file = "data/leveldata/dq5ds_sugoroku_special.dat";

THUMB void SugorokuSpecialData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x99) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuSpecialData::unload()
{
}
