// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveAction.cpp, rewritten as DQV's
// (18 actions learned by level from the level table, up to four battle and four
// field actions a level; kept in the member store; the town mode lists the field
// actions, the battle mode the battle ones; member 1 learns actions 0x81 and 0x42
// at levels the save keeps)
#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/MemberStore.hpp"
#include "main/dss/DssUtils.hpp"

int status::HaveAction::mode_;
int status::HaveAction::learnedLevel81_;
int status::HaveAction::learnedLevel42_;

THUMB status::HaveAction::HaveAction()
{
    clear();
}

THUMB status::HaveAction::~HaveAction()
{
}

THUMB void status::HaveAction::setBattleMode()
{
    mode_ = 1;
}

THUMB int status::HaveAction::isBattleMode()
{
    return mode_ == 1;
}

THUMB void status::HaveAction::setTownMode()
{
    mode_ = 0;
}

THUMB int status::HaveAction::isTownMode()
{
    return mode_ == 0;
}

THUMB status::HaveAction::ActionMode status::HaveAction::getActionMode()
{
    return (ActionMode)mode_;
}

THUMB void status::HaveAction::setActionMode(ActionMode md)
{
    mode_ = md;
}

// the record and its HaveAction through the inline accessors: read as the array element
// and the member, the record and the copy's source took each other's register (docs/DECOMP.md)
THUMB void status::HaveAction::setup(int index, int flag)
{
    clear();
    MemberStore* rec = getMemberStore(index);
    *this = *rec->getHaveAction();
    this->index_ = index;
    this->charaIndex_ = rec->charaIndex_;
}

// the record's actions copied member by member, the destination walked from the
// record's own array (start and end) and declared before the source: the implicit
// copy (rec->haveAction_ = *this) gives the source the first register (docs/DECOMP.md)
THUMB void status::HaveAction::store(int index)
{
    MemberStore* rec = &g_MemberStore[index];
    Action* d = rec->haveAction_.newAction_;
    const Action* s = newAction_;
    Action* end = rec->haveAction_.newAction_ + 18;
    do {
        d->battleAction_ = s->battleAction_;
        d->usuallyAction_ = s->usuallyAction_;
        d->actionLevel_ = s->actionLevel_;
        d->actionFlag_ = s->actionFlag_;
        d++;
        s++;
    } while (d < end);
    rec->haveAction_.index_ = index_;
    rec->haveAction_.charaIndex_ = charaIndex_;
    rec->haveAction_.level_ = level_;
}

THUMB void status::HaveAction::clear()
{
    for (int i = 0; i < 18; i++) {
        this->newAction_[i].clear();
    }
    this->level_ = 0;
}

THUMB void status::HaveAction::levelup(int level, int flag)
{
    if (level == this->level_) {
        return;
    }
    int lv = dss::clamp<int>(this->level_ + 1, 1, 99);
    do {
        LevelEntry* entry = HaveStatus::getLevelupInfo(this->charaIndex_, lv);
        if (entry->battleAction[0] != 0 || entry->usuallyAction[0] != 0) {
            this->level_ = lv;
            add(entry->battleAction[0], entry->usuallyAction[0], flag);
            if (entry->battleAction[1] != 0 || entry->usuallyAction[1] != 0) {
                add(entry->battleAction[1], entry->usuallyAction[1], flag);
            }
            if (entry->battleAction[2] != 0 || entry->usuallyAction[2] != 0) {
                add(entry->battleAction[2], entry->usuallyAction[2], flag);
            }
            if (entry->battleAction[3] != 0 || entry->usuallyAction[3] != 0) {
                add(entry->battleAction[3], entry->usuallyAction[3], flag);
            }
            if (this->index_ == 1) {
                if (this->level_ == learnedLevel81_) {
                    add(0, 0x81, 0);
                }
                if (this->level_ == learnedLevel42_) {
                    add(0x42, 0, 0);
                }
            }
        }
        lv++;
    } while (lv <= level);
}

THUMB void status::HaveAction::levelup(int level)
{
    levelup(level, 1);
}

THUMB void status::HaveAction::unkfunc_dqv_0200da4c(int level, int learnedLevel81, int learnedLevel42)
{
    clear();
    learnedLevel81_ = learnedLevel81;
    learnedLevel42_ = learnedLevel42;
    levelup(level, 1);
    unkfunc_dqv_0200dca8();
}

THUMB void status::HaveAction::unkfunc_dqv_0200da78(int index, int level, int flag)
{
    levelup(level, 0);
}

THUMB void status::HaveAction::add(int battleAction, int usuallyAction, int flag)
{
    if (this->index_ == 1 && usuallyAction == 0x81) {
        learnedLevel81_ = this->level_;
        flag = 1;
    }
    if (this->index_ == 1 && battleAction == 0x42) {
        learnedLevel42_ = this->level_;
        flag = 1;
    }
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].isEnable() == 0) {
            this->newAction_[i].add(battleAction, usuallyAction);
            if (flag == 0) {
                this->newAction_[i].remember();
            }
            return;
        }
    }
}

THUMB int status::HaveAction::getAction(int index)
{
    if (isTownMode()) {
        int n = 0;
        for (int i = 0; i < 18; i++) {
            if (this->newAction_[i].getUsuallyAction() != 0) {
                if (n == index) {
                    return this->newAction_[i].getUsuallyAction();
                }
                n++;
            }
        }
    } else {
        int n = 0;
        for (int i = 0; i < 18; i++) {
            if (this->newAction_[i].getAction() != 0) {
                if (n == index) {
                    return this->newAction_[i].getAction();
                }
                n++;
            }
        }
    }
    return 0;
}

THUMB int status::HaveAction::getCount()
{
    int count = 0;
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].isRemember() != 0) {
            if (mode_ == 0 && this->newAction_[i].getUsuallyAction() != 0) {
                count++;
            }
            if (mode_ == 1 && this->newAction_[i].getAction() != 0) {
                count++;
            }
        }
    }
    return count;
}

THUMB int status::HaveAction::getAllCount()
{
    int count = 0;
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].isEnable() != 0) {
            count++;
        }
    }
    return count;
}

THUMB int status::HaveAction::getHaveAction(int index)
{
    int n = 0;
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].getUsuallyAction() != 0) {
            if (n == index) {
                return this->newAction_[i].getUsuallyAction();
            }
            n++;
        } else {
            if (n == index) {
                return this->newAction_[i].getAction();
            }
            n++;
        }
    }
    return 0;
}

THUMB int status::HaveAction::isAction(int actionIndex)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (actionIndex == getAction(i)) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::HaveAction::getRememberingAction()
{
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].isRemembering() != 0) {
            this->newAction_[i].clearRemembering();
            if (this->newAction_[i].getAction() != 0) {
                return this->newAction_[i].getAction();
            }
            if (this->newAction_[i].getUsuallyAction() != 0) {
                return this->newAction_[i].getUsuallyAction();
            }
        }
    }
    return 0;
}

THUMB void status::HaveAction::unkfunc_dqv_0200dca8()
{
    for (int i = 0; i < 18; i++) {
        if (this->newAction_[i].isRemembering() != 0) {
            this->newAction_[i].clearRemembering();
        }
    }
}
