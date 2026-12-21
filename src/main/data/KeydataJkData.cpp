// Dragon Quest V: the keydata_jk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeydataJkData::s_buffer;
int KeydataJkData::s_arg;
LevelDataTable KeydataJkData::s_table;
const char* KeydataJkData::s_file = "data/leveldata/dq5ds_keydata_jk.dat";

THUMB void KeydataJkData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xbf) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void KeydataJkData::unload()
{
    s_table.freeBuffer(s_buffer);
}
