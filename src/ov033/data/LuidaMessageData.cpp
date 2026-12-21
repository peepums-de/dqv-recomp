// Dragon Quest V: the luida_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int LuidaMessageData::s_arg;
void* LuidaMessageData::s_buffer;
LevelDataTable LuidaMessageData::s_table;
unsigned int LuidaMessageData::s_storage[0x3c];
const char* LuidaMessageData::s_file = "data/leveldata/dq5ds_luida_message.dat";

THUMB void LuidaMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void LuidaMessageData::unload()
{
}
