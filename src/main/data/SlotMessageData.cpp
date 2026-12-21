// Dragon Quest V: the slot_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SlotMessageData::s_arg;
void* SlotMessageData::s_buffer;
LevelDataTable SlotMessageData::s_table;
unsigned int SlotMessageData::s_storage[0x14];
const char* SlotMessageData::s_file = "data/leveldata/dq5ds_slot_message.dat";

THUMB void SlotMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x85) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
