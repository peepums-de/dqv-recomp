// Dragon Quest V: the mirror_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MirrorMessageData::s_arg;
void* MirrorMessageData::s_buffer;
LevelDataTable MirrorMessageData::s_table;
unsigned int MirrorMessageData::s_storage[0x14];
const char* MirrorMessageData::s_file = "data/leveldata/dq5ds_mirror_message.dat";

THUMB void MirrorMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x14) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void MirrorMessageData::unload()
{
}
