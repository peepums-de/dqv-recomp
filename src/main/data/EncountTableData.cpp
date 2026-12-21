// Dragon Quest V: the encount_data table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EncountTableData::s_arg;
void* EncountTableData::s_buffer;
LevelDataTable EncountTableData::s_table;
unsigned int EncountTableData::s_storage[0x46];
const char* EncountTableData::s_file = "data/leveldata/dq5ds_encount_data.dat";

THUMB void EncountTableData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
