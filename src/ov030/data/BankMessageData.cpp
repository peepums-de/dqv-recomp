// Dragon Quest V: the bank_message table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BankMessageData::s_arg;
void* BankMessageData::s_buffer;
LevelDataTable BankMessageData::s_table;
unsigned int BankMessageData::s_storage[0x2e];
const char* BankMessageData::s_file = "data/leveldata/dq5ds_bank_message.dat";

THUMB void BankMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x82) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void BankMessageData::unload()
{
}
