// Dragon Quest V: the shop_data_2 table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ShopData2Data::s_arg;
void* ShopData2Data::s_buffer;
LevelDataTable ShopData2Data::s_table;
unsigned int ShopData2Data::s_storage[0x14];
const char* ShopData2Data::s_file = "data/leveldata/dq5ds_shop_data_2.dat";

THUMB void ShopData2Data::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x77) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
