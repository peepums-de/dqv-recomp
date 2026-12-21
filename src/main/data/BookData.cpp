// Dragon Quest V: the book_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BookData::s_arg;
void* BookData::s_buffer;
LevelDataTable BookData::s_table;
unsigned int BookData::s_storage[0xc];
const char* BookData::s_file = "data/leveldata/dq5ds_book_data.dat";

THUMB void BookData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xd2) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
