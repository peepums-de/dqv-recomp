// Dragon Quest V: DQV's own lookups in the level data tables, members of g_charaData
// (none of them uses the object): a map's shop index, colour correction, furniture,
// town map and camera records, Rura's towns from the vehicles table, the floor list's
// names and types.
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/GameFlag.hpp"

// a record of the shop index tables: the map it is for
struct ShopIndexRecord {
    unsigned short mapNo;                       // 0x00
};

CharaData g_charaData;

THUMB CharaData::CharaData()
{
}

THUMB CharaData::~CharaData()
{
}

// the shop index record of the map in table 0-2 (3: the sugoroku board's), -1 if none
THUMB int CharaData::getShopIndexRecord(int mapNo, int table)
{
    unsigned int count;
    switch (table) {
    case 0:
        count = ShopIndex1Data::s_table.count_;
        break;
    case 1:
        count = ShopIndex2Data::s_table.count_;
        break;
    case 2:
        count = ShopIndex3Data::s_table.count_;
        break;
    default:
        count = ShopIndexSugorokuData::s_table.count_;
        break;
    }
    for (unsigned int i = 0; i < count; i++) {
        int no;
        switch (table) {
        case 0:
            no = ((ShopIndexRecord*)ShopIndex1Data::s_table.get(i, ShopIndex1Data::s_buffer, ShopIndex1Data::s_file, ShopIndex1Data::s_arg))->mapNo;
            break;
        case 1:
            no = ((ShopIndexRecord*)ShopIndex2Data::s_table.get(i, ShopIndex2Data::s_buffer, ShopIndex2Data::s_file, ShopIndex2Data::s_arg))->mapNo;
            break;
        case 2:
            no = ((ShopIndexRecord*)ShopIndex3Data::s_table.get(i, ShopIndex3Data::s_buffer, ShopIndex3Data::s_file, ShopIndex3Data::s_arg))->mapNo;
            break;
        default:
            no = ((ShopIndexRecord*)ShopIndexSugorokuData::s_table.get(i, ShopIndexSugorokuData::s_buffer, ShopIndexSugorokuData::s_file, ShopIndexSugorokuData::s_arg))->mapNo;
            break;
        }
        if (no == mapNo) {
            return i;
        }
    }
    return -1;
}

// the map's colour correction record (-1: none)
THUMB int CharaData::getColorCorrectRecord(int mapNo)
{
    for (unsigned int i = 0; i < ColorCorrectData::s_table.count_; i++) {
        if (mapNo == ColorCorrectData::get(i)->mapNo) {
            return i;
        }
    }
    return -1;
}

// the map's furniture record (-1: none)
THUMB int CharaData::getFurnitureRecord(int mapNo)
{
    int index = -1;
    FurnitureListData::load();
    for (unsigned int i = 0; i < FurnitureListData::s_table.count_; i++) {
        if (mapNo == FurnitureListData::get(i)->mapNo) {
            index = i;
            break;
        }
    }
    FurnitureListData::unload();
    return index;
}

THUMB int CharaData::find(int id)
{
    for (unsigned int i = 0; i < CharaData::s_table.count_; i++) {
        if (id == CharaData::get(i)->id) {
            return i;
        }
    }
    return 0;
}

// the vehicles record of Rura's town (symbol 0x41) on this chapter's world map
THUMB int CharaData::getRuraTownVehiclesRecord()
{
    for (unsigned int i = 0; i < VehiclesData::s_table.count_; i++) {
        if (data_020d4718.unk_04 == 2) {
            if (VehiclesData::get(i)->isWorld2()) {
                goto check;
            }
            continue;
        } else if (!VehiclesData::get(i)->isWorld3()) {
            continue;
        }
    check:
        if (VehiclesData::get(i)->symbol_ == 0x41) {
            return i;
        }
    }
    return -1;
}

// the world map symbol of the town (counted by symbol) on this chapter's world map
THUMB int CharaData::getTownSymbol(int mapNo)
{
    int symbol = 0;
    int prev = 0;
    for (unsigned int i = 0; i < VehiclesData::s_table.count_; i++) {
        if (prev != VehiclesData::get(i)->symbol_) {
            symbol++;
        }
        prev = VehiclesData::get(i)->symbol_;
        if (data_020d4718.unk_04 == 1) {
            if (VehiclesData::get(i)->isWorld1()) {
                goto check;
            }
            continue;
        } else if (data_020d4718.unk_04 == 2) {
            if (VehiclesData::get(i)->isWorld2()) {
                goto check;
            }
            continue;
        } else if (data_020d4718.unk_04 == 3) {
            if (!VehiclesData::get(i)->isWorld3()) {
                continue;
            }
        }
    check:
        if (mapNo == VehiclesData::get(i)->mapNo_) {
            return symbol;
        }
    }
    return -1;
}

// the vehicles record of the world map symbol (counted as above) on this chapter's world map
THUMB int CharaData::getVehiclesRecordBySymbol(int symbolNo)
{
    int symbol = 0;
    int prev = 0;
    for (unsigned int i = 0; i < VehiclesData::s_table.count_; i++) {
        if (prev != VehiclesData::get(i)->symbol_) {
            symbol++;
        }
        prev = VehiclesData::get(i)->symbol_;
        if (data_020d4718.unk_04 == 1) {
            if (VehiclesData::get(i)->isWorld1()) {
                goto check;
            }
            continue;
        } else if (data_020d4718.unk_04 == 2) {
            if (VehiclesData::get(i)->isWorld2()) {
                goto check;
            }
            continue;
        } else if (!VehiclesData::get(i)->isWorld3()) {
            continue;
        }
    check:
        if (symbol == symbolNo) {
            return i;
        }
    }
    return -1;
}

THUMB int CharaData::getMapCameraRecord(int mapNo)
{
    for (unsigned int i = 0; i < MapCameraData::s_table.count_; i++) {
        if (mapNo == MapCameraData::get(i)->mapNo) {
            return i;
        }
    }
    return -1;
}

THUMB int CharaData::getMapCameraRecordByType(int mapType)
{
    if (data_0209d6cc.mapType_ == 10 && data_020d432c.check(0x194)) {
        return 5;
    }
    for (unsigned int i = 0; i < MapCameraData::s_table.count_; i++) {
        if (mapType == MapCameraData::get(i)->mapType) {
            if (MapCameraData::get(i)->flag == 0) {
                return i;
            }
            if (!data_020d432c.check(MapCameraData::get(i)->flag)) {
                return i;
            }
        }
    }
    return -1;
}

THUMB int CharaData::getFloorMapNo(const char* name)
{
    int count = FloorListData::s_table.count_;
    for (int i = 0; i < count; i++) {
        FloorListRecord* record = FloorListData::get(i);
        const char* floor = record->name;
        if (name[0] == record->name[0] && name[1] == floor[1] && dss::strcmp(name, floor) == 0) {
            return record->mapNo;
        }
    }
    return 0;
}

THUMB char* CharaData::getFloorName(int mapNo)
{
    int count = FloorListData::s_table.count_;
    for (int i = 0; i < count; i++) {
        FloorListRecord* record = FloorListData::get(i);
        if (mapNo == record->mapNo) {
            return record->name;
        }
    }
    return 0;
}

THUMB int CharaData::getFloorMapType(int mapNo)
{
    int count = FloorListData::s_table.count_;
    for (int i = 0; i < count; i++) {
        FloorListRecord* record = FloorListData::get(i);
        if (mapNo == record->mapNo) {
            return record->mapType;
        }
    }
    return 0;
}

THUMB int CharaData::getCurrentFloorRecord()
{
    int mapNo = data_0209d6cc.mapNo_;
    int count = FloorListData::s_table.count_;
    for (int i = 0; i < count; i++) {
        if (mapNo == FloorListData::get(i)->mapNo) {
            return i;
        }
    }
    return 0;
}
