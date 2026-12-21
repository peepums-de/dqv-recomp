// Dragon Quest V: the encount_special table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EncountSpecialData::s_arg;
void* EncountSpecialData::s_buffer;
LevelDataTable EncountSpecialData::s_table;
unsigned int EncountSpecialData::s_storage[0x14];
const char* EncountSpecialData::s_file = "data/leveldata/dq5ds_encount_special.dat";

THUMB void EncountSpecialData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xb) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
