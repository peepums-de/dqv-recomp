// Dragon Quest V: the back_color table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BackColorData::s_arg;
void* BackColorData::s_buffer;
LevelDataTable BackColorData::s_table;
unsigned int BackColorData::s_storage[0xb4];
const char* BackColorData::s_file = "data/leveldata/dq5ds_back_color.dat";

THUMB void BackColorData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xe) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void BackColorData::unload()
{
}
