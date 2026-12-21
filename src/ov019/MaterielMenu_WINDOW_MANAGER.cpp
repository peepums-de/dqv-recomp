// Dragon Quest V: from DQIV-DECOMP's src/ov016/MaterielMenu_WINDOW_MANAGER/MaterielMenu_WINDOW_MANAGER.cpp, changed to DQV's
// DQV: 45 window types (the numbers are DQV's own: 0, 7, 0x1E, 0x20 the
// inn, 1, 8 the church, 2-5, 9-0xC and 0x21 the shops, 6, 0xD the gift
// exchange, 0xE the medal king, 0xF the bank, 0x10 the coin saleroom, 0x11
// the save, 0x12-0x14 the envoys, 0x15 the Jisan, 0x16 Luida's, 0x17 the
// lottery, 0x18-0x19 and 0x29 the specialties, 0x24-0x26 the slime race,
// 0x27-0x28 tag mode, ...). Each loads its message table with its overlay;
// the talker is g_cmnPartyInfo.unk_c0[0], his voice kept in data_020ef2f0.
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"
#include "main/menu/MaterielMenu_SAVE.hpp"
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov019/DqvMemberNameMenu.hpp"
#include "ov019/DqvMoneyMenu.hpp"
#include "ov023/MaterielMenu_INN_ROOT/MaterielMenu_INN_ROOT.hpp"
#include "ov025/DqvSurechigaiMenu.hpp"
#include "ov026/MaterielMenu_CHURCH.hpp"
#include "ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT.hpp"
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "ov029/MaterielMenu_COINSALEROOM/MaterielMenu_COINSALEROOM.hpp"
#include "ov030/MaterielMenu_BANK/MaterielMenu_BANK.hpp"
#include "ov031/DqvHukubikiMenu.hpp"
#include "ov032/DqvJisanMenu.hpp"
#include "ov033/DqvLuidaMenu.hpp"
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "ov035/DqvMeisanhinMenu.hpp"
#include "ov028/DqvSugorokuMenu.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerBetcoin.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerHiandlow.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerSelectcard.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerChangecard.hpp"

// DQV: menus of the other overlays not decompiled yet (by their vtables)
extern menu::MenuBase data_ov019_02183dfc;      // DqvSlimeRaceMenu (ov034)
extern menu::MenuBase data_ov019_02183e94;      // DqvMedalKingMenu (ov028)
extern menu::MenuBase data_ov019_0218402c;      // DqvTagModeResultMenu (ov024)
extern menu::MenuBase data_ov019_0218410c;      // the menu shown after tag mode's results (ov024)
extern menu::MenuBase data_ov019_021847ac;      // MaterielMenu_BANK_ROOT (ov030)
extern menu::MenuBase data_ov019_02184e74;      // DqvMeisanhinMenu (ov035)
extern menu::MenuBase data_ov019_02185604;      // DqvEnvoyGreetingMenu (ov025)
extern menu::MenuBase data_ov019_02185ae8;      // DqvJisanSwapMenu (ov032)
extern menu::MenuBase data_ov019_02185e48;      // MaterielMenu_FIGHT_STADIUM
extern MaterielMenu_INN_ROOT data_ov019_02184000;
extern MaterielMenu_SAVE data_ov019_02185c48;
extern DqvMemberNameMenu data_ov019_02183e74;
extern DqvMoneyMenu data_ov019_02183ed4;

// DQV: what the window manager sets in them before they open
struct DqvTownMenu_02184f08 : menu::MenuBase {  // (vtable 0x0218B540)
    short unk_1c;                               // 0x1C  the window manager's changeTaishi_
};
extern DqvTownMenu_02184f08 data_ov019_02184f08;

THUMB MaterielMenu_WINDOW_MANAGER* MaterielMenu_WINDOW_MANAGER::getSingleton()
{
    static MaterielMenu_WINDOW_MANAGER windowManager;
    return &windowManager;
}

THUMB void MaterielMenu_WINDOW_MANAGER::openMaterielWindow(int menuType)
{
    menuType_ = (MATERIEL_MENU_WINDOW)menuType;
    int chara = g_cmnPartyInfo.unk_c0[0];
    switch (menuType) {
    case 0:
    case 7:
    case 0x1e:
    case 0x20: {
        int innType = 0;
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        int sound = cmn::TalkSoundManager::MESSAGESOUND_MIDDLE;
        if (menuType == 0x20) {
            ui_MsgSndSet(sound);
        } else {
            if (data_020ef2f0.unk_0c == cmn::TalkSoundManager::MESSAGESOUND_NONE) {
                sound = cmn::g_talkSound.getCharacterVoice(chara);
                data_020ef2f0.unk_0c = sound;
            }
            ui_MsgSndSet(sound);
        }
        loadMaterielMenuOverlay(1);
        InnMessageData::load();
        if (menuType == 0x20) {
            innType = 2;
        } else if (TownCharacterManager::getSingleton()->getCharaIndex(chara) == 0xf) {
            innType = 1;
        }
        data_ov019_02184000.unk_1c = innType;
        data_ov019_02184000.open();
        break;
    }
    case 1:
    case 8:
        loadMaterielMenuOverlay(2);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        ChurchMessageData::load();
        data_ov019_02185f50.open();
        break;
    case 0x1d:
        loadMaterielMenuOverlay(2);
        ChurchMessageData::load();
        data_ov019_0218605c.open();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x21:
        loadMaterielMenuOverlay(3);
        ShopMessageData::load();
        if (menuType == 0x21) {
            ui_MsgSndSet(cmn::TalkSoundManager::MESSAGESOUND_MIDDLE);
            unkfunc_dqv_0214baa8()->unk_1464 = 1;
        } else {
            ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        }
        MaterielMenu_SHOP_MANAGER::getSingleton()->allClear();
        MaterielMenu_SHOP_MANAGER::getSingleton()->openShopMenu(menuType);
        break;
    case 6:
    case 0xd:
        loadMaterielMenuOverlay(3);
        GiftMessageData::load();
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        MaterielMenu_SHOP_MANAGER::getSingleton()->allClear();
        MaterielMenu_SHOP_MANAGER::getSingleton()->setShopType(menuType);
        gMaterielMenu_CHANGEGIFT_ROOT.open();
        break;
    case 0x10:
        loadMaterielMenuOverlay(4);
        CoinMessageData::load();
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        gMaterielMenu_COINSALEROOM_ROOT.open();
        break;
    case 0x1b:
        gMaterielMenu_SlotEnter.open();
        break;
    case 0x2c:
        data_ov019_02185d44.open();
        break;
    case 0x1c:
        data_ov019_02184de0.open();
        break;
    case 0x1a:
        loadMaterielMenuOverlay(0xf);
        data_ov019_02185e48.open();
        break;
    case 0xf:
        loadMaterielMenuOverlay(5);
        BankMessageData::load();
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        data_ov019_021847ac.open();
        break;
    case 0xe:
        loadMaterielMenuOverlay(3);
        MedalMessageData::load();
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        MaterielMenu_SHOP_MANAGER::getSingleton()->allClear();
        MaterielMenu_SHOP_MANAGER::getSingleton()->setShopType(0xe);
        data_ov019_02183e94.open();
        break;
    case 0x11:
        loadMaterielMenuOverlay(2);
        data_ov019_02185c48.open();
        ChurchMessageData::load();
        if (data_020ef2f0.unk_18 == 1) {
            data_ov019_02185c48.saveType_ = MaterielMenu_SAVE::TYPE_SURECHIGAI;
            data_020ef2f0.unk_18 = 0;
            extraImuruEnd_ = 3;
        } else if (extraImuruEnd_ == 0) {
            data_ov019_02185c48.saveType_ = MaterielMenu_SAVE::TYPE_CHAPTER;
        } else if (extraImuruEnd_ == 1) {
            data_ov019_02185c48.saveType_ = MaterielMenu_SAVE::TYPE_CLEAR;
        } else if (extraImuruEnd_ == 2) {
            data_ov019_02185c48.saveType_ = MaterielMenu_SAVE::TYPE_SURECHIGAI;
        }
        break;
    case 0x12:
        loadMaterielMenuOverlay(6);
        SurechigaiData::load();
        MeisanhinData::load();
        data_ov019_021854d4.open();
        break;
    case 0x13:
        loadMaterielMenuOverlay(6);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        SurechigaiData::load();
        MeisanhinData::load();
        data_ov019_02184d4c.open();
        type_ = 0;
        chapter_ = 0;
        break;
    case 0x14:
        loadMaterielMenuOverlay(6);
        SurechigaiData::load();
        MeisanhinData::load();
        data_ov019_0218616c.kind_ = 1;
        data_ov019_0218616c.open();
        break;
    case 0x15:
        loadMaterielMenuOverlay(8);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        JisanMessageData::load();
        data_ov019_021850c4.command_ = 0;
        data_ov019_021850c4.open();
        break;
    case 0x16:
        loadMaterielMenuOverlay(9);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        LuidaMessageData::load();
        data_ov019_02184f9c.command_ = 0;
        data_ov019_02184f9c.open();
        break;
    case 0x17:
        loadMaterielMenuOverlay(7);
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(chara));
        HukubikiMessageData::load();
        HukubikiPrizeData::load();
        data_ov019_02183fd8.open();
        break;
    case 0x1f:
        loadMaterielMenuOverlay(0xa);
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        data_ov019_021842a8.open();
        break;
    case 0x22:
        loadMaterielMenuOverlay(0xa);
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        data_ov019_02184f08.unk_1c = changeTaishi_;
        data_ov019_02184f08.open();
        break;
    case 0x23:
        data_ov019_02183e74.open();
        if (surechigaiStart_ == 1) {
            data_ov019_02183e74.setMember(0xd);
        } else {
            data_ov019_02183e74.setMember(0xe);
        }
        break;
    case 0x24:
        loadMaterielMenuOverlay(0xb);
        data_ov019_02184088.open();
        break;
    case 0x25:
        loadMaterielMenuOverlay(0xb);
        data_ov019_02183dfc.open();
        break;
    case 0x26:
        loadMaterielMenuOverlay(0xb);
        data_ov019_0218556c.open();
        break;
    case 0x27:
        loadMaterielMenuOverlay(0xd);
        data_ov019_0218410c.open();
        break;
    case 0x28:
        loadMaterielMenuOverlay(0xd);
        data_ov019_0218402c.open();
        break;
    case 0x29:
        loadMaterielMenuOverlay(0xc);
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        data_ov019_02184e74.open();
        break;
    case 0x18:
        loadMaterielMenuOverlay(0xc);
        ui_MsgSndSet(cmn::TalkSoundManager::MESSAGESOUND_HIGH);
        MeisanhinData::load();
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        data_ov019_02184c2c.showInfo_ = 0;
        data_ov019_02184c2c.open();
        break;
    case 0x19:
        loadMaterielMenuOverlay(0xc);
        ui_MsgSndSet(cmn::TalkSoundManager::MESSAGESOUND_HIGH);
        MeisanhinData::load();
        unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
        data_ov019_02184c2c.showInfo_ = 1;
        data_ov019_02184c2c.open();
        break;
    case 0x2a:
        loadMaterielMenuOverlay(6);
        SurechigaiData::load();
        data_ov019_02185604.open();
        break;
    case 0x2b:
        loadMaterielMenuOverlay(8);
        JisanMessageData::load();
        data_ov019_02185ae8.open();
        break;
    }
    endWindow_ = 0;
}

THUMB void MaterielMenu_WINDOW_MANAGER::closeMaterielWindow()
{
    switch (menuType_) {
    case 0:
    case 7:
    case 0x1e:
    case 0x20:
        data_ov019_02184000.close();
        data_ov019_02184000.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        InnMessageData::unload();
        break;
    case 1:
    case 8:
    case 0x1d:
        data_ov019_02185f50.close();
        data_ov019_0218605c.close();
        data_ov019_02185f50.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        ChurchMessageData::unload();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x21:
        gMaterielMenu_SHOP_ROOT.close();
        gMaterielMenu_SHOP_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        ShopMessageData::unload();
        break;
    case 6:
    case 0xd:
        gMaterielMenu_CHANGEGIFT_ROOT.close();
        gMaterielMenu_CHANGEGIFT_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        GiftMessageData::unload();
        break;
    case 0x10:
        gMaterielMenu_COINSALEROOM_ROOT.close();
        gMaterielMenu_COINSALEROOM_BUY.close();
        gMaterielMenu_COINSALEROOM_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        CoinMessageData::unload();
        break;
    case 0x1b:
        gMaterielMenu_SlotEnter.close();
        gMaterielMenu_SlotEnter.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_020d4678.returnBookFlag_ = 1;
        break;
    case 0x2c:
        data_ov019_02185d44.close();
        data_ov019_02185d44.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_0209d6cc.startTown(data_0209d6cc.prevMapNo_);
        data_020d4678.returnBookFlag_ = 1;
        break;
    case 0x1c:
        data_ov019_02184de0.close();
        data_ov019_021863c0.close();
        data_ov019_0218599c.close();
        data_ov019_02184de0.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_021863c0.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_0218599c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_0209d6cc.startTown(data_0209d6cc.prevMapNo_);
        data_020d4678.returnBookFlag_ = 1;
        break;
    case 0xf:
        data_ov019_021847ac.close();
        gMaterielMenu_BANK_DRAW.close();
        gMaterielMenu_BANK_PUTIN.close();
        data_ov019_021847ac.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        BankMessageData::unload();
        break;
    case 0xe:
        data_ov019_02183e94.close();
        data_ov019_02183e94.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        MedalMessageData::unload();
        break;
    case 0x11:
        data_ov019_02185c48.close();
        data_ov019_02185c48.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        ChurchMessageData::unload();
        break;
    case 0x12:
        SurechigaiData::unload();
        MeisanhinData::unload();
        data_ov019_021854d4.close();
        data_ov019_021854d4.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_02185900.close();
        data_ov019_02185900.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_02184d4c.close();
        data_ov019_02184d4c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_0218616c.close();
        data_ov019_0218616c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x13:
        SurechigaiData::unload();
        MeisanhinData::unload();
        data_ov019_021854d4.close();
        data_ov019_021854d4.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_02184d4c.close();
        data_ov019_02184d4c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x14:
        SurechigaiData::unload();
        MeisanhinData::unload();
        data_ov019_0218616c.close();
        data_ov019_0218616c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x15:
        JisanMessageData::unload();
        data_ov019_021850c4.close();
        break;
    case 0x16:
        LuidaMessageData::unload();
        data_ov019_02184f9c.close();
        break;
    case 0x17:
        HukubikiMessageData::unload();
        HukubikiPrizeData::unload();
        data_ov019_02183fd8.close();
        data_ov019_02183fd8.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_02185030.close();
        data_ov019_02185030.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x1f:
        data_ov019_021842a8.close();
        data_ov019_021842a8.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x22:
        data_ov019_02184f08.close();
        data_ov019_02184f08.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x24:
        data_ov019_02184088.close();
        data_ov019_02184088.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x25:
        data_ov019_02183dfc.close();
        data_ov019_02183dfc.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_0209d6cc.startTown(data_0209d6cc.prevMapNo_);
        break;
    case 0x26:
        data_ov019_0218556c.close();
        data_ov019_0218556c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x27:
        data_ov019_0218410c.close();
        data_ov019_0218410c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x28:
        data_ov019_0218402c.close();
        data_ov019_0218402c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x29:
        data_ov019_02184e74.close();
        data_ov019_02184e74.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        gTownMenuItemSelectChara.close();
        gTownMenuItemSelectChara.fromMateriel_ = 1;
        gTownMenuItemSelectChara.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        gTownMenuItemSelectItem.close();
        gTownMenuItemSelectItem.fromMateriel_ = 1;
        gTownMenuItemSelectItem.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        break;
    case 0x18:
    case 0x19:
        data_ov019_02184c2c.close();
        data_ov019_02184c2c.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        data_ov019_02184190.close();
        data_ov019_02184190.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        MeisanhinData::unload();
        break;
    case 0x2a:
        data_ov019_02185604.close();
        data_ov019_02185604.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        SurechigaiData::unload();
        break;
    case 0x2b:
        data_ov019_02185ae8.close();
        data_ov019_02185ae8.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        JisanMessageData::unload();
        break;
    }
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    data_020ef2f0.unk_10 = 0;
    endWindow_ = 1;
    menuType_ = (MATERIEL_MENU_WINDOW)-1;
}

THUMB void MaterielMenu_WINDOW_MANAGER::openMoneyWindow(int hidden)
{
    data_ov019_02183ed4.hidden_ = hidden;
    data_ov019_02183ed4.open();
}
