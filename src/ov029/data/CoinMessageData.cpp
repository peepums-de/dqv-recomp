// Dragon Quest V: the coin_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int CoinMessageData::s_arg;
void* CoinMessageData::s_buffer;
LevelDataTable CoinMessageData::s_table;
unsigned int CoinMessageData::s_storage[0x1a];
const char* CoinMessageData::s_file = "data/leveldata/dq5ds_coin_message.dat";

THUMB void CoinMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x80) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void CoinMessageData::unload()
{
}
