// Dragon Quest V: the character_init table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int CharacterInitData::s_arg;
void* CharacterInitData::s_buffer;
LevelDataTable CharacterInitData::s_table;
unsigned int CharacterInitData::s_storage[0x7d2];
const char* CharacterInitData::s_file = "data/leveldata/dq5ds_character_init.dat";

THUMB void CharacterInitData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x5) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
