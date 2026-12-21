// Dragon Quest V: the inn_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int InnMessageData::s_arg;
void* InnMessageData::s_buffer;
LevelDataTable InnMessageData::s_table;
unsigned int InnMessageData::s_storage[0x20];
const char* InnMessageData::s_file = "data/leveldata/dq5ds_inn_message.dat";

THUMB void InnMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7f) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void InnMessageData::unload()
{
}
