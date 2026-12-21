// Dragon Quest V: the partytalk_monster table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkMonsterData::s_buffer;
int PartyTalkMonsterData::s_arg;
LevelDataTable PartyTalkMonsterData::s_table;
const char* PartyTalkMonsterData::s_file = "data/leveldata/dq5ds_partytalk_monster.dat";

THUMB void PartyTalkMonsterData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xcc) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PartyTalkMonsterData::unload()
{
    s_table.freeBuffer(s_buffer);
}
