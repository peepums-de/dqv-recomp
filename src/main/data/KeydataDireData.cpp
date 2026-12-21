// Dragon Quest V: the keydata_dire table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeydataDireData::s_buffer;
int KeydataDireData::s_arg;
LevelDataTable KeydataDireData::s_table;
const char* KeydataDireData::s_file = "data/leveldata/dq5ds_keydata_dire.dat";

THUMB void KeydataDireData::load()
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

THUMB void KeydataDireData::unload()
{
    s_table.freeBuffer(s_buffer);
}
