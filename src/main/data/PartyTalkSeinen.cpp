// Dragon Quest V: the young man's party talk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkSeinen::s_buffer;
int PartyTalkSeinen::s_arg;
LevelDataTable PartyTalkSeinen::s_table;
const char* PartyTalkSeinen::s_file = "data/leveldata/dq5ds_partytalk_seinen.dat";

THUMB void PartyTalkSeinen::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xc9) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PartyTalkSeinen::unload()
{
    s_table.freeBuffer(s_buffer);
}
