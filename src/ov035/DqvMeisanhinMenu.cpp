// Dragon Quest V: the specialty goods (overlay 35, DQV's own; the names are ours)
#include "ov035/DqvMeisanhinMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/text/TextAPI.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
int unkfunc_dqv_ov001_0213cdd0();               // the town's music
void drawTownSpecialty(int town);      // draws the town's specialty
void drawCatalogueDetail();              // draws the catalogue's pages
void drawCatalogueGoods(int showInfo);  // draws the catalogue's goods
int isGoodsCollected(int item);       // the goods' "collected" flag
int getGoodsRecord(int index);      // the goods' MeisanhinData record

THUMB void DqvMeisanhinMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(1, 1, 1);
    int zone = data_020d4478.unkfunc_dqv_02031f2c();
    town_ = data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::getSingleton()->searchMapUid_);
    item_ = data_020f2490.getEntry(town_)->unk_04;
    wait_ = -1;
    if (item_ != 0) {
        if (zone == 1) {
            mode_ = 4;
        } else {
            mode_ = 5;
        }
        if (item_ == 0xdf || item_ == 0xe0) {
            SoundManager::restart_ = 1;
            SoundManager::play(0x1e, 5);
            if (mode_ == 4) {
                wait_ = 0;
            }
        }
    } else {
        g_TownMenuMessage.openMessageForMENU();
        if (zone == 1) {
            g_TownMenuMessage.addMessage(0xc54bd);
            mode_ = 6;
        } else {
            g_TownMenuMessage.addMessage(0xc5493);
            g_TownMenuMessage.setYesNo();
            mode_ = 0;
        }
    }
}

THUMB void DqvMeisanhinMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME(&menuItem_);
}

THUMB void DqvMeisanhinMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() == 0) {
        setPartyMode(1);
        drawTownSpecialty(town_);
    }
}

THUMB void DqvMeisanhinMenu::menuUpdate()
{
    setPartyMode(1);
    if (wait_ > -1) {
        if (wait_ < 15) {
            wait_++;
        } else {
            wait_ = -1;
        }
        return;
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    navigator_.setup(1, 1, 1);
    if (MenuUpdate_Assist::menuSelect(menuItem_, navigator_) != 0) {
        if (mode_ == 4) {
            if (item_ == 0xdf || item_ == 0xe0) {
                SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
            }
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            return;
        }
        if (mode_ == 5) {
            TextAPI::setMACRO0(10, 0x40000000, item_);
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xc54b6);
            g_TownMenuMessage.setYesNo();
            mode_ = 2;
        }
    }
}

THUMB void DqvMeisanhinMenu::selectYes()
{
    switch (mode_) {
    case 0:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc5499);
        mode_ = 3;
        break;
    case 1:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc549c);
        mode_ = 3;
        break;
    case 2: {
        int town = data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::getSingleton()->searchMapUid_);
        addSackItems(item_, 1);
        data_020f2490.entry_[town].unkfunc_dqv_02042098(0);
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(10, 0x40000000, item_);
        g_TownMenuMessage.addMessage(0xc54b8);
        if (item_ == 0xdf || item_ == 0xe0) {
            SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
        }
        mode_ = 6;
        break;
    }
    case 3:
        close();
        TownMenuPlayerControl::getSingleton()->initialize();
        gTownMenuItemSelectChara.fromMateriel_ = 1;
        gTownMenuItemSelectChara.open();
        break;
    case 6:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvMeisanhinMenu::selectNo()
{
    switch (mode_) {
    case 1:
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(10, 0x40000000, item_);
        g_TownMenuMessage.addMessage(0xc54b6);
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    case 0:
    case 2:
    case 3:
    case 6:
        if (item_ == 0xdf || item_ == 0xe0) {
            SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
        }
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvMeisanhinPageMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    menuItem_.enableSE_ = 0;
    navigator_.setupBase();
    navigator_.setup(1, 1, 1);
    navigator_.setPageNo(unkfunc_dqv_ov019_0217c5ac()->index_);
}

THUMB void DqvMeisanhinPageMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME(&menuItem_);
}

THUMB void DqvMeisanhinPageMenu::menuDraw()
{
    setPartyMode(1);
    drawCatalogueDetail();
}

THUMB void DqvMeisanhinPageMenu::menuUpdate()
{
    setPartyMode(1);
    navigator_.setup(1, 1, 0x1c);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int index = navigator_.getPageNo();
        unkfunc_dqv_ov019_0217c5ac()->index_ = index;
        if (result == 3) {
            unkfunc_dqv_ov019_0217c5ac()->page_ = 0;
            if (index >= 16) {
                index -= 16;
                unkfunc_dqv_ov019_0217c5ac()->page_ = 1;
            }
            unkfunc_dqv_ov019_0217c5ac()->index_ = index;
            close();
            data_ov019_02184c2c.showInfo_ = 0;
            data_ov019_02184c2c.open();
        }
        redraw_ = 1;
    }
}

THUMB void DqvMeisanhinListMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = unkfunc_dqv_ov019_0217c5ac()->index_;
    navigator_.setupBase();
    navigator_.setup(2, 8, 0x1c);
    navigator_.setPageNo(unkfunc_dqv_ov019_0217c5ac()->page_);
}

THUMB void DqvMeisanhinListMenu::menuExecute()
{
    int count = 0x1c - navigator_.getPageNo() * 16;   // the page's goods
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_SELECT(&menuItem_, menuItem_.active_, dss::clamp<int>(1, count, 0x1c));
}

THUMB void DqvMeisanhinListMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(1);
        drawCatalogueGoods(showInfo_);
        menuItem_.drawActive();
    }
}

THUMB void DqvMeisanhinListMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return;
    }
    navigator_.setup(2, 8, 0x1c);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int index = navigator_.getIndex(menuItem_.active_);
        unkfunc_dqv_ov019_0217c5ac()->index_ = index;
        int page = navigator_.getPageNo();
        unkfunc_dqv_ov019_0217c5ac()->page_ = page;
        if (result == 2) {
            if (showInfo_ == 1) {
                showInfo();
            } else {
                close();
                data_ov019_02184190.open();
            }
        }
        if (result == 3) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        }
        redraw_ = 1;
    }
}

// 1 if the goods have been collected
THUMB int DqvMeisanhinListMenu::isCollected(int index)
{
    int flag = 0;
    switch (index) {
    case 0:
        flag = isGoodsCollected(0xdb);
        break;
    case 1:
        flag = isGoodsCollected(0xde);
        break;
    case 2:
        flag = isGoodsCollected(0xe1);
        break;
    case 3:
        flag = isGoodsCollected(0xd7);
        break;
    case 4:
        flag = isGoodsCollected(0xe4);
        break;
    case 5:
        flag = isGoodsCollected(0xe5);
        break;
    case 6:
        flag = isGoodsCollected(0xdf);
        break;
    case 7:
        flag = isGoodsCollected(0xe2);
        break;
    case 8:
        flag = isGoodsCollected(0xf4);
        break;
    case 9:
        flag = isGoodsCollected(0xe6);
        break;
    case 10:
        flag = isGoodsCollected(0xe3);
        break;
    case 11:
        flag = isGoodsCollected(0xea);
        break;
    case 12:
        flag = isGoodsCollected(0xe9);
        break;
    case 13:
        flag = isGoodsCollected(0xeb);
        break;
    case 14:
        flag = isGoodsCollected(0xec);
        break;
    case 15:
        flag = isGoodsCollected(0xf5);
        break;
    case 16:
        flag = isGoodsCollected(0xed);
        break;
    case 17:
        flag = isGoodsCollected(0xee);
        break;
    case 18:
        flag = isGoodsCollected(0xf8);
        break;
    case 19:
        flag = isGoodsCollected(0xf6);
        break;
    case 20:
        flag = isGoodsCollected(0xef);
        break;
    case 21:
        flag = isGoodsCollected(0xd6);
        break;
    case 22:
        flag = isGoodsCollected(0xdd);
        break;
    case 23:
        flag = isGoodsCollected(0xf2);
        break;
    case 24:
        flag = isGoodsCollected(0xf0);
        break;
    case 25:
        flag = isGoodsCollected(0xf3);
        break;
    case 26:
        flag = isGoodsCollected(0xf7);
        break;
    case 27:
        flag = isGoodsCollected(0xfa);
        break;
    }
    return data_020d432c.check(flag);
}

THUMB void DqvMeisanhinListMenu::showInfo()
{
    int index = navigator_.getIndex(menuItem_.active_);
    int record = getGoodsRecord(index);
    int message;
    if (isCollected(index) == 1) {
        message = MeisanhinData::get(record)->collectedMessage_;
    } else {
        message = MeisanhinData::get(record)->message_;
    }
    g_TownMenuMessage.openMessageForTALK();
    MenuAPI::addMessageSerial(message);
    g_TownMenuMessage.addMessage(0x3663);
}
