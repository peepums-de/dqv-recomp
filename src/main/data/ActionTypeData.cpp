// Dragon Quest V: the action_type table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ActionTypeData::s_arg;
void* ActionTypeData::s_buffer;
LevelDataTable ActionTypeData::s_table;
unsigned int ActionTypeData::s_storage[0x66];
const char* ActionTypeData::s_file = "data/leveldata/dq5ds_action_type.dat";

THUMB void ActionTypeData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x8) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
