// Dragon Quest V: the stadium_card table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int StadiumCardData::s_arg;
void* StadiumCardData::s_buffer;
LevelDataTable StadiumCardData::s_table;
unsigned int StadiumCardData::s_storage[0xcc];
const char* StadiumCardData::s_file = "data/leveldata/dq5ds_stadium_card.dat";

THUMB void StadiumCardData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xac) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
