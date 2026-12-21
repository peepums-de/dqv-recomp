// Dragon Quest V: someone in town asks for a specialty (overlay 19, DQV's own; the names are ours)
#include "ov019/DqvSpecialtyRequestMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "main/fld/Coll.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" void addPartyMemberItem(int member, int item);    // DQV: gives the member an item
extern "C" void addSackItems(int item, int count);     // DQV: puts an item in the bag
extern "C" void throwSackItem(int item);        // DQV: takes one from the bag

THUMB void DqvSpecialtyRequestMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    data_020c3d30.reset();
    message_ = 0;
    again_ = 0;
    int poly = TownPlayerManager::getSingleton()->player_.walkAction_.searchPoly_;
    int obj = coll_GetObjId(TownStageManager::getSingleton()->stage_.m_fld.m_coll, poly);
    town_ = data_020f0ed8.unkfunc_dqv_020425f0(TownStageManager::getSingleton()->stage_.m_fld.GetMapObjUid(obj));
    item_ = data_020f2490.getEntry(town_)->unk_04;
}

THUMB void DqvSpecialtyRequestMenu::menuUpdate()
{
    setPartyMode(1);
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    if (again_ == 1) {
        g_TownMenuMessage.restartMessage();
        g_TownMenuMessage.addMessage(message_);
        again_ = 0;
        message_ = 0;
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            if (message_ != 0) {
                data_020c3d30.unkfunc_dqv_02030944(13, 0);
                again_ = 1;
                return;
            }
            g_TownMenuMessage.close();
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        }
        return;
    }
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, data_020ef2f0.unk_40.unk_10);
    TextAPI::setMACRO0(0x12, 0x50000000, data_020ef2f0.unk_40.unk_10);
    TextAPI::setMACRO0(10, 0x40000000, item_);
    int item = item_;
    if (item == 0) {
        TextAPI::setMACRO0(10, 0x40000000, wanted_);
        switch (wanted_) {
        case 0xc8:
            g_TownMenuMessage.addMessage(0xc4169, 0xc4169 + 0xe5);
            break;
        case 0xd6:
            g_TownMenuMessage.addMessage(0xc4169, 0xc416a);
            break;
        case 0xfb:
            g_TownMenuMessage.addMessage(0xc41e2, 0xc41e3);
            break;
        }
    } else {
        DqvUnk020f2490::Entry* entry = &data_020f2490.entry_[town_];
        if (wanted_ == 0xfb && item == 0xdb) {
            entry->unkfunc_dqv_02042098(0xdc);
            g_TownMenuMessage.addMessage(0xc544c);
            message_ = 0xc544d;
            data_020d432c.set(0x2c5);
        } else if (wanted_ == 0xc8 && item == 0xf0) {
            entry->unkfunc_dqv_02042098(0xf1);
            data_020d4274.dayCounter_[7] = 1;
            g_TownMenuMessage.addMessage(0xc546e);
            message_ = 0xc546f;
            data_020d432c.set(0x2c7);
        } else if (wanted_ == 0xc8 && item == 0xf1) {
            g_TownMenuMessage.addMessage(0xc5471);
            if (data_020d4274.isEndDayCounter(7) == 1) {
                g_TownMenuMessage.addMessage(0xc5472, 0xc5473, 0xc5474);
                int count = getPartyMemberCount(0);
                int given = 0;
                for (int i = 0; i < count; i++) {
                    int talker = data_020ef2f0.unk_40.unk_10;
                    int chara = getPartyMemberIndex(i);
                    if (chara == talker && getPartyMemberItemCount(i) != 12) {
                        addPartyMemberItem(i, 0xa5);
                        given = 1;
                        break;
                    }
                }
                if (given == 0) {
                    addSackItems(0xa5, 1);
                    TextAPI::setMACRO0(12, 0x50000000, data_020ef2f0.unk_40.unk_10);
                    TextAPI::setMACRO0(10, 0x40000000, 0xa5);
                    g_TownMenuMessage.addMessage(0xc3cb0);
                }
                data_020d4274.dayCounter_[7] = 1;
            }
        } else if (wanted_ == 0xd6 && item == 0xdf) {
            entry->unkfunc_dqv_02042098(0xe0);
            if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
                throwSackItem(0xd6);
            } else {
                int member = TownMenuPlayerControl::getSingleton()->member_;
                int count = getPartyMemberItemCount(member);
                for (int i = 0; count != 0; i++) {
                    if (getPartyMemberItem(member, i) == 0xd6) {
                        throwPartyMemberItem(member, i);
                        break;
                    }
                }
            }
            g_TownMenuMessage.addMessage(0xc547b);
            message_ = 0xc547c;
            data_020d432c.set(0x2c6);
        } else if (wanted_ == 0xfb) {
            g_TownMenuMessage.addMessageSerial(MeisanhinData::get(findRecord())->message18_);
        } else if (wanted_ == 0xc8) {
            g_TownMenuMessage.addMessageSerial(MeisanhinData::get(findRecord())->message10_);
        } else {
            g_TownMenuMessage.addMessageSerial(MeisanhinData::get(findRecord())->message14_);
        }
    }
    data_020ef2f0.unk_40.unk_10 = 0;
    data_020ef2f0.unk_40.unk_12 = 0;
}

// the town's specialty in the specialty table (-1: none)
THUMB int DqvSpecialtyRequestMenu::findRecord()
{
    int count = MeisanhinData::s_table.count_;
    for (int i = 0; i < count; i++) {
        if (item_ == MeisanhinData::get(i)->item_) {
            return i;
        }
    }
    return -1;
}

ARM void DqvSpecialtyRequestMenu::menuDraw()
{
}

ARM void DqvSpecialtyRequestMenu::menuExecute()
{
}
