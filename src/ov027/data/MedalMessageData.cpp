// Dragon Quest V: the medal_message table, the medal king's messages (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MedalMessageData::s_arg;
void* MedalMessageData::s_buffer;
LevelDataTable MedalMessageData::s_table;
unsigned int MedalMessageData::s_storage[0x2a];
const char* MedalMessageData::s_file = "data/leveldata/dq5ds_medal_message.dat";

THUMB void MedalMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7a) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void MedalMessageData::unload()
{
}
