// Dragon Quest V: the shop_data_1 table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopData1Data::s_arg;
void* ShopData1Data::s_buffer;
LevelDataTable ShopData1Data::s_table;
unsigned int ShopData1Data::s_storage[0x14];
const char* ShopData1Data::s_file = "data/leveldata/dq5ds_shop_data_1.dat";

THUMB void ShopData1Data::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x76) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
