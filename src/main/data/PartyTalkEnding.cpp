// Dragon Quest V: the ending's party talk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkEnding::s_buffer;
int PartyTalkEnding::s_arg;
LevelDataTable PartyTalkEnding::s_table;
const char* PartyTalkEnding::s_file = "data/leveldata/dq5ds_partytalk_ending.dat";

THUMB void PartyTalkEnding::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xcb) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PartyTalkEnding::unload()
{
    s_table.freeBuffer(s_buffer);
}
