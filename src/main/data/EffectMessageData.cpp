// Dragon Quest V: the effect_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EffectMessageData::s_arg;
void* EffectMessageData::s_buffer;
LevelDataTable EffectMessageData::s_table;
unsigned int EffectMessageData::s_storage[0x1c8];
const char* EffectMessageData::s_file = "data/leveldata/dq5ds_effect_message.dat";

THUMB void EffectMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x18) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
