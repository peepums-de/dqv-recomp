// Dragon Quest V: from DQIV-DECOMP's src/ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.cpp, changed to DQV's
#include "ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.hpp"
#include "main/menu/ModSettings.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/Status.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDrawExtra.hpp"
#include "ov000/town/TownCharacterManager.hpp"

void unkfunc_dqv_ov019_0217d0b8(menu::MenuItem* item);  // the quick save's yes/no
extern menu::MenuBase data_ov019_02183e18;      // the name entry

#ifdef DQ5_MOD
// the app's Settings row, under the others (the app's settings in the game)
#define SETTINGS_ROW 1
#else
#define SETTINGS_ROW 0
#endif

const int MaterielMenu_LOAD::ROOT_COUNT = 3;
const int MaterielMenu_LOAD::ROOT_RESUME_COUNT = 4;
int MaterielMenu_LOAD::activeDiaryNo_ = -1;

THUMB void MaterielMenu_LOAD::menuSetup()
{
    rootItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    dataItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    resumeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    status_ = LOAD_MODESELECT;
    country_ = 0;
    messageCounter_ = -1;
    menuMode_ = 0;
    country_ = status::g_Game.language;
    killResult_ = 0;
    makeResult_ = 0;
    wait_ = 0;
    resume_ = 0;
    if (profile::SaveLoad::checkbank(3) == 1) {
        resume_ = 1;
    }
    frame_ = 0;
    deleteWait_ = 0;
    deleteCount_ = 0;
}

THUMB void MaterielMenu_LOAD::menuExecute()
{
    if (resume_ != 0) {
#ifdef DQ5_MOD
        // five rows with the quick save: the template has four, the fifth goes
        // in its table's last entry (its end mark, which nothing reads: the
        // item takes its count), so ov019 stays as it was
        MenuTemplate_materiel::MATERIEL_DIARY_MENU(&rootItem_, ROOT_RESUME_COUNT);
        MENUITEM_DATA* row = &rootItem_.menuitem_data_[ROOT_RESUME_COUNT];
        row->code = 1;
        row->view = 2;
        row->x = 18;
        row->y = 16 + ROOT_RESUME_COUNT * 14;
        row->w = 140;
        row->h = 12;
        rootItem_.setMenuItem(rootItem_.menuitem_data_, 1, ROOT_RESUME_COUNT + 1, ROOT_RESUME_COUNT + 1);
#else
        MenuTemplate_materiel::MATERIEL_DIARY_MENU(&rootItem_, ROOT_RESUME_COUNT);
#endif
    } else {
        MenuTemplate_materiel::MATERIEL_DIARY_MENU(&rootItem_, ROOT_COUNT + SETTINGS_ROW);
    }
    MenuTemplate_materiel::MATERIEL_DIARY_LOAD(&dataItem_);
    unkfunc_dqv_ov019_0217d0b8(&resumeItem_);
}

THUMB void MaterielMenu_LOAD::menuDraw()
{
#ifdef DQ5_MOD
    int rootMessage[4] = { 0xe00002ef, 0xe00002f0, 0xe00002f1, (int)"Settings" };
    int rootResumeMessage[5] = { 0xe00002ef, 0xe00002ee, 0xe00002f0, 0xe00002f1, (int)"Settings" };
#else
    int rootMessage[3] = { 0xe00002ef, 0xe00002f0, 0xe00002f1 };
    int rootResumeMessage[4] = { 0xe00002ef, 0xe00002ee, 0xe00002f0, 0xe00002f1 };
#endif
    if (status_ == LOAD_MODESELECT) {
        if (resume_ == 1) {
            drawMessageColumnSmall(rootResumeMessage, ROOT_RESUME_COUNT + SETTINGS_ROW, 0x18, 0x10);
            drawMenuFrame(8, 8, 0xa0, 0x48 + SETTINGS_ROW * 0xe, -1);
            rootItem_.drawActive();
        } else {
            drawMessageColumnSmall(rootMessage, ROOT_COUNT + SETTINGS_ROW, 0x18, 0x10);
            drawMenuFrame(8, 8, 0xa0, 0x38 + SETTINGS_ROW * 0xe, -1);
            rootItem_.drawActive();
        }
    }
    if (status_ == LOAD_DATASELECT) {
        int message = rootMessage[0];
        int flag = 1;
        if (menuMode_ == 1) {
            message = rootMessage[1];
            flag = 0;
        } else if (menuMode_ == 2) {
            message = rootMessage[2];
        }
        drawCenteredMessage(&message, 8, 0x38, 0xf0, 0x50);
        for (int i = 0; i < 3; i++) {
            switch (diary_[i].savetype_) {
            case 4:
                drawJournalSlot(i, diary_[i].name_, 0, 1, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                break;
            case 2:
                drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                break;
            case 1:
                drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, diary_[i].town_, diary_[i].time_, 0x5a, flag);
                break;
            case 0:
            case 3:
            default:
                drawJournalSlot(i, diary_[i].name_, diary_[i].chapter_, diary_[i].level_, -1, diary_[i].time_, 0x5a, flag);
                break;
            }
        }
        drawMenuFrame(8, 0x38, 0xf0, 0x78, 0x50);
        dataItem_.drawActive();
    }
    if (status_ == LOAD_RESUMECHECK) {
        drawCenteredMessage(&rootResumeMessage[1], 8, 0x38, 0xf0, 0x50);
        unkfunc_dqv_0202a274(resumeDiary_.name_, resumeDiary_.chapter_, resumeDiary_.level_, resumeDiary_.time_);
        drawMenuFrame(8, 0x38, 0xf0, 0x40, 0x50);
        resumeItem_.drawActive();
    }
}

THUMB void MaterielMenu_LOAD::menuUpdate()
{
    if (wait_ > 0) {
        wait_--;
        return;
    }
    if (frame_ < 30) {
        frame_++;
        return;
    }
    if (messageUpdate()) {
        return;
    }
    switch (status_) {
    case LOAD_MODESELECT:
        rootUpdate();
        break;
    case LOAD_DATACHECK:
        if (updateActiveDiary()) {
            if (menuMode_ == 3) {
                changeStatus(LOAD_RESUMECHECK);
                redraw_ = 1;
            } else {
                changeStatus(LOAD_DATASELECT);
                activeDiaryNo_ = 0;
                redraw_ = 1;
            }
        } else {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xcb60b);
            g_TownMenuMessage.addMessageWAITKEY();
            changeStatus(LOAD_BLANK);
        }
        break;
    case LOAD_DATASELECT:
        dataSelectUpdate();
        break;
    case LOAD_WRITECHECK: {
        int result = profile::SaveLoad::isCardOK();
        data_020d46f8[2] = 1;
        if (result) {
            result = makeDiary();
        }
        if (result) {
            changeStatus(LOAD_END);
        } else {
            g_TownMenuMessage.close();
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xcb5fa);
            g_TownMenuMessage.addMessageWAITKEY();
            changeStatus(LOAD_BLANK);
        }
        break;
    }
    case LOAD_DELETECHECK:
        if (g_TownMenuMessage.isOpen() && g_TownMenuMessage.isMessageWAITPROG()) {
            deleted_ = deleteDiary();
            changeStatus(LOAD_DELETE);
        }
        break;
    case LOAD_DELETE:
        if (deleteWait_ != 0) {
            deleteCount_--;
            if (deleteCount_ <= 0) {
                deleteWait_ = 0;
            }
        } else if (deleted_) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcb605);
            messageCounter_++;
        } else {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xcb608);
            g_TownMenuMessage.addMessageWAITKEY();
            changeStatus(LOAD_BLANK);
        }
        break;
    case LOAD_LOADCHECK: {
        int result = profile::SaveLoad::loadbank(activeDiaryNo_);
        data_020d46f8[2] = 1;
        if (result) {
            changeStatus(LOAD_END);
        } else {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xcb60b);
            g_TownMenuMessage.addMessageWAITKEY();
            changeStatus(LOAD_BLANK);
        }
        break;
    }
    case LOAD_BLANK:
        if (g_TownMenuMessage.isOpen()) {
            g_TownMenuMessage.isMessageWAITPROG();
        }
        break;
    case LOAD_END:
        close();
        break;
    case LOAD_RESUMECHECK:
        resumeUpdate();
        break;
    case LOAD_RESUME: {
        int result = profile::SaveLoad::loadbank(3);
        data_020d46f8[2] = 2;
        if (result) {
            changeStatus(LOAD_END);
        } else {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessageNOWAIT(0xcba10);
            g_TownMenuMessage.addMessageWAITKEY();
            changeStatus(LOAD_BLANK);
        }
        break;
    }
    }
}

THUMB bool MaterielMenu_LOAD::messageUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return false;
    }
    int stat = g_TownMenuMessage.stat_;
    switch (status_) {
    case LOAD_DATASELECT:
        switch (menuMode_) {
        case 0:
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_TownMenuMessage.close();
                changeStatus(LOAD_NAMEEDIT);
                redraw_ = 1;
            } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_TownMenuMessage.close();
            }
            break;
        case 1:
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_TownMenuMessage.close();
                changeStatus(LOAD_NAMEEDIT);
                redraw_ = 1;
            } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_TownMenuMessage.close();
            }
            break;
        case 2:
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_TownMenuMessage.close();
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessageNOWAIT(0xcb604);
                g_TownMenuMessage.addMessageWAITKEY();
                changeStatus(LOAD_DELETECHECK);
                deleteWait_ = 1;
                deleteCount_ = 60;
            } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_TownMenuMessage.close();
            }
            break;
        }
        break;
    case LOAD_DELETECHECK:
    case LOAD_DELETE:
        if (messageCounter_ > 0) {
            if ((unsigned int)(stat - 1) <= 1) {
                redraw_ = 1;
                g_TownMenuMessage.close();
                changeStatus(LOAD_MODESELECT);
            }
        } else {
            return false;
        }
        break;
    case LOAD_WRITECHECK:
    case LOAD_LOADCHECK:
        if (messageCounter_ > 0) {
            if ((unsigned int)(stat - 1) <= 1) {
                redraw_ = 1;
                g_TownMenuMessage.close();
                changeStatus(LOAD_MODESELECT);
            }
        } else if (g_TownMenuMessage.isMessageWAITPROG()) {
            g_TownMenuMessage.close();
            return false;
        }
        break;
    case LOAD_BLANK:
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return false;
    case LOAD_END:
        closeMessage();
        break;
    }
    return true;
}

THUMB void MaterielMenu_LOAD::rootUpdate()
{
    rootItem_.execInput();
    switch (rootItem_.result_) {
    case 2: {
        rootItem_.result_ = 0;
        rootItem_.lastresult_ = 0;
#ifdef DQ5_MOD
        if (rootItem_.active_ == (resume_ != 0 ? ROOT_RESUME_COUNT : ROOT_COUNT)) {  // the Settings row
            MOD_OPEN_SETTINGS();
            break;
        }
#endif
        dataItem_.active_ = 0;
        if (!profile::SaveLoad::isCardOK()) {
            stat_ = menu::MenuBase::MENUBASE_STAT_OK;
            changeStatus(LOAD_END);
            break;
        }
        if (resume_ != 0) {
            int active = rootItem_.active_;
            if (active == 0) {
                menuMode_ = 0;
            } else if (active == 1) {
                menuMode_ = 3;
            } else if (active == 2) {
                menuMode_ = 1;
            } else if (active == 3) {
                menuMode_ = 2;
            }
            changeStatus(LOAD_DATACHECK);
        } else {
            int active = rootItem_.active_;
            if (active == 0) {
                menuMode_ = 0;
            } else if (active == 1) {
                menuMode_ = 1;
            } else if (active == 2) {
                menuMode_ = 2;
            }
            changeStatus(LOAD_DATACHECK);
        }
        break;
    }
    case 3:
        rootItem_.result_ = 0;
        rootItem_.lastresult_ = 0;
        break;
    case 5:  // up from the top: the last row (the modded ROM's Settings row)
        if (resume_ != 0) {
            rootItem_.active_ = 3 + SETTINGS_ROW;
        } else {
            rootItem_.active_ = 2 + SETTINGS_ROW;
        }
        break;
    case 6:
        rootItem_.active_ = 0;
        break;
    }
}

// the quick save's yes/no
THUMB void MaterielMenu_LOAD::resumeUpdate()
{
    resumeItem_.execInput();
    if (resumeItem_.result_ == 2) {
        changeStatus(LOAD_RESUME);
        wait_ = 2;
        redraw_ = 1;
    } else if (resumeItem_.result_ == 3 || resumeItem_.result_ == 4) {
        changeStatus(LOAD_MODESELECT);
        redraw_ = 1;
    }
    resumeItem_.result_ = 0;
    resumeItem_.lastresult_ = 0;
}

THUMB void MaterielMenu_LOAD::dataSelectUpdate()
{
    dataItem_.execInput();
    switch (dataItem_.result_) {
    case 2: {
        dataItem_.result_ = 0;
        dataItem_.lastresult_ = 0;
        int active = dataItem_.active_;
        activeDiaryNo_ = active;
        switch (menuMode_) {
        case 0:
            if (diary_[active].name_ == 0) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xcb5eb);
                g_TownMenuMessage.setYesNo();
            } else {
                changeStatus(LOAD_LOADCHECK);
                wait_ = 2;
            }
            break;
        case 1:
            if (diary_[active].name_ != 0) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xcb5ef);
                g_TownMenuMessage.setYesNo();
            } else {
                changeStatus(LOAD_NAMEEDIT);
            }
            break;
        case 2:
            if (diary_[active].name_ != 0) {
                g_TownMenuMessage.openMessageForMENU();
                profile::SaveLoad::setCatalogMacro(&catalogview_[activeDiaryNo_]);
                profile::CatalogView* view = &catalogview_[activeDiaryNo_];
                if (view->unk_50 != 0) {
                    g_TownMenuMessage.addMessage(0xcb601);
                } else if (view->savetype_ == 4) {
                    g_TownMenuMessage.addMessage(0xcb610);
                } else {
                    g_TownMenuMessage.addMessage(0xcb5fe);
                }
                g_TownMenuMessage.setYesNo(1);
            }
            break;
        }
        redraw_ = 1;
        break;
    }
    case 3:
        dataItem_.result_ = 0;
        dataItem_.lastresult_ = 0;
        changeStatus(LOAD_MODESELECT);
        redraw_ = 1;
        break;
    case 1:
        activeDiaryNo_ = dataItem_.active_;
        break;
    case 5:
        dataItem_.active_ = 2;
        activeDiaryNo_ = dataItem_.active_;
        break;
    case 6:
        dataItem_.active_ = 0;
        activeDiaryNo_ = dataItem_.active_;
        break;
    }
}

THUMB bool MaterielMenu_LOAD::updateActiveDiary()
{
    catalogview_ = profile::SaveLoad::getCatalogView();
    recent_ = profile::SaveLoad::getCatalogRecent();
    empty_ = 3;
    profile::CatalogView* view = catalogview_;
    DiaryInfo* diary = diary_;
    int useFlag[3] = { 0, 0, 0 };
    int i;
    int* use = useFlag;
    for (i = 0; i < 3; i++, view++, diary++, use++) {
        *use = view->useFlag_;
        if (*use != 0) {
            diary->name_ = view->name_;
            diary->chapter_ = view->unk_50;
            diary->level_ = view->level_;
            diary->town_ = view->town_;
            diary->time_ = view->time_;
            diary->savetype_ = view->savetype_;
        } else {
            if (empty_ > i) {
                empty_ = i;
            }
            diary->name_ = 0;
            diary->chapter_ = 0;
            diary->level_ = 0;
            diary->town_ = 0;
            diary->time_ = 0;
            diary->savetype_ = 0;
        }
    }
    resumeDiary_.name_ = view->name_;
    resumeDiary_.chapter_ = view->unk_50;
    resumeDiary_.level_ = view->level_;
    resumeDiary_.time_ = view->time_;
    if (empty_ == 3) {
        empty_ = 0;
    }
    if (useFlag[recent_] == 0) {
        recent_ = 0;
        for (int k = 0; k < 3; k++) {
            if (useFlag[k] != 0) {
                recent_ = k;
                break;
            }
        }
    }
    dataItem_.active_ = recent_;
    if (menuMode_ == 1) {
        dataItem_.active_ = empty_;
    }
    return true;
}

THUMB bool MaterielMenu_LOAD::deleteDiary()
{
    return profile::SaveLoad::killbank(activeDiaryNo_);
}

THUMB bool MaterielMenu_LOAD::makeDiary()
{
    status::g_Party.setNormalMode();
    status::Status::setEventParty(1);    // DQV: with a new diary
    status::g_Game.setPlayTime(0);
    status::g_Game.resetUniqueID();
    data_0209d6cc.startFirstTown();
    return profile::SaveLoad::savebank(activeDiaryNo_, profile::SAVETYPE_NEW);
}

THUMB void MaterielMenu_LOAD::changeStatus(LOAD_STATUS status)
{
    if (status == LOAD_NAMEEDIT) {
        close();
        data_ov019_02183e18.open();
    }
    status_ = status;
    messageCounter_ = 0;
}

THUMB void MaterielMenu_LOAD::closeMessage()
{
    int stat = g_TownMenuMessage.stat_;
    redraw_ = 1;
    if ((unsigned int)(stat - 1) <= 1) {
        g_TownMenuMessage.close();
    }
}
