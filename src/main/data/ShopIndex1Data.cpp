// Dragon Quest V: the shop_index_1 table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

void* ShopIndex1Data::s_buffer;
int ShopIndex1Data::s_arg;
LevelDataTable ShopIndex1Data::s_table;
unsigned char ShopIndex1Data::s_storage[0x10];
const char* ShopIndex1Data::s_file = "data/leveldata/dq5ds_shop_index_1.dat";

THUMB void ShopIndex1Data::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x0) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
