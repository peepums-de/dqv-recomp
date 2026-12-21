// Dragon Quest V: the boy's party talk table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkSounen::s_buffer;
int PartyTalkSounen::s_arg;
LevelDataTable PartyTalkSounen::s_table;
const char* PartyTalkSounen::s_file = "data/leveldata/dq5ds_partytalk_sounen.dat";

THUMB void PartyTalkSounen::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xca) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
}

THUMB void PartyTalkSounen::unload()
{
    s_table.freeBuffer(s_buffer);
}
