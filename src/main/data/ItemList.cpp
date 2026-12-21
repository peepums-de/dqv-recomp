// Dragon Quest V: the item_list table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ItemList::s_arg;
void* ItemList::s_buffer;
LevelDataTable ItemList::s_table;
unsigned int ItemList::s_storage[0xb58];
const char* ItemList::s_file = "data/leveldata/dq5ds_item_list.dat";

THUMB void ItemList::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x11) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
