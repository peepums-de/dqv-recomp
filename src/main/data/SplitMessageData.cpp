// Dragon Quest V: the split_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SplitMessageData::s_arg;
void* SplitMessageData::s_buffer;
LevelDataTable SplitMessageData::s_table;
unsigned int SplitMessageData::s_storage[0x262];
const char* SplitMessageData::s_file = "data/leveldata/dq5ds_split_message.dat";

THUMB void SplitMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x12) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
