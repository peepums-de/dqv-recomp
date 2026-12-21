// Dragon Quest V: the vehicles table (DQV's, not in DQIV)
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int VehiclesData::s_arg;
void* VehiclesData::s_buffer;
LevelDataTable VehiclesData::s_table;
unsigned int VehiclesData::s_storage[0x7c];
const char* VehiclesData::s_file = "data/leveldata/dq5ds_vehicles.dat";

THUMB void VehiclesData::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(0x1a) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
    s_table.get(0, s_buffer, s_file, s_arg);  // reads the first page
}

THUMB void VehiclesData::unload()
{
}
