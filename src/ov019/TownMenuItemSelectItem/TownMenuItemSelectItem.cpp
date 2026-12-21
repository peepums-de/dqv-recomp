// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.cpp, changed to DQV's
// DQV: one list and navigator for the member or the bag, no cancel button;
// the bag's cursor is kept in data_020ef2f0.unk_40. From the specialty desk
// (fromMateriel_) the item chosen may become the town's specialty: only the
// specialties are taken, after a yes/no; a voice line may follow.
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectCommand.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" void throwSackItem(int item);        // DQV: takes one from the bag

THUMB void TownMenuItemSelectItem::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->index_;
    int member = TownMenuPlayerControl::getSingleton()->member_;
    fukuro_ = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    navigator_.setupBase();
    if (fukuro_ == 1) {
        navigator_.setup(2, 3, getSackItemCount());
    } else {
        navigator_.setup(2, 3, getPartyMemberItemCount(member));
    }
    navigator_.setPageNo(TownMenuPlayerControl::getSingleton()->activeItemPage_);
    mode_ = 0;
    itemID_ = 0;
    specialty_ = 0;
    message_ = 0;
    if (fromMateriel_ == 1) {
        specialty_ = data_020f2490.getEntry(data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::getSingleton()->searchMapUid_))->unk_04;
    }
    data_020c3d30.reset();
}

THUMB void TownMenuItemSelectItem::menuExecute()
{
    setPartyMode(1);
    MenuTemplate_Common::COMMON_ITEM_ICON32_2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void TownMenuItemSelectItem::menuDraw()
{
    if (g_TownMenuMessage.isOpen() == 1 || message_ != 0) {
        return;
    }
    setPartyMode(1);
    drawItemSelectScreen(0, navigator_.getPageNo());
    menuItem_.drawActive();
}

THUMB void TownMenuItemSelectItem::menuUpdate()
{
    setPartyMode(1);
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    if (message_ != 0) {
        cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)0x32);
        cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)0x30);
        cmn::g_talkSound.setMessageSound(2, -1);
        g_TownMenuMessage.openMessageForTALK();
        MenuAPI::addMessageSerial(message_);
        message_ = 0;
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            messageOk();
            return;
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            messageCancel();
            return;
        }
    } else {
        if (fukuro_ == 1) {
            navigator_.setup(2, 3, getSackItemCount());
        } else {
            navigator_.setup(2, 3, getPartyMemberItemCount(TownMenuPlayerControl::getSingleton()->member_));
        }
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        TownMenuPlayerControl::getSingleton()->setActiveItem((unsigned char)menuItem_.active_);
        TownMenuPlayerControl::getSingleton()->setActiveItemPage(navigator_.getPageNo());
        if (fukuro_ == 1) {
            if (fromMateriel_ == 1) {
                data_020ef2f0.unk_40.unk_1a = menuItem_.active_;
                data_020ef2f0.unk_40.unk_1b = navigator_.getPageNo();
            } else {
                data_020ef2f0.unk_40.unk_18 = menuItem_.active_;
                data_020ef2f0.unk_40.unk_19 = navigator_.getPageNo();
            }
        }
        if (result == 3) {
            if (fukuro_ == 0) {
                TownMenuPlayerControl::getSingleton()->index_ = 0;
                TownMenuPlayerControl::getSingleton()->activeItemPage_ = 0;
            }
            close();
            gTownMenuItemSelectChara.fromMateriel_ = fromMateriel_;
            gTownMenuItemSelectChara.open();
        }
        if (result == 2) {
            if (fromMateriel_ == 1) {
                int index = navigator_.getIndex(menuItem_.active_);
                if (fukuro_ == 1) {
                    itemID_ = getSackItem(index, 0);
                } else {
                    itemID_ = getPartyMemberItem(TownMenuPlayerControl::getSingleton()->member_, index);
                }
                if (status::UseItem::unkfunc_dqv_02022960(itemID_) != ITEM_DEBUG) {
                    TextAPI::setMACRO0(10, 0x40000000, itemID_);
                    g_TownMenuMessage.openMessageForMENU();
                    g_TownMenuMessage.addMessage(status::UseItem::unkfunc_dqv_02022fe0(itemID_));
                    mode_ = 2;
                } else {
                    g_TownMenuMessage.openMessageForMENU();
                    TextAPI::setMACRO0(10, 0x40000000, itemID_);
                    g_TownMenuMessage.addMessage(0xc54a5);
                    g_TownMenuMessage.setYesNo();
                    mode_ = 1;
                }
            } else {
                close();
                gTownMenuItemSelectCommand.open();
            }
        }
        redraw_ = 1;
    }
}

THUMB void TownMenuItemSelectItem::giveSpecialty()
{
    int index = navigator_.getIndex(menuItem_.active_);
    DqvUnk020f2490::Entry* entry = data_020f2490.getEntry(data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::getSingleton()->searchMapUid_));
    int place;
    switch (entry->unk_00) {
    case 0x276:
        place = 1;
        break;
    case 0x279:
        place = 2;
        break;
    case 0x27a:
        place = 3;
        break;
    default:
        place = 0;
        break;
    }
    if (fukuro_ == 1) {
        entry->unkfunc_dqv_02042098(itemID_);
        throwSackItem(itemID_);
        TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
    } else {
        int member = TownMenuPlayerControl::getSingleton()->member_;
        entry->unkfunc_dqv_02042098(itemID_);
        throwPartyMemberItem(member, index);
        TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
    }
    if (itemID_ == 0xf4) {
        int diff = entry->getUnk2b() - place;
        if (diff == -3) {
            message_ = 0x3885;
        }
        if (diff == -2) {
            message_ = 0x3882;
        }
        if (diff == -1) {
            message_ = 0x387f;
        }
    }
    if (message_ != 0) {
        data_020c3d30.unkfunc_dqv_02030944(1, 0);
    } else {
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        g_TownMenuMessage.addMessage(0xc54ab);
        if (itemID_ == 0xf1) {
            data_020d4274.dayCounter_[7] = 1;
        }
    }
    mode_ = 2;
}

THUMB void TownMenuItemSelectItem::messageOk()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        giveSpecialty();
        break;
    case 2:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void TownMenuItemSelectItem::messageCancel()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc5499);
        mode_ = 0;
        break;
    case 2:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}
