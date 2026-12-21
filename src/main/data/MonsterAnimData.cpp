// Dragon Quest V: the monster_anim table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MonsterAnimData::s_arg;
void* MonsterAnimData::s_buffer;
LevelDataTable MonsterAnimData::s_table;
unsigned int MonsterAnimData::s_storage[0x3c];
const char* MonsterAnimData::s_file = "data/leveldata/dq5ds_monster_anim.dat";

THUMB void MonsterAnimData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x14) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void MonsterAnimData::unload()
{
}
