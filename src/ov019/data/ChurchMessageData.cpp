// Dragon Quest V: the church_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ChurchMessageData::s_arg;
void* ChurchMessageData::s_buffer;
LevelDataTable ChurchMessageData::s_table;
unsigned int ChurchMessageData::s_storage[0x84];
const char* ChurchMessageData::s_file = "data/leveldata/dq5ds_church_message.dat";

THUMB void ChurchMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7b) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void ChurchMessageData::unload()
{
}
