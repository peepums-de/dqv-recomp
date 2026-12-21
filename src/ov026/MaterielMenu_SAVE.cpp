// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MaterielMenu_SAVE.cpp, changed to DQV's (here in overlay 26)
#include "main/menu/MaterielMenu_SAVE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/profile/SaveLoad.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov026/MaterielMenu_CHURCH.hpp"

namespace MenuTemplate_materiel {
    void MATERIEL_DIARY_SELECT(menu::MenuItem* menuitem);
}
void drawMoneyAndPartyWindows();
void drawJournalSlot(int index, char* name, int chapter, int level, int town, int time, int y, int flag);
void drawMenuFrame(int a, int x, int y, int w, int h);

// where the CLEAR save restarts (as file statics, which gives DQV's .data order)
static float s_overviewZ = 12.0f;
static float s_overviewY = 0.2f;

THUMB void MaterielMenu_SAVE::menuSetup()
{
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.enableSE_ = 1;
    m_focusDiary = 0;
    isSave_ = 0;
    messageCounter_ = 0;
    startSurechigai_ = 0;
    status_ = MENU_IS_SAVE;
    extraWait_ = 0;
    extraWaitCount_ = 0;
}

THUMB void MaterielMenu_SAVE::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_DIARY_SELECT(&menuItem_);
}

THUMB void MaterielMenu_SAVE::menuDraw()
{
    if (status_ != MENU_SELECT || messageCounter_ == 0) {
        if (saveType_ == TYPE_CHURCH) {
            drawMoneyAndPartyWindows();
        }
        return;
    }
    for (int i = 0; i < 3; i++) {
        switch (diary_[i].savetype_) {
        case 4:
            drawJournalSlot(i, diary_[i].name_, 0, 1, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case 2:
            drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case 1:
            drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        case 0:
        case 3:
        default:
            drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, -1, diary_[i].time_, 0x22, diary_[i].name_ != 0);
            break;
        }
    }
    drawMenuFrame(0, 0x10, 0x100, 0x68, 0);
    if (saveType_ == TYPE_CHURCH) {
        drawMoneyAndPartyWindows();
    }
    menuItem_.drawActive();
}

THUMB void MaterielMenu_SAVE::menuUpdate()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
    }
    if (!messageUpdate()) {
        commandUpdate();
    }
}

THUMB bool MaterielMenu_SAVE::messageUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return false;
    }
    int stat = g_TownMenuMessage.stat_;
    switch (status_) {
    case MENU_IS_SAVE:
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            setMode(MENU_READING);
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            firstCancelMessage();
        }
        break;
    case MENU_SELECT:
        if (messageCounter_ == 0) {
            switch (saveType_) {
            case TYPE_CHURCH:
            case TYPE_LASTDUNGEON:
            case TYPE_SURECHIGAI:
                g_TownMenuMessage.setMessageLastCursor(false);
                messageCounter_++;
                redraw_ = 1;
                break;
            case TYPE_CHAPTER:
            case TYPE_CLEAR:
                messageCounter_++;
                redraw_ = 1;
                break;
            }
        } else {
            return false;
        }
        break;
    case MENU_IS_OVERWRITE:
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            setMode(MENU_WRITING);
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            setMode(MENU_SELECT);
        }
        break;
    case MENU_WRITING:
        if (messageCounter_ == 1) {
            return false;
        }
        break;
    case MENU_WRITINGEXEC:
        return false;
    case MENU_WRITINGWAIT:
        return false;
    case MENU_SOUNDWAIT:
        return false;
    case MENU_IS_END:
        if (messageCounter_ == 0) {
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_TownMenuMessage.close();
                switch (saveType_) {
                case TYPE_CHURCH:
                    setTalkMessage(MaterielMenu_CHURCH_ROOT::getMessage(0x27));
                    break;
                case TYPE_CHAPTER:
                case TYPE_LASTDUNGEON:
                case TYPE_CLEAR:
                case TYPE_SURECHIGAI:
                    break;
                }
                setMode(MENU_END);
            }
            if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_TownMenuMessage.close();
                switch (saveType_) {
                case TYPE_CHURCH:
                    if (isSave_ != 0) {
                        setTalkMessage(MaterielMenu_CHURCH_ROOT::getMessage(0xe));
                        setMode(MENU_GAME_END);
                    } else {
                        setTalkYesNoMessage2(MaterielMenu_CHURCH_ROOT::getMessage(0xc), MaterielMenu_CHURCH_ROOT::getMessage(0xd), false);
                        messageCounter_++;
                    }
                    break;
                case TYPE_CHAPTER:
                    setMode(MENU_IS_SAVE);
                    break;
                case TYPE_LASTDUNGEON:
                    break;
                case TYPE_CLEAR:
                    setMode(MENU_IS_SAVE);
                    break;
                case TYPE_SURECHIGAI:
                    setMode(MENU_READING);
                    break;
                }
            }
        } else {
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_TownMenuMessage.close();
                setTalkMessage(MaterielMenu_CHURCH_ROOT::getMessage(0xe));
                setMode(MENU_GAME_END);
            }
            if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_TownMenuMessage.close();
                setMode(MENU_READING);
            }
        }
        break;
    case MENU_GAME_END:
        if (messageCounter_ == 0 && (unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        break;
    case MENU_BLANK:
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return false;
    case MENU_READING:
    case MENU_FAILED:
    case MENU_SUCCESS:
    case MENU_END:
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        break;
    case MENU_SURECHIGAI_START:
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            ui_MsgSndSet(0x31);
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc602);
            setMode(MENU_END);
            MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ = 1;
            startSurechigai_ = 1;
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            ui_MsgSndSet(0x31);
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc631);
            setMode(MENU_END);
            MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ = 0;
            startSurechigai_ = 0;
        }
        break;
    }
    return true;
}

THUMB void MaterielMenu_SAVE::commandUpdate()
{
    waitFrame_++;
    switch (status_) {
    case MENU_IS_SAVE:
        if (messageCounter_ == 0) {
            if (!profile::SaveLoad::isCardOK()) {
                setMode(MENU_BLANK);
                switch (saveType_) {
                case TYPE_CHURCH:
                    setWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(0x28));
                    break;
                case TYPE_CHAPTER:
                case TYPE_CLEAR:
                    setWaitMessage(0xcb9fe);
                    break;
                case TYPE_LASTDUNGEON:
                    break;
                case TYPE_SURECHIGAI:
                    setTalkWaitMessage(0xcb9fe);
                    break;
                }
                return;
            }
            switch (saveType_) {
            case TYPE_CHURCH:
                setTalkYesNoMessage2(MaterielMenu_CHURCH_ROOT::getMessage(3), MaterielMenu_CHURCH_ROOT::getMessage(4), true);
                break;
            case TYPE_CHAPTER:
                setYesNoMessage(0xcb9d3, true);
                break;
            case TYPE_LASTDUNGEON:
                break;
            case TYPE_CLEAR:
                setYesNoMessage(0xcb9e9, true);
                break;
            case TYPE_SURECHIGAI:
                setTalkYesNoMessage2(0xcc5eb, 0xcc5ec, true);
                break;
            }
        }
        break;
    case MENU_READING:
        if (getSaveData()) {
            setMode(MENU_SELECT);
            redraw_ = 1;
            int active = data_020d4678.profileBank_;
            if (active == 3) {
                active = 0;
            }
            menuItem_.active_ = active;
        } else {
            setMode(MENU_BLANK);
            switch (saveType_) {
            case TYPE_CHURCH:
                setWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(0x28));
                break;
            case TYPE_CHAPTER:
                setWaitMessage(0xcb9fe);
                break;
            case TYPE_LASTDUNGEON:
                break;
            case TYPE_CLEAR:
                setWaitMessage(0xcb9fe);
                break;
            case TYPE_SURECHIGAI:
                setTalkWaitMessage(0xcb9fe);
                break;
            }
        }
        break;
    case MENU_BLANK:
        break;
    case MENU_SELECT:
        if (messageCounter_ == 0) {
            switch (saveType_) {
            case TYPE_CHURCH:
                setTalkWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(5));
                break;
            case TYPE_CLEAR:
                setTalkWaitMessage(0xcb9ef);
                break;
            case TYPE_CHAPTER:
                setTalkWaitMessage(0xcb9d9);
                redraw_ = 1;
                break;
            case TYPE_SURECHIGAI:
                setTalkWaitMessage(0xcc5ef);
                break;
            }
        } else {
            if (saveType_ == TYPE_CLEAR || saveType_ == TYPE_CHAPTER) {
                dataSelectUpdate();
            } else if (g_TownMenuMessage.isOpen() && g_TownMenuMessage.isMessageWAITPROG()) {
                dataSelectUpdate();
            }
        }
        break;
    case MENU_IS_OVERWRITE:
        profile::SaveLoad::setCatalogMacro(&catalogview_[menuItem_.active_]);
        switch (saveType_) {
        case TYPE_CHURCH:
            setTalkYesNoMessage(MaterielMenu_CHURCH_ROOT::getMessage(6), true);
            break;
        case TYPE_CHAPTER:
        case TYPE_CLEAR:
            if (catalogview_[menuItem_.active_].unk_50 != 0) {
                setYesNoMessage(0xcb9df, true);
            } else {
                setYesNoMessage(0xcb9dc, true);
            }
            break;
        case TYPE_LASTDUNGEON:
            break;
        case TYPE_SURECHIGAI:
            setTalkYesNoMessage(0xcc5f2, true);
            break;
        }
        break;
    case MENU_WRITING:
        if (!profile::SaveLoad::isCardOK()) {
            setMode(MENU_BLANK);
            switch (saveType_) {
            case TYPE_CHURCH:
                setWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(0x28));
                break;
            case TYPE_CHAPTER:
            case TYPE_CLEAR:
                setWaitMessage(0xcb9fe);
                break;
            case TYPE_LASTDUNGEON:
                break;
            case TYPE_SURECHIGAI:
                setTalkWaitMessage(0xcb9fe);
                break;
            }
            return;
        }
        if (messageCounter_ == 0) {
            waitFrame_ = 999;
            switch (saveType_) {
            case TYPE_CHURCH:
                data_020c3d30.unkfunc_dqv_02030b04(5);
                data_020c3d30.unkfunc_dqv_02030944(2, 0);
                setWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(7));
                waitFrame_ = 0;
                break;
            case TYPE_CHAPTER:
                setWaitMessage(0xcb9e2);
                break;
            case TYPE_LASTDUNGEON:
                data_020c3d30.unkfunc_dqv_02030944(2, 0);
                setWaitMessage(0xcb9f8);
                waitFrame_ = 0;
                break;
            case TYPE_CLEAR:
                setWaitMessage(0xcb9f8);
                break;
            case TYPE_SURECHIGAI:
                setWaitMessage(0xcc5f5);
                if (status::g_Game.language == German) {
                    extraWait_ = 1;
                    extraWaitCount_ = 60;
                }
                break;
            }
            messageCounter_++;
        }
        g_TownMenuMessage.SetNoClose(true);
        setMode(MENU_WRITINGEXEC);
        break;
    case MENU_WRITINGEXEC:
        if (g_TownMenuMessage.isOpen() && g_TownMenuMessage.isMessageWAITPROG()) {
            saveResult_ = 0;
            dss::Fix32Vector3 pos;
            switch (saveType_) {
            case TYPE_CHURCH:
                data_020d4478.unkfunc_dqv_02031f5c(data_0209d6cc.mapNo_);
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_CHURCH);
                break;
            case TYPE_CLEAR:
                data_020d4478.unkfunc_dqv_02031f5c(0x42);
                pos.vx = dss::Fix32(0.0f);
                pos.vy = dss::Fix32(s_overviewY);
                pos.vz = dss::Fix32(s_overviewZ);
                // DQIV's g_Stage.overviewPosition_ and overviewTempPosition_
                *(dss::Fix32Vector3*)&data_020d45f8.unk_34 = pos;
                *(dss::Fix32Vector3*)&data_020d45f8.unk_40 = pos;
                g_Stage.setMapName("cdf1a");
                data_020d4478.unkfunc_dqv_02031ed8(2);
                data_020d45f8.unk_74 = -1;
                data_020d4478.unkfunc_dqv_02032438(0);
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_INTERVAL);
                break;
            case TYPE_SURECHIGAI:
                data_020d4478.unkfunc_dqv_02031f5c(0x27c);
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_CHURCH);
                break;
            case TYPE_CHAPTER:
                data_020d45f8.unk_74 = -1;
                data_020d4478.unkfunc_dqv_02032438(0);
                profile::SaveLoad::savebankAsync(menuItem_.active_, profile::SAVETYPE_INTERVAL);
                break;
            }
            setMode(MENU_WRITINGWAIT);
        }
        break;
    case MENU_WRITINGWAIT:
        if (profile::SaveLoad::savebankAsyncWait()) {
            saveResult_ = profile::SaveLoad::savebankAsyncResult();
            setMode(MENU_SOUNDWAIT);
        }
        break;
    case MENU_SOUNDWAIT:
        if (data_020c3d30.unk_20 != 1) {
            if (extraWait_ != 0) {
                extraWaitCount_--;
                if (extraWaitCount_ <= 0) {
                    extraWait_ = 0;
                }
                break;
            }
            g_TownMenuMessage.SetNoClose(false);
            if (saveResult_ == 1) {
                setMode(MENU_SUCCESS);
                g_TownMenuMessage.clearMessageWAITPROG();
                g_TownMenuMessage.close();
            } else if (saveResult_ == 0) {
                setMode(MENU_FAILED);
                g_TownMenuMessage.clearMessageWAITPROG();
                g_TownMenuMessage.close();
            }
        }
        break;
    case MENU_FAILED:
        g_TownMenuMessage.openMessageForMENU();
        switch (saveType_) {
        case TYPE_CHURCH:
            setWaitMessage(MaterielMenu_CHURCH_ROOT::getMessage(8));
            setMode(MENU_SELECT);
            break;
        case TYPE_CHAPTER:
            setWaitMessage(0xcb9e5);
            setMode(MENU_BLANK);
            break;
        case TYPE_LASTDUNGEON:
            break;
        case TYPE_CLEAR:
            setWaitMessage(0xcb9fb);
            setMode(MENU_BLANK);
            break;
        case TYPE_SURECHIGAI:
            setTalkWaitMessage(0xcb9e5);
            setMode(MENU_BLANK);
            break;
        }
        break;
    case MENU_SUCCESS:
        switch (saveType_) {
        case TYPE_CHURCH:
            setTalkYesNoMessage(MaterielMenu_CHURCH_ROOT::getMessage(9), true);
            setMode(MENU_IS_END);
            isSave_ = 1;
            break;
        case TYPE_CHAPTER:
            setMode(MENU_END);
            break;
        case TYPE_LASTDUNGEON:
            break;
        case TYPE_CLEAR:
            setMode(MENU_END);
            break;
        case TYPE_SURECHIGAI:
            g_TownMenuMessage.close();
            ui_MsgSndSet(0x31);
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc5fb);
            g_TownMenuMessage.setYesNo();
            setMode(MENU_SURECHIGAI_START);
            break;
        }
        break;
    case MENU_GAME_END:
        if (messageCounter_ == 0) {
            g_SpriteFade.state_ = GlobalFade::FADE_NONE;
            g_SpriteFade.count_ = 0;
            g_SpriteFade.frames_ = 120;
            g_SpriteFade.sprite_[0].setColor(0, 0, 0);
            g_SpriteFade.sprite_[1].setColor(0, 0, 0);
            g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
            messageCounter_++;
            data_020ef2f0.unk_18 = 13;
            SoundManager::stopBgm(120);
            cmn::GameManager::getSingleton();
            cmn::PlayerManager::setLock(1);
            cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(0);
            close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        } else if (messageCounter_ == 1) {
            if (g_SpriteFade.count_ == g_SpriteFade.frames_) {
                ui_MsgSndSet(0x30);
                setMessage(MaterielMenu_CHURCH_ROOT::getMessage(0xf));
                messageCounter_++;
            }
        }
        break;
    case MENU_END:
        close();
        switch (saveType_) {
        case TYPE_CHAPTER:
            if (g_TownMenuMessage.isOpen()) {
                g_TownMenuMessage.close();
            }
            break;
        case TYPE_SURECHIGAI:
            if (startSurechigai_ == 0) {
                data_020ef2f0.unk_18 = 11;
            }
            break;
        case TYPE_CHURCH:
        case TYPE_LASTDUNGEON:
        case TYPE_CLEAR:
            break;
        }
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB bool MaterielMenu_SAVE::getSaveData()
{
    if (!profile::SaveLoad::isCardOK()) {
        return false;
    }
    catalogview_ = profile::SaveLoad::getCatalogView();
    profile::CatalogView* view = catalogview_;
    DiaryInfo* diary = diary_;
    for (int i = 0; i < 3; i++, view++, diary++) {
        if (view->useFlag_ != 0) {
            diary->name_ = view->name_;
            diary->chapter_ = view->unk_50;
            diary->level_ = view->level_;
            diary->town_ = view->town_;
            diary->time_ = view->time_;
            diary->savetype_ = view->savetype_;
        } else {
            diary->name_ = 0;
            diary->chapter_ = 0;
            diary->level_ = 0;
            diary->town_ = 0;
            diary->time_ = 0;
            diary->savetype_ = 0;
        }
    }
    return true;
}

THUMB void MaterielMenu_SAVE::setMode(SAVEMENU_MODE mode)
{
    status_ = mode;
    messageCounter_ = 0;
}

THUMB void MaterielMenu_SAVE::dataSelectUpdate()
{
    menuItem_.execInput();
    switch (menuItem_.result_) {
    case 2:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (diary_[m_focusDiary].name_ == 0) {
            setMode(MENU_WRITING);
        } else {
            setMode(MENU_IS_OVERWRITE);
        }
        if (g_TownMenuMessage.isOpen()) {
            g_TownMenuMessage.close();
        }
        redraw_ = 1;
        break;
    case 3:
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        if (g_TownMenuMessage.isOpen()) {
            g_TownMenuMessage.close();
        }
        firstCancelMessage();
        redraw_ = 1;
        break;
    case 5:
        menuItem_.active_ = 2;
        break;
    case 6:
        menuItem_.active_ = 0;
        break;
    }
    m_focusDiary = menuItem_.active_;
}

THUMB void MaterielMenu_SAVE::setMessage(int messageID)
{
    if (saveType_ == TYPE_CHURCH) {
        messageID += sexType_;
    }
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(messageID);
}

THUMB void MaterielMenu_SAVE::setWaitMessage(int messageID)
{
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessageNOWAIT(messageID);
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void MaterielMenu_SAVE::setYesNoMessage(int messageID, bool yes)
{
    g_TownMenuMessage.openMessageForMENU();
    g_TownMenuMessage.addMessage(messageID);
    g_TownMenuMessage.setYesNo(yes ? 0 : 1);
}

THUMB void MaterielMenu_SAVE::setTalkMessage(int messageID)
{
    if (saveType_ == TYPE_CHURCH) {
        MaterielMenu_CHURCH_ROOT::setVoice();
    }
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(messageID);
}

THUMB void MaterielMenu_SAVE::setTalkWaitMessage(int messageID)
{
    if (saveType_ == TYPE_CHURCH) {
        MaterielMenu_CHURCH_ROOT::setVoice();
    }
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(messageID);
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void MaterielMenu_SAVE::setTalkYesNoMessage(int messageID, bool yes)
{
    if (saveType_ == TYPE_CHURCH) {
        MaterielMenu_CHURCH_ROOT::setVoice();
    }
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(messageID);
    g_TownMenuMessage.setYesNo(yes ? 0 : 1);
}

THUMB void MaterielMenu_SAVE::setTalkYesNoMessage2(int messageID1, int messageID2, bool yes)
{
    if (saveType_ == TYPE_CHURCH) {
        MaterielMenu_CHURCH_ROOT::setVoice();
    }
    int cursor = yes ? 0 : 1;
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(messageID1, messageID2);
    g_TownMenuMessage.setYesNo(cursor);
}

THUMB void MaterielMenu_SAVE::firstCancelMessage()
{
    switch (saveType_) {
    case TYPE_CHURCH:
        setTalkYesNoMessage2(MaterielMenu_CHURCH_ROOT::getMessage(10), MaterielMenu_CHURCH_ROOT::getMessage(11), true);
        setMode(MENU_IS_END);
        break;
    case TYPE_CHAPTER:
        setYesNoMessage(0xcb9d6, false);
        setMode(MENU_IS_END);
        break;
    case TYPE_LASTDUNGEON:
        break;
    case TYPE_CLEAR:
        setYesNoMessage(0xcb9ec, false);
        setMode(MENU_IS_END);
        break;
    case TYPE_SURECHIGAI:
        setTalkYesNoMessage2(0xcc5fe, 0xcc5ff, false);
        setMode(MENU_IS_END);
        break;
    }
}
