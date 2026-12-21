// Dragon Quest V: the partytalk_younen_index table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* PartyTalkYounenIndexData::s_buffer;
int PartyTalkYounenIndexData::s_arg;
LevelDataTable PartyTalkYounenIndexData::s_table;
const char* PartyTalkYounenIndexData::s_file = "data/leveldata/dq5ds_partytalk_younen_index.dat";

THUMB void PartyTalkYounenIndexData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xcd) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_table.allocBuffer();
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void PartyTalkYounenIndexData::unload()
{
    s_table.freeBuffer(s_buffer);
}
