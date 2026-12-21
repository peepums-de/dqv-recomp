// Dragon Quest V: from DQIV-DECOMP's src/main/status/StatusChangeOne.cpp, changed to DQV's
// (it keeps its kind and action; the turns, pattern and counting rules come from
// the kind's record and the messages from the kind's and action's, both selected
// into data_020a163c; the turn count also runs on the field)
#include "main/status/StatusChangeOne.hpp"
#include "main/dss/Random.hpp"

THUMB status::StatusChangeOne::StatusChangeOne()
{
    this->flag_.flag_ = 0;
    this->status_ = 0;
    this->count_ = 0;
    this->turn_ = 0;
    this->pattern_ = 0;
    this->astron_ = 0;
    this->flag_.flag_ = 0;
}

THUMB status::StatusChangeOne::~StatusChangeOne()
{
}

THUMB void status::StatusChangeOne::setup(int status, int actionIndex, int flag)
{
    clear();
    this->flag_.flag_ |= 1;
    this->status_ = status;
    this->actionIndex_ = actionIndex;
    this->count_ = 0;
    unkfunc_dqv_020164f8(this->status_);
    this->turn_ = data_020a163c.type_->turn;
    this->pattern_ = data_020a163c.type_->pattern;
    if (flag) {
        this->turn_ = this->turn_ + addTurn();
    }
}

THUMB void status::StatusChangeOne::cleanup()
{
    clear();
}

THUMB void status::StatusChangeOne::clear()
{
    this->flag_.flag_ = 0;
    this->count_ = 0;
    this->turn_ = 0;
    this->pattern_ = 0;
}

THUMB int status::StatusChangeOne::addTurn()
{
    switch (this->pattern_) {
    case 0:
        return 0;
    case 1:
        return dssrand::rand(1) + 1;
    case 2:
        if (dssrand::rand(8) <= 0) {
            return 1;
        }
        if (dssrand::rand(8) <= 2) {
            return 2;
        }
        if (dssrand::rand(8) <= 4) {
            return 3;
        }
        dssrand::rand(8);
        return 4;
    case 3:
        if (dssrand::rand(8) <= 2) {
            return 1;
        }
        if (dssrand::rand(8) <= 4) {
            return 2;
        }
        if (dssrand::rand(8) <= 6) {
            return 3;
        }
        dssrand::rand(8);
        return 4;
    case 4:
        if (dssrand::rand(8) <= 4) {
            return 1;
        }
        if (dssrand::rand(8) <= 5) {
            return 2;
        }
        if (dssrand::rand(8) <= 6) {
            return 3;
        }
        dssrand::rand(8);
        return 4;
    case 5:
        return 1;
    case 6:
        return 0x80;
    default:
        return 0;
    }
}

THUMB int status::StatusChangeOne::isCancel()
{
    int result = 1;

    if ((this->flag_.flag_ & 1) == 0) {
        return 0;
    }
    if (this->count_ < this->turn_) {
        result = 0;
    }
    return result;
}

THUMB void status::StatusChangeOne::execStartOfTurn()
{
    if (this->flag_.flag_ & 1) {
        unkfunc_dqv_020164f8(this->status_);
        if (TYPE_BIT(data_020a163c.type_->flags3, 1)) {
            this->count_++;
        }
    }
}

THUMB void status::StatusChangeOne::execEndOfTurn()
{
    if ((this->flag_.flag_ & 1) && this->turn_ != 0xff) {
        unkfunc_dqv_020164f8(this->status_);
        if (TYPE_BIT(data_020a163c.type_->flags3, 2)) {
            this->count_++;
        }
        if (this->astron_ != 0) {
            this->count_++;
        }
    }
}

THUMB void status::StatusChangeOne::execEndOfRound()
{
    if ((this->flag_.flag_ & 1) && this->turn_ != 0xff) {
        unkfunc_dqv_020164f8(this->status_);
        if (TYPE_BIT(data_020a163c.type_->flags3, 3)) {
            this->count_++;
        }
    }
}

THUMB void status::StatusChangeOne::unkfunc_dqv_020168bc()
{
    if ((this->flag_.flag_ & 1) && this->turn_ != 0xff) {
        this->count_++;
    }
}

THUMB void status::StatusChangeOne::setEnable(int enable)
{
    if (enable) {
        this->flag_.flag_ |= 1;
    } else {
        this->flag_.flag_ &= ~1;
    }
}

THUMB int status::StatusChangeOne::isEnable()
{
    return (this->flag_.flag_ & 1) != 0;
}

THUMB void status::StatusChangeOne::setRelease(bool release)
{
    if (release) {
        this->flag_.flag_ |= 2;
    } else {
        this->flag_.flag_ &= ~2;
    }
}

THUMB int status::StatusChangeOne::isRelease()
{
    if (this->flag_.flag_ & 2) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::isValidOnAstron(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags3, 6) != 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::isValidOnSpazz(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags3, 7) != 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::isAfterOnSleep(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags4, 1) != 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::isAfterOnPath1(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags4, 2) != 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::isAfterOnConfuze(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags4, 3) != 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::StatusChangeOne::unkfunc_dqv_020169e4(int status)
{
    unkfunc_dqv_020164f8(status);
    if (TYPE_BIT(data_020a163c.type_->flags4, 4) != 1) {
        return 1;
    }
    return 0;
}

THUMB int status::StatusChangeOne::getExecMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->exec;
}

THUMB int status::StatusChangeOne::getResultMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->result;
}

THUMB int status::StatusChangeOne::getResultPlayerMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->resultPlayer;
}

THUMB int status::StatusChangeOne::getResultMonsterMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->resultMonster;
}

THUMB int status::StatusChangeOne::getAgainEnableMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->againEnable;
}

THUMB int status::StatusChangeOne::getAgainDisableMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->againDisable;
}

THUMB int status::StatusChangeOne::getReleaseMessage()
{
    unkfunc_dqv_0201652c(this->status_, this->actionIndex_);
    return data_020a163c.message_->release;
}
