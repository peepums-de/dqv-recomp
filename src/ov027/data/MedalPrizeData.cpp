// Dragon Quest V: the medal_prize table, the medal king's prizes (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MedalPrizeData::s_arg;
void* MedalPrizeData::s_buffer;
LevelDataTable MedalPrizeData::s_table;
unsigned int MedalPrizeData::s_storage[0x7];
const char* MedalPrizeData::s_file = "data/leveldata/dq5ds_medal_prize.dat";

THUMB void MedalPrizeData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x87) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);   // the first page now
}

THUMB void MedalPrizeData::unload()
{
}
