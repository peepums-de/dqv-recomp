// Dragon Quest V: the sugoroku_drop table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuDropData::s_arg;
void* SugorokuDropData::s_buffer;
LevelDataTable SugorokuDropData::s_table;
unsigned int SugorokuDropData::s_storage[0x2c];
const char* SugorokuDropData::s_file = "data/leveldata/dq5ds_sugoroku_drop.dat";

THUMB void SugorokuDropData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9e) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuDropData::unload()
{
}
