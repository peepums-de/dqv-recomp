// Dragon Quest V: the map_camera table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int MapCameraData::s_arg;
void* MapCameraData::s_buffer;
LevelDataTable MapCameraData::s_table;
unsigned int MapCameraData::s_storage[0x104];
const char* MapCameraData::s_file = "data/leveldata/dq5ds_map_camera.dat";

THUMB void MapCameraData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x12) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void MapCameraData::unload()
{
}
