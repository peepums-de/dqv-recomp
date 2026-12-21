// Dragon Quest V: the effect_color table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EffectColorData::s_arg;
void* EffectColorData::s_buffer;
LevelDataTable EffectColorData::s_table;
unsigned int EffectColorData::s_storage[0x380];
const char* EffectColorData::s_file = "data/leveldata/dq5ds_effect_color.dat";

THUMB void EffectColorData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x72) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
