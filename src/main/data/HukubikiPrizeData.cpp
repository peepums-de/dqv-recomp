// Dragon Quest V: the hukubiki_prize table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int HukubikiPrizeData::s_arg;
void* HukubikiPrizeData::s_buffer;
LevelDataTable HukubikiPrizeData::s_table;
unsigned int HukubikiPrizeData::s_storage[0x8];
const char* HukubikiPrizeData::s_file = "data/leveldata/dq5ds_hukubiki_prize.dat";

THUMB void HukubikiPrizeData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x83) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void HukubikiPrizeData::unload()
{
}
