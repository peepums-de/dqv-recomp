// Dragon Quest V: the effect_param table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* EffectParamData::s_buffer;
int EffectParamData::s_arg;
LevelDataTable EffectParamData::s_table;
const char* EffectParamData::s_file = "data/leveldata/dq5ds_effect_param.dat";

THUMB void EffectParamData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xa) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void EffectParamData::unload()
{
    s_table.freeBuffer(s_buffer);
}
