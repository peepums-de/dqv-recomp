// Dragon Quest V: the jisan_message table, the monster keeper's (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int JisanMessageData::s_arg;
void* JisanMessageData::s_buffer;
LevelDataTable JisanMessageData::s_table;
unsigned int JisanMessageData::s_storage[0x96];
const char* JisanMessageData::s_file = "data/leveldata/dq5ds_jisan_message.dat";

THUMB void JisanMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7d) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void JisanMessageData::unload()
{
}
