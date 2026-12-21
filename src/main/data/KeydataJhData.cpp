// Dragon Quest V: the keydata_jh table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeydataJhData::s_buffer;
int KeydataJhData::s_arg;
LevelDataTable KeydataJhData::s_table;
const char* KeydataJhData::s_file = "data/leveldata/dq5ds_keydata_jh.dat";

THUMB void KeydataJhData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xbe) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void KeydataJhData::unload()
{
    s_table.freeBuffer(s_buffer);
}
