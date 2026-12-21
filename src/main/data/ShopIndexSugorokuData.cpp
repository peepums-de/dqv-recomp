// Dragon Quest V: the shop_index_sugoroku table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopIndexSugorokuData::s_arg;
void* ShopIndexSugorokuData::s_buffer;
LevelDataTable ShopIndexSugorokuData::s_table;
unsigned int ShopIndexSugorokuData::s_storage[0xa];
const char* ShopIndexSugorokuData::s_file = "data/leveldata/dq5ds_shop_index_sugoroku.dat";

THUMB void ShopIndexSugorokuData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9d) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
