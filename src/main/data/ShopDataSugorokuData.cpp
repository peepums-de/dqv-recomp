// Dragon Quest V: the shop_data_sugoroku table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopDataSugorokuData::s_arg;
void* ShopDataSugorokuData::s_buffer;
LevelDataTable ShopDataSugorokuData::s_table;
unsigned int ShopDataSugorokuData::s_storage[0x14];
const char* ShopDataSugorokuData::s_file = "data/leveldata/dq5ds_shop_data_sugoroku.dat";

THUMB void ShopDataSugorokuData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9c) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
