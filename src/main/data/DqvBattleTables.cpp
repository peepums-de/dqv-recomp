// Dragon Quest V: the battle's data tables at 0x020D3D40 (not in DQIV, which
// filled status::excelParam instead). The tables' files are listed in the
// infocontainer.dat archive, which the tables' setup() loads.
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/HaveStatus.hpp"

extern const char* data_020969cc;       // "data/leveldata/dq5ds_player_level%d.dat"
extern const char data_020969f8[];      // "data/leveldata/infocontainer.dat"
int data_020d3cf8;                      // which archive the tables come from
LevelDataTable data_020d3cfc;
LevelEntry data_020d3d10;               // the table's page buffer

/* A character's level table: one file per character, one record per level. */
extern "C" LevelEntry* func_02030d04(int chara, int level)
{
    char file[0x80];

    if (data_020d3d40.unkfunc_dqv_02030e5c(0x1c) == 0) {
        data_020d3cf8 = 0;
    } else {
        data_020d3cf8 = 1;
    }
    dss::sprintf(file, data_020969cc, chara);
    data_020d3cfc.readHeader(file, data_020d3cf8);
    data_020d3cfc.setBufferSize(sizeof(LevelEntry));
    return (LevelEntry*)data_020d3cfc.get(level, &data_020d3d10, file, data_020d3cf8);
}

#pragma thumb on

DqvBattleTables data_020d3d40;

THUMB DqvBattleTables::DqvBattleTables()
{
}

THUMB DqvBattleTables::~DqvBattleTables()
{
}

/* Loads every table a battle reads (BattleSystem2::initialize's caller). */
extern "C" void func_02030dc0(DqvBattleTables* tables)
{
    tables->data_.setup(data_020969f8, 1, 0);
    FloorListData::load();
    FloorParamData::load();
    EncountTableData::load();
    EncountSpecialData::load();
    MonsterLevelData::load();
    CharacterInitData::load();
    EncountLayoutData::load();
    ActionData::load();
    ActionTypeData::load();
    EffectMessageData::load();
    SplitMessageData::load();
    ItemList::load();
    AppriseItemData::load();
    ShopIndex1Data::load();
    ShopIndex2Data::load();
    ShopIndex3Data::load();
    ShopIndexSugorokuData::load();
    ShopData1Data::load();
    ShopData2Data::load();
    ShopData3Data::load();
    ShopDataSugorokuData::load();
    SlotMessageData::load();
    StadiumMessageData::load();
    PokerMessageData::load();
    SlotDrumData::load();
    StadiumCardData::load();
    CharaData::load();
    BookData::load();
    FieldSymbolData::load();
    VehiclesData::load();
    TimezoneData::load();
    ClutCodeData::load();
    BattleMapData::load();
    EffectColorData::load();
}

/* The container's word at index (the tables' pointer table). */
int DqvBattleTables::unkfunc_dqv_02030e5c(int index)
{
    return ((int*)data_.getAddr())[index];
}
