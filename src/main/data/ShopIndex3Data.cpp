// Dragon Quest V: the shop_index_3 table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopIndex3Data::s_arg;
void* ShopIndex3Data::s_buffer;
LevelDataTable ShopIndex3Data::s_table;
unsigned int ShopIndex3Data::s_storage[0xa];
const char* ShopIndex3Data::s_file = "data/leveldata/dq5ds_shop_index_3.dat";

THUMB void ShopIndex3Data::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x75) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
