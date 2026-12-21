// Dragon Quest V: from DQIV-DECOMP's src/main/status/Action.cpp, changed to DQV's
#include "main/status/Action.hpp"
#include "main/dss/Random.hpp"


THUMB status::Action::Action()

{
  clear();
  return;
}


THUMB status::Action::~Action()
{
}

THUMB void status::Action::clear() {
    this->battleAction_ = 0;
    this->usuallyAction_ = 0;
    this->actionLevel_ = 0;
    this->actionFlag_ = 0;
}

THUMB int status::Action::isEnable() {
    if ((this->battleAction_ != 0) || (this->usuallyAction_ != 0)) {
        return 1;
    }
    return 0;
}

THUMB void status::Action::add(int battleAction, int usuallyAction) {
    this->battleAction_ = battleAction;
    this->usuallyAction_ = usuallyAction;
    this->actionFlag_ = 4 | this->actionFlag_;
}


THUMB int status::Action::getAction()
{
  return this->battleAction_;
}


THUMB int status::Action::getUsuallyAction()
{
  return this->usuallyAction_;
}

THUMB int status::Action::isRemember() {
    if ((isEnable()) && (4 & this->actionFlag_)) {
        return 1;
    }
    return 0;
}

THUMB void status::Action::remember() {
    if (isEnable() != 0) {
        this->actionFlag_ |= 8;
    }
}

THUMB int status::Action::isRemembering() {
    if ((isEnable()) && (8 & this->actionFlag_)) {
        return 1;
    }
    return 0;
}


THUMB void status::Action::clearRemembering() {
    unsigned char flag = this->actionFlag_;
    if (8 & flag) {
        this->actionFlag_ = flag & ~8;
    }
}
