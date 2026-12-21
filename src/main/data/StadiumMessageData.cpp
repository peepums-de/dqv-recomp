// Dragon Quest V: the stadium_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int StadiumMessageData::s_arg;
void* StadiumMessageData::s_buffer;
LevelDataTable StadiumMessageData::s_table;
unsigned int StadiumMessageData::s_storage[0x14];
const char* StadiumMessageData::s_file = "data/leveldata/dq5ds_stadium_message.dat";

THUMB void StadiumMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x86) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
