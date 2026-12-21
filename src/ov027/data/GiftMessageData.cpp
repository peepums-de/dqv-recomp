// Dragon Quest V: the gift_message table, the gift exchange's messages (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int GiftMessageData::s_arg;
void* GiftMessageData::s_buffer;
LevelDataTable GiftMessageData::s_table;
unsigned int GiftMessageData::s_storage[0x2e];
const char* GiftMessageData::s_file = "data/leveldata/dq5ds_gift_message.dat";

THUMB void GiftMessageData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x81) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void GiftMessageData::unload()
{
}
