// Dragon Quest V: the timezone table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int TimezoneData::s_arg;
void* TimezoneData::s_buffer;
LevelDataTable TimezoneData::s_table;
unsigned int TimezoneData::s_storage[0x8];
const char* TimezoneData::s_file = "data/leveldata/dq5ds_timezone.dat";

THUMB void TimezoneData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x17) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
