// Dragon Quest V: finds a map's record and a battle map's record (DQV's, not in DQIV;
// StageStatus reads them)
#include "main/data/LevelData.hpp"

struct DqvMapRecord;
struct DqvBtlMapRecord;

// the floor list's record i is the map's number; the floor params' record i its flags
THUMB DqvMapRecord* unkfunc_dqv_020398e0(int mapNo)
{
    for (int i = 0; i < 0x274; i++) {
        if (mapNo == *(unsigned short*)FloorListData::s_table.get(i, FloorListData::s_buffer, FloorListData::s_file, FloorListData::s_arg)) {
            return (DqvMapRecord*)FloorParamData::s_table.get(i, FloorParamData::s_buffer, FloorParamData::s_file, FloorParamData::s_arg);
        }
    }
    return 0;
}

// the battle map whose number (byte 3) is btlMapNo
THUMB DqvBtlMapRecord* unkfunc_dqv_02039948(int btlMapNo)
{
    for (unsigned int i = 0; i < BattleMapData::s_table.count_; i++) {
        if (btlMapNo == ((unsigned char*)BattleMapData::s_table.get(i, BattleMapData::s_buffer, BattleMapData::s_file, BattleMapData::s_arg))[3]) {
            return (DqvBtlMapRecord*)BattleMapData::s_table.get(i, BattleMapData::s_buffer, BattleMapData::s_file, BattleMapData::s_arg);
        }
    }
    return 0;
}
