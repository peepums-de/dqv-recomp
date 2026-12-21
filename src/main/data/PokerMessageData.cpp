// Dragon Quest V: the poker_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int PokerMessageData::s_arg;
void* PokerMessageData::s_buffer;
LevelDataTable PokerMessageData::s_table;
unsigned int PokerMessageData::s_storage[0x20];
const char* PokerMessageData::s_file = "data/leveldata/dq5ds_poker_message.dat";

THUMB void PokerMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x84) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
