// Dragon Quest V: the child's party talk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkYounen::s_buffer;
int PartyTalkYounen::s_arg;
LevelDataTable PartyTalkYounen::s_table;
const char* PartyTalkYounen::s_file = "data/leveldata/dq5ds_partytalk_younen.dat";

THUMB void PartyTalkYounen::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xc8) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PartyTalkYounen::unload()
{
    s_table.freeBuffer(s_buffer);
}
