// Dragon Quest V: the camera_file table (DQV's, not in DQIV): the battle
// camera files' names by number (BattleCamera::initCamera)
#include "ov003/btl/BattleCamera.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

int BattleCameraFile::s_arg;
void* BattleCameraFile::s_buffer;
LevelDataTable BattleCameraFile::s_table;
unsigned int BattleCameraFile::s_storage[0x100];
const char* BattleCameraFile::s_file = "data/leveldata/dq5ds_camera_file.dat";

THUMB void BattleCameraFile::load()
{
    if (data_020d3d40.unkfunc_dqv_02030e5c(8) == 0) {
        s_arg = 0;
    } else {
        s_arg = 1;
    }
    s_table.readHeader(s_file, s_arg);
    s_buffer = s_storage;
    s_table.setBufferSize(sizeof(s_storage));
}
