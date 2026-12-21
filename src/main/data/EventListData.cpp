// Dragon Quest V: the event_list table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* EventListData::s_buffer;
int EventListData::s_arg;
LevelDataTable EventListData::s_table;
const char* EventListData::s_file = "data/leveldata/dq5ds_event_list.dat";

THUMB void EventListData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xc) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void EventListData::unload()
{
    s_table.freeBuffer(s_buffer);
}
