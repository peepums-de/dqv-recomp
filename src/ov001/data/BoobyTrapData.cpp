// Dragon Quest V: the booby_trap table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BoobyTrapData::s_arg;
void* BoobyTrapData::s_buffer;
LevelDataTable BoobyTrapData::s_table;
unsigned int BoobyTrapData::s_storage[0x3c];
const char* BoobyTrapData::s_file = "data/leveldata/dq5ds_booby_trap.dat";

THUMB void BoobyTrapData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xdc) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void BoobyTrapData::unload()
{
}
