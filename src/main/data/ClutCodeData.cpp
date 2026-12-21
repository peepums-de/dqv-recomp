// Dragon Quest V: the clut_code table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ClutCodeData::s_arg;
void* ClutCodeData::s_buffer;
LevelDataTable ClutCodeData::s_table;
unsigned int ClutCodeData::s_storage[0x30];
const char* ClutCodeData::s_file = "data/leveldata/dq5ds_clut_code.dat";

THUMB void ClutCodeData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x6) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
