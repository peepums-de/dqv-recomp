// Dragon Quest V: the keytable_arpha table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeytableArphaData::s_buffer;
int KeytableArphaData::s_arg;
LevelDataTable KeytableArphaData::s_table;
const char* KeytableArphaData::s_file = "data/leveldata/dq5ds_keytable_arpha.dat";

THUMB void KeytableArphaData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xc0) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void KeytableArphaData::unload()
{
    s_table.freeBuffer(s_buffer);
}
