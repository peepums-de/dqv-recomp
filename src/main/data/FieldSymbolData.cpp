// Dragon Quest V: the field_symbol table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int FieldSymbolData::s_arg;
void* FieldSymbolData::s_buffer;
LevelDataTable FieldSymbolData::s_table;
unsigned int FieldSymbolData::s_storage[0x11d];
const char* FieldSymbolData::s_file = "data/leveldata/dq5ds_field_symbol.dat";

THUMB void FieldSymbolData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0xd) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}
