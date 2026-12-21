// Dragon Quest V: the event_flag table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* EventFlagData::s_buffer;
int EventFlagData::s_arg;
LevelDataTable EventFlagData::s_table;
const char* EventFlagData::s_file = "data/leveldata/dq5ds_event_flag.dat";

THUMB void EventFlagData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x3) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void EventFlagData::unload()
{
    s_table.freeBuffer(s_buffer);
}
