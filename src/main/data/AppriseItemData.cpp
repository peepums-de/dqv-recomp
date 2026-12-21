// Dragon Quest V: the apprise_item table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int AppriseItemData::s_arg;
void* AppriseItemData::s_buffer;
LevelDataTable AppriseItemData::s_table;
unsigned int AppriseItemData::s_storage[0x64];
const char* AppriseItemData::s_file = "data/leveldata/dq5ds_apprise_item.dat";

THUMB void AppriseItemData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x4) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
