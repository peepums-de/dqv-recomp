// Dragon Quest V: from DQIV-DECOMP's src/main/status/UseActionParam.cpp, changed to DQV's
// (two target arrays, four more values, setters)
#include "main/status/UseActionParam.hpp"

THUMB void status::UseActionParam::clear()
{
    this->actorCharacterStatus_ = 0;
    this->actorHaveItemSack_ = 0;

    for (int i = 0; i < 18; i++) {
        this->targetCharacterStatus_[i] = 0;
    }

    for (int i = 0; i < 18; i++) {
        this->targetResult_[i] = 0;
    }

    this->targetCount_ = 0;
    this->damage_ = 0;
    this->currentTargetIndex_ = 0;

    clearMessage();

    this->itemIndex_ = 0;
    this->itemSortIndex_ = 0;
    this->unk_dqv_b8 = 0;
    this->unk_dqv_bc = 0;
    this->unk_dqv_c0 = 0;
    this->unk_dqv_c4 = 0;
    this->result_ = 0;
    this->exec_ = 0;
}

THUMB void status::UseActionParam::clearMessage()
{
    for (int i = 0; i < 0x12; i++) {
        this->message_[i].clear();
    }
}

THUMB void status::UseActionParam::unkfunc_dqv_020228ec(int v)
{
    this->unk_dqv_c0 = v;
    if (this->unk_dqv_c0 < 0) {
        this->unk_dqv_c0 = 0;
    }
}

THUMB void status::UseActionParam::unkfunc_dqv_02022904(int v)
{
    this->unk_dqv_c4 = v;
    if (this->unk_dqv_c4 < 0) {
        this->unk_dqv_c4 = 0;
    }
}

THUMB void status::UseActionParam::setActionIndex(int index)
{
    this->actionIndex_ = index;
}
