// Dragon Quest V: the ending petals' table (overlay 4); DQV's own, like main's
// LevelData tables, its page in a buffer of the overlay
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int EndHanabiraData::s_arg;
void* EndHanabiraData::s_buffer;
LevelDataTable EndHanabiraData::s_table;
const char* EndHanabiraData::s_file = "data/leveldata/dq5ds_endhanabira.dat";
static char s_page[0xF8];

THUMB void EndHanabiraData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xf9) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_page;
    s_table.setBufferSize(sizeof(s_page));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
