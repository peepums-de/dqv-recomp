// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_MESSAGE_MANAGER.cpp, changed to DQV's
// (the messages come from ShopMessageData, one record for all kinds of shop)
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/data/LevelData.hpp"

THUMB MaterielMenu_SHOP_MESSAGE_MANAGER* MaterielMenu_SHOP_MESSAGE_MANAGER::getSingleton()
{
    static MaterielMenu_SHOP_MESSAGE_MANAGER shopMessage;
    return &shopMessage;
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::idle()
{
    switch (MaterielMenu_SHOP_MANAGER::getSingleton()->getShopType()) {
    case 2:
    case 3:
    case 4:
        shopType_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getShopType();
        break;
    case 9:
        shopType_ = 2;
        break;
    case 10:
        shopType_ = 3;
        break;
    case 11:
        shopType_ = 4;
        break;
    default:
        shopType_ = 33;
        break;
    }
    return getMessage(1);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::buy()
{
    return getMessage(2);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sell()
{
    return getMessage(22);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::yameru()
{
    return getMessage(37);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::cancel()
{
    return getMessage(36);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::noMoney(int* mes)
{
    mes[0] = getMessage(3);
    mes[1] = getMessage(36);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::buyItem(int plural, int battleUse, int* mes)
{
    int buyOne = getMessage(4);
    int buyMore = getMessage(5);
    int battle = getMessage(6);
    int thanks = getMessage(7);
    if (plural && battleUse) {
        mes[0] = buyMore;
        mes[1] = battle;
        mes[2] = thanks;
    } else if (battleUse) {
        mes[0] = buyOne;
        mes[1] = battle;
        mes[2] = thanks;
    } else if (plural) {
        mes[0] = buyMore;
        mes[1] = thanks;
    } else {
        mes[0] = buyOne;
        mes[1] = thanks;
    }
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::haveItemMax()
{
    return getMessage(9);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::buyToSack(bool haveMoney, int* mes)
{
    mes[0] = getMessage(8);
    if (haveMoney) {
        mes[1] = getMessage(21);
    } else {
        mes[1] = getMessage(36);
    }
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::getItem(int isBasha, int isDeath)
{
    if (isBasha) {
        return getMessage(19);
    }
    if (isDeath) {
        return getMessage(18);
    }
    return getMessage(17);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::checkMoney(int overItem, int haveNoMoney, int* mes)
{
    int count = 1;
    int over = getMessage(20);
    int other = getMessage(21);
    int cancel = getMessage(36);
    if (overItem && haveNoMoney) {
        mes[0] = over;
        mes[1] = cancel;
        count = 2;
    } else if (overItem) {
        mes[0] = over;
        mes[1] = other;
        count = 2;
    } else if (haveNoMoney) {
        mes[0] = cancel;
    } else {
        mes[0] = other;
    }
    return count;
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::haveOther()
{
    return getMessage(12);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::haveWhose()
{
    return getMessage(7);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::haveSomething()
{
    return getMessage(11);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sortEnd()
{
    return getMessage(10);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::checkEquip(int equip)
{
    if (equip) {
        return getMessage(13);
    }
    return getMessage(16);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::equipCurseItem(int* mes)
{
    mes[0] = getMessage(14);
    mes[1] = getMessage(15);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::equipItem()
{
    return getMessage(38);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::haveNoItem(bool fukuro, int* mes)
{
    if (fukuro) {
        mes[0] = getMessage(24);
    } else {
        mes[0] = getMessage(23);
    }
    mes[1] = getMessage(36);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sellOK()
{
    return getMessage(28);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sellHowMany()
{
    return getMessage(29);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sellPluralSellOK()
{
    return getMessage(30);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::sellNG(bool sellYet, int* mes)
{
    mes[0] = getMessage(25);
    mes[1] = getMessage(26);
    if (sellYet) {
        mes[2] = getMessage(36);
    } else {
        mes[2] = getMessage(35);
    }
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::sellDifficult()
{
    return getMessage(27);
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::celectNo(bool sellYet, int* mes)
{
    mes[0] = getMessage(31);
    if (sellYet) {
        mes[1] = getMessage(36);
    } else {
        mes[1] = getMessage(35);
    }
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::sellCurse(bool sellYet, int* mes)
{
    mes[0] = getMessage(34);
    if (sellYet) {
        mes[1] = getMessage(36);
    } else {
        mes[1] = getMessage(35);
    }
}

THUMB void MaterielMenu_SHOP_MESSAGE_MANAGER::sellEnd(int* mes)
{
    mes[0] = getMessage(32);
    mes[1] = getMessage(33);
    mes[2] = getMessage(36);
}

THUMB int MaterielMenu_SHOP_MESSAGE_MANAGER::getMessage(int index)
{
    int message = 0;
    ShopMessageRecord* record = ShopMessageData::get(index);
    switch (shopType_) {
    case 2:
        message = record->shop2;
        break;
    case 3:
        message = record->shop3;
        break;
    case 4:
        message = record->shop4;
        break;
    case 33:
        message = record->shop33;
        break;
    }
    return message;
}
