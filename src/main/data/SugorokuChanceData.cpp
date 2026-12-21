// Dragon Quest V: the sugoroku_chance table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuChanceData::s_arg;
void* SugorokuChanceData::s_buffer;
LevelDataTable SugorokuChanceData::s_table;
unsigned int SugorokuChanceData::s_storage[0x75];
const char* SugorokuChanceData::s_file = "data/leveldata/dq5ds_sugoroku_chance.dat";

THUMB void SugorokuChanceData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x97) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuChanceData::unload()
{
}
