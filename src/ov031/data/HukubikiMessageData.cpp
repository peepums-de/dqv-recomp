// Dragon Quest V: the hukubiki_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int HukubikiMessageData::s_arg;
void* HukubikiMessageData::s_buffer;
LevelDataTable HukubikiMessageData::s_table;
unsigned int HukubikiMessageData::s_storage[0x3c];
const char* HukubikiMessageData::s_file = "data/leveldata/dq5ds_hukubiki_message.dat";

THUMB void HukubikiMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7c) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void HukubikiMessageData::unload()
{
}
