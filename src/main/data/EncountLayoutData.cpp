// Dragon Quest V: the encount_layout table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EncountLayoutData::s_arg;
void* EncountLayoutData::s_buffer;
LevelDataTable EncountLayoutData::s_table;
unsigned int EncountLayoutData::s_storage[0x118];
const char* EncountLayoutData::s_file = "data/leveldata/dq5ds_encount_layout.dat";

THUMB void EncountLayoutData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x16) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
