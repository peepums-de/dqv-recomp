// Dragon Quest V: the keytable_jk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeytableJkData::s_buffer;
int KeytableJkData::s_arg;
LevelDataTable KeytableJkData::s_table;
const char* KeytableJkData::s_file = "data/leveldata/dq5ds_keytable_jk.dat";

THUMB void KeytableJkData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xc1) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void KeytableJkData::unload()
{
    s_table.freeBuffer(s_buffer);
}
