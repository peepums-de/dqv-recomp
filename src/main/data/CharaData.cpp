// Dragon Quest V: the chara_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int CharaData::s_arg;
void* CharaData::s_buffer;
LevelDataTable CharaData::s_table;
unsigned int CharaData::s_storage[0x200];
const char* CharaData::s_file = "data/leveldata/dq5ds_chara_data.dat";

THUMB void CharaData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x10) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
