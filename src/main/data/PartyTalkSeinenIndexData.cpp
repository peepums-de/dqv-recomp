// Dragon Quest V: the partytalk_seinen_index table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkSeinenIndexData::s_buffer;
int PartyTalkSeinenIndexData::s_arg;
LevelDataTable PartyTalkSeinenIndexData::s_table;
const char* PartyTalkSeinenIndexData::s_file = "data/leveldata/dq5ds_partytalk_seinen_index.dat";

THUMB void PartyTalkSeinenIndexData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xce) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void PartyTalkSeinenIndexData::unload()
{
    s_table.freeBuffer(s_buffer);
}
