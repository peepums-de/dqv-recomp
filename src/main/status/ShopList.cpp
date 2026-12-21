// DQIV's ShopList as DQV has it (main 0x020314E8-0x02031954): the shop lists
// of a map are records in one of four tables (data_020d445c picks it: 0-2
// dq5ds_shop_data_1-3.dat, else the sugoroku board's), from the map's base
// index (g_Stage.unk_dqv_a4 * 64) and the shop's offset.
#include "main/status/ShopList.hpp"
#include "main/status/StageStatus.hpp"
#include "main/data/LevelData.hpp"

status::ShopList status::g_Shop;
int data_020d445c;                              // DQV: the shop data table (0-2 shop_data_1-3, else sugoroku)

THUMB status::ShopList::ShopList()
{
}

THUMB status::ShopList::~ShopList()
{
}

THUMB void status::ShopList::initialize()
{
    data_020d445c = 0;
}

// DQV: the first record of a map's shops
THUMB static int getMapIndex(int map)
{
    return map * 64;
}

THUMB int status::ShopList::getDataIndex(int shop)
{
    int index = getMapIndex(g_Stage.unk_dqv_a4);
    switch (shop) {
    case 1:
        index += 1;
        break;
    case 2:
        index += 2;
        break;
    case 3:
        index += 8;
        break;
    case 4:
        index += 14;
        break;
    case 5:
        index += 20;
        break;
    case 6:
        index += 26;
        break;
    case 7:
        index += 32;
        break;
    case 8:
        index += 33;
        break;
    case 9:
        index += 34;
        break;
    case 10:
        index += 40;
        break;
    case 12:
        index += 46;
        break;
    case 11:
        index += 52;
        break;
    case 13:
        index += 58;
        break;
    }
    return index;
}

THUMB int status::ShopList::unkfunc_dqv_02031570(int kind)
{
    int count = 0;
    int dataIndex = getDataIndex(kind);
    int limit;
    switch (kind) {
    case 2:
        limit = 6;
        break;
    case 9:
        limit = 6;
        break;
    case 3:
        limit = 6;
        break;
    case 10:
        limit = 6;
        break;
    case 4:
        limit = 6;
        break;
    case 12:
        limit = 6;
        break;
    case 5:
    case 6:
    case 11:
    case 13:
        limit = 6;
        break;
    }
    switch (data_020d445c) {
    case 0:
        for (int i = 0; i < limit; i++) {
            if (ShopData1Data::get(dataIndex + i)->item != 0) {
                count++;
            }
        }
        break;
    case 1:
        for (int i = 0; i < limit; i++) {
            if (ShopData2Data::get(dataIndex + i)->item != 0) {
                count++;
            }
        }
        break;
    case 2:
        for (int i = 0; i < limit; i++) {
            if (ShopData3Data::get(dataIndex + i)->item != 0) {
                count++;
            }
        }
        break;
    default:
        for (int i = 0; i < limit; i++) {
            if (ShopDataSugorokuData::get(dataIndex + i)->item != 0) {
                count++;
            }
        }
        break;
    }
    return count;
}

THUMB int status::ShopList::unkfunc_dqv_020316cc(int kind, int index)
{
    int dataIndex = getDataIndex(kind);
    switch (data_020d445c) {
    case 0:
        return ShopData1Data::get(dataIndex + index)->item;
    case 1:
        return ShopData2Data::get(dataIndex + index)->item;
    case 2:
        return ShopData3Data::get(dataIndex + index)->item;
    }
    return ShopDataSugorokuData::get(dataIndex + index)->item;
}

THUMB int status::ShopList::getHotelPrice(int second)
{
    int dataIndex;
    if (second == 0) {
        dataIndex = getDataIndex(0);
    } else {
        dataIndex = getDataIndex(7);
    }
    switch (data_020d445c) {
    case 0:
        return ShopData1Data::get(dataIndex)->price;
    case 1:
        return ShopData2Data::get(dataIndex)->price;
    case 2:
        return ShopData3Data::get(dataIndex)->price;
    }
    return ShopDataSugorokuData::get(dataIndex)->price;
}

THUMB status::ShopList::ChurchType status::ShopList::getChurchType(int first)
{
    int dataIndex;
    if (first == 0) {
        dataIndex = getDataIndex(1);
    } else {
        dataIndex = getDataIndex(8);
    }
    int type;
    switch (data_020d445c) {
    case 0:
        type = ShopData1Data::get(dataIndex)->price;
        break;
    case 1:
        type = ShopData2Data::get(dataIndex)->price;
        break;
    case 2:
        type = ShopData3Data::get(dataIndex)->price;
        break;
    default:
        type = ShopDataSugorokuData::get(dataIndex)->price;
        break;
    }
    switch (type) {
    case NoExist:
        return NoExist;
    case Exist:
        return Exist;
    case NoPray:
        return NoPray;
    }
    return Exist;
}
