// Dragon Quest V: the color_correct table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int ColorCorrectData::s_arg;
void* ColorCorrectData::s_buffer;
LevelDataTable ColorCorrectData::s_table;
unsigned int ColorCorrectData::s_storage[0x100];
const char* ColorCorrectData::s_file = "data/leveldata/dq5ds_color_correct.dat";

THUMB void ColorCorrectData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x7) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void ColorCorrectData::unload()
{
}
