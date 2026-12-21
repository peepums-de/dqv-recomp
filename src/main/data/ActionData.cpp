// Dragon Quest V: the action table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ActionData::s_arg;
void* ActionData::s_buffer;
LevelDataTable ActionData::s_table;
unsigned int ActionData::s_storage[0x1f40];
const char* ActionData::s_file = "data/leveldata/dq5ds_action.dat";

THUMB void ActionData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x2) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
