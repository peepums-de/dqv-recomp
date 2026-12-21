// Dragon Quest V: the character_width table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* CharacterWidthData::s_buffer;
int CharacterWidthData::s_arg;
LevelDataTable CharacterWidthData::s_table;
const char* CharacterWidthData::s_file = "data/leveldata/dq5ds_character_width.dat";

THUMB void CharacterWidthData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xd4) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void CharacterWidthData::unload()
{
    s_table.freeBuffer(s_buffer);
}
