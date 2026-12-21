// Dragon Quest V: the shop_message table, the shops' messages (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopMessageData::s_arg;
void* ShopMessageData::s_buffer;
LevelDataTable ShopMessageData::s_table;
unsigned int ShopMessageData::s_storage[0xc3];
const char* ShopMessageData::s_file = "data/leveldata/dq5ds_shop_message.dat";

THUMB void ShopMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x0) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void ShopMessageData::unload()
{
}
