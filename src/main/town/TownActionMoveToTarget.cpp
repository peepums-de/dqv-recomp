// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownActionMoveToTarget.cpp, changed to DQV's
// (in main, Thumb: the party is reached through the game manager's PlayerManager, kept in player_;
// the start position is kept too)
#pragma ipa file
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/MoveBase.hpp"

void unkfunc_dqv_020152c4(short* dirIdx, dss::Fix32Vector3* vec);   // DQV: TownActionCalculate::getIdxByVec

TownActionMoveToTarget gMoveToTarget;
static const char addAlpha = 4;

THUMB int TownActionMoveToTarget::setup()
{
    speed_.value = 0;
    target_.set(0, 0, 0);
    moveMode_ = MOVE_TO_TARGET;
    return -1;
}

THUMB void TownActionMoveToTarget::execute()
{
    static const dss::Fix32 drawLen2(0xa3d);
    dss::Fix32Vector3 vec;
    if (moveMode_ == MOVE_TO_TARGET) {
        nowPos_ = nowPos_ + moveVec_;
        vec = target_ - nowPos_;
        if (vec.lengthsq() < speed_ * speed_) {
            if (partyMoveFlag_ == 1) {
                moveMode_ = MOVE_TO_FIRST;
                player_->unkVirtual_1c();
                partyMoveFlag_ = 0;
            } else {
                moveMode_ = MOVE_END;
            }
            nowPos_ = target_;
        } else if (vec.lengthsq() < drawLen2) {
            if (eraseFlag_ == 0) {
                eraseFlag_ = 1;
                count_ = 0;
            }
        }
    }
    switch (drawType_) {
    case 0:
        drawAllExec();
        break;
    case 1:
        drawEraseExec(1);
        break;
    case 2:
        drawEraseExec(0);
        break;
    }
    position_ = nowPos_;
}

THUMB void TownActionMoveToTarget::setAction(dss::Fix32Vector3& startPos, dss::Fix32Vector3& target, dss::Fix32 speed, int moveFlag, int drawFlag, int nextAction)
{
    player_ = cmn::GameManager::getSingleton()->playerManager_;
    target_ = target;
    nowPos_ = startPos;
    startPos_ = startPos;
    speed_ = speed;
    moveVec_ = target_ - position_;
    moveVec_.normalize();
    moveVec_ = moveVec_ * speed;
    moveType_ = moveFlag;
    partyMoveFlag_ = moveFlag == 1;
    drawType_ = drawFlag;
    nextAction_ = nextAction;
    dss::Fix32Vector3 dir = target_ - position_;
    unkfunc_dqv_020152c4(&dirIdx_, &dir);
    moveMode_ = MOVE_TO_TARGET;
    eraseFlag_ = 0;
    count_ = 0;
}

THUMB int TownActionMoveToTarget::update()
{
    int ret = -1;
    if (moveMode_ == MOVE_END) {
        ret = nextAction_;
    } else if (moveMode_ == MOVE_TO_FIRST) {
        if (player_->unkVirtual_20() == 0) {
            ret = nextAction_;
            moveMode_ = MOVE_END;
        }
    }
    if (ret != -1) {
        switch (drawType_) {
        case 0:
            player_->unkVirtual_14();
            player_->unkVirtual_18();
            break;
        case 1:
            player_->unkVirtual_24();
            break;
        case 2:
            player_->unkVirtual_28();
            break;
        }
    }
    count_++;
    return ret;
}

THUMB void TownActionMoveToTarget::drawAllExec()
{
    int i;
    int count = player_->getPartyCount();
    for (i = 0; i < count; i++) {
        if (!player_->unkVirtual_30(i)) {
            if (player_->unkVirtual_34(i) < 0x1f) {
                player_->unkVirtual_38(i, addAlpha);
            }
        }
    }
}

THUMB void TownActionMoveToTarget::drawEraseExec(int start)
{
    int count = player_->getPartyCount();
    if (eraseFlag_ != 1) {
        return;
    }
    for (int i = start; i < count; i++) {
        if (count_ - i * 8 >= 0) {
            player_->unkVirtual_38(i, -addAlpha);
        }
    }
}

THUMB void cmn::ActionBase::unkVirtual_0c()
{
}

THUMB void cmn::MoveBase::unkfunc_dqv_02029eac()
{
    setup();
}
