// Dragon Quest V: the sugoroku_stage table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* SugorokuStageData::s_buffer;
int SugorokuStageData::s_arg;
LevelDataTable SugorokuStageData::s_table;
const char* SugorokuStageData::s_file = "data/leveldata/dq5ds_sugoroku_stage.dat";

THUMB void SugorokuStageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9a) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void SugorokuStageData::unload()
{
    s_table.freeBuffer(s_buffer);
}
