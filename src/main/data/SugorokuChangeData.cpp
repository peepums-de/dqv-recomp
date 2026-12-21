// Dragon Quest V: the sugoroku_change table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuChangeData::s_arg;
void* SugorokuChangeData::s_buffer;
LevelDataTable SugorokuChangeData::s_table;
unsigned int SugorokuChangeData::s_storage[0xc];
const char* SugorokuChangeData::s_file = "data/leveldata/dq5ds_sugoroku_change.dat";

THUMB void SugorokuChangeData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x98) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuChangeData::unload()
{
}
