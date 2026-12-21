// Dragon Quest V: the keytable_dire table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* KeytableDireData::s_buffer;
int KeytableDireData::s_arg;
LevelDataTable KeytableDireData::s_table;
const char* KeytableDireData::s_file = "data/leveldata/dq5ds_keytable_dire.dat";

THUMB void KeytableDireData::load()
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

THUMB void KeytableDireData::unload()
{
    s_table.freeBuffer(s_buffer);
}
