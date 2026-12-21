// Dragon Quest V: the sugoroku_panel table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int SugorokuPanelData::s_arg;
void* SugorokuPanelData::s_buffer;
LevelDataTable SugorokuPanelData::s_table;
unsigned int SugorokuPanelData::s_storage[0x1e];
const char* SugorokuPanelData::s_file = "data/leveldata/dq5ds_sugoroku_panel.dat";

THUMB void SugorokuPanelData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x9b) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}

THUMB void SugorokuPanelData::unload()
{
}
