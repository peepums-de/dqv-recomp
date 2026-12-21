// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_SHOP/MaterielMenu_SHOP_MANAGER.cpp, changed to DQV's
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/status/FukuroItemInfo.hpp"

extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" void setPartyGold(unsigned int);    // DQV: sets the party's gold
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item

THUMB MaterielMenu_SHOP_MANAGER* MaterielMenu_SHOP_MANAGER::getSingleton()
{
    static MaterielMenu_SHOP_MANAGER shopManager;
    return &shopManager;
}

THUMB void MaterielMenu_SHOP_MANAGER::allClear()
{
    for (int i = 0; i < 6; i++) {
        item_[i] = 0;
        itemPrice_[i] = 0;
        itemQuantity_[i] = 0;
    }
    shopType_ = 0;
    shopAction_ = 0;
    sellQuantity_ = 0;
}

THUMB void MaterielMenu_SHOP_MANAGER::openShopMenu(int type)
{
    setShopType(type);
    gMaterielMenu_SHOP_ROOT.open();
}

THUMB void MaterielMenu_SHOP_MANAGER::initializeShopItem()
{
    if (shopType_ == 14) {
        // the medal king
        MedalPrizeData::load();
        sellItemCount_ = 6;
        for (int i = 0; i < 6; i++) {
            item_[i] = MedalPrizeData::get(i + 1)->item;
            itemPrice_[i] = MedalPrizeData::get(i + 1)->price;
            itemQuantity_[i] = 1;
        }
        MedalPrizeData::unload();
        return;
    }
    int discount = data_020d4718.unkfunc_dqv_020325f4();
    sellItemCount_ = status::g_Shop.unkfunc_dqv_02031570(getShopKind());
    for (int i = 0; i < sellItemCount_; i++) {
        item_[i] = status::g_Shop.unkfunc_dqv_020316cc(getShopKind(), i);
        if (shopType_ == 6 || shopType_ == 13) {
            itemPrice_[i] = status::UseItem::unkfunc_dqv_02022fcc(item_[i]);
        } else {
            itemPrice_[i] = status::UseItem::unkfunc_dqv_02022b48(item_[i]);
            if (discount == 1) {
                itemPrice_[i] = itemPrice_[i] * 8 / 10;
            }
        }
        itemQuantity_[i] = 1;
    }
    if (data_020d4718.unk_04 == 1 && data_0209d6cc.mapType_ == 10 && shopType_ == 4) {
        itemPrice_[0] = 6;
        itemPrice_[1] = 8;
    }
}

THUMB void MaterielMenu_SHOP_MANAGER::setShopType(int type)
{
    shopType_ = type;
    initializeShopItem();
}

THUMB int MaterielMenu_SHOP_MANAGER::getShopType()
{
    return shopType_;
}

THUMB void MaterielMenu_SHOP_MANAGER::setShopAction(signed char action)
{
    shopAction_ = action;
}

THUMB int MaterielMenu_SHOP_MANAGER::getShopAction()
{
    return shopAction_;
}

THUMB int MaterielMenu_SHOP_MANAGER::getItem(int index)
{
    return item_[index];
}

THUMB int MaterielMenu_SHOP_MANAGER::getItemPrice(int index)
{
    return itemPrice_[index];
}

THUMB int MaterielMenu_SHOP_MANAGER::getItemPriceSum(int index)
{
    return itemPrice_[index] * itemQuantity_[index];
}

THUMB int MaterielMenu_SHOP_MANAGER::getItemQuantity(int index)
{
    return itemQuantity_[index];
}

THUMB int MaterielMenu_SHOP_MANAGER::getSellItemCount()
{
    return sellItemCount_;
}

THUMB int MaterielMenu_SHOP_MANAGER::getMinPrice()
{
    int min = itemPrice_[0];
    for (int i = 0; i < sellItemCount_; i++) {
        if (min > itemPrice_[i]) {
            min = itemPrice_[i];
        }
    }
    return min;
}

THUMB void MaterielMenu_SHOP_MANAGER::setSellQuantity(int quantity)
{
    sellQuantity_ = quantity;
}

THUMB int MaterielMenu_SHOP_MANAGER::getSellQuantity()
{
    return sellQuantity_;
}

// activeChara: a member, or the party's size for the bag
THUMB bool MaterielMenu_SHOP_MANAGER::buyItem(int index, int activeChara)
{
    int count = getPartyMemberCount(0);
    payOut(index);
    if (activeChara == count) {
        addSackItems(item_[index], itemQuantity_[index]);
        return true;
    }
    if (activeChara < count) {
        for (int i = 0; i < itemQuantity_[index]; i++) {
            if (getPartyMemberItemCount(activeChara) == 12) {
                itemQuantity_[index] -= i;
                addSackItems(item_[index], itemQuantity_[index]);
                itemQuantity_[index] = 1;
                return false;
            }
            addPartyMemberItem(activeChara, item_[index]);
        }
        itemQuantity_[index] = 1;
        return true;
    }
    return false;
}

THUMB bool MaterielMenu_SHOP_MANAGER::sellItem(int activeItem, int activeChara, int page)
{
    int count = getPartyMemberCount(0);
    int itemID;
    if (activeChara == count) {
        itemID = getSackItem(activeItem, page);
    } else {
        itemID = getPartyMemberItem(activeChara, activeItem + page * 6);
    }
    int price = status::UseItem::getBuyPrice(itemID);
    if (activeChara == count) {
        if (sellOut(price)) {
            for (int i = 0; i < sellQuantity_; i++) {
                status::FukuroItemInfo::getItemId(activeItem, page);
            }
            return true;
        }
    } else {
        if (sellOut(price)) {
            for (int i = 0; i < sellQuantity_; i++) {
                throwPartyMemberItem(activeChara, activeItem + page * 6);
            }
            return true;
        }
    }
    return false;
}

THUMB void MaterielMenu_SHOP_MANAGER::resetItemQuantity()
{
    for (int i = 0; i < sellItemCount_; i++) {
        itemQuantity_[i] = 1;
    }
}

THUMB void MaterielMenu_SHOP_MANAGER::addItem(int index)
{
    itemQuantity_[index]++;
    if (itemQuantity_[index] > 9) {
        itemQuantity_[index] = 1;
    }
}

THUMB void MaterielMenu_SHOP_MANAGER::subItem(int index)
{
    itemQuantity_[index]--;
    if (itemQuantity_[index] < 1) {
        itemQuantity_[index] = 9;
    }
}

THUMB void MaterielMenu_SHOP_MANAGER::setItemQuantity(int index, int quantity)
{
    itemQuantity_[index] = quantity;
}

// something the shop would buy (DQV: not counting what cannot be sold)
THUMB bool MaterielMenu_SHOP_MANAGER::sellOK()
{
    if (getPartyGold() == 999999) {
        return false;
    }
    int unsellable = 0;
    for (int i = 0; i < getPartyMemberCount(0); i++) {
        int count = getPartyMemberItemCount(i);
        if (count != 0) {
            for (int j = 0; j < count; j++) {
                if (status::UseItem::getSellType(getPartyMemberItem(i, j)) == 1) {
                    unsellable++;
                }
            }
            if (count != unsellable) {
                return true;
            }
        }
    }
    int count = getSackItemCount();
    if (count != 0) {
        for (int j = 0; j < count; j++) {
            if (status::UseItem::getSellType(getSackItem(j, 0)) == 1) {
                unsellable++;
            }
        }
        if (count != unsellable) {
            return true;
        }
    }
    return false;
}

THUMB int MaterielMenu_SHOP_MANAGER::getShopKind()
{
    int kind = 0;
    switch (shopType_) {
    case 2:
        kind = 2;
        break;
    case 3:
        kind = 3;
        break;
    case 5:
        kind = 5;
        break;
    case 4:
        kind = 4;
        break;
    case 6:
        kind = 6;
        break;
    case 9:
        kind = 9;
        break;
    case 10:
        kind = 10;
        break;
    case 12:
        kind = 11;
        break;
    case 11:
        kind = 12;
        break;
    case 13:
        kind = 13;
        break;
    case 33:
        kind = 5;
        break;
    }
    return kind;
}

THUMB void MaterielMenu_SHOP_MANAGER::payOut(int index)
{
    int gold = getPartyGold() - itemPrice_[index] * itemQuantity_[index];
    if (gold < 0) {
        gold = 0;
    }
    setPartyGold(gold);
}

THUMB bool MaterielMenu_SHOP_MANAGER::sellOut(int price)
{
    unsigned int gold = getPartyGold();
    gold += price * sellQuantity_;
    if (gold > 999999) {
        return false;
    }
    setPartyGold(gold);
    return true;
}
