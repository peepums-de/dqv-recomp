// Dragon Quest V: not in DQIV as such. The world map's player (Thumb, ov005), the
// player manager's +0xAC: DQIV's FieldPlayer (ov001/fld/FieldPlayer.cpp) reduced to
// a state machine over eight move types, each an action object of its own
// (FieldAction.hpp); update returns the move type one of them asks for.
#include "ov005/fld/DqvFieldPlayerManager.hpp"

THUMB DqvFieldPlayer::DqvFieldPlayer()
{
}

THUMB DqvFieldPlayer::~DqvFieldPlayer()
{
}

THUMB void DqvFieldPlayer::setup()
{
    actions_[0] = &walk_;
    actions_[1] = &ship_;
    actions_[2] = &unk_60;
    actions_[4] = &door_;
    actions_[6] = &carrier2_;
    actions_[5] = &castle_;
    actions_[3] = &ranaruta_;
    actions_[7] = &carrier4_;
    moveType_ = 0;
    for (int i = 0; i < 8; i++) {
        int type = actions_[i]->setup();
        if (type != -1) {
            moveType_ = type;
        }
    }
}

THUMB void DqvFieldPlayer::cleanup()
{
}

THUMB void DqvFieldPlayer::execute()
{
    actions_[moveType_]->execute();
}

THUMB int DqvFieldPlayer::updateMoveType()
{
    int type = actions_[moveType_]->update();
    if (type != -1) {
        moveType_ = type;
        return 1;
    }
    return 0;
}

THUMB void DqvFieldPlayer::setMoveType(int type)
{
    moveType_ = type;
}

THUMB int DqvFieldPlayer::getMoveType()
{
    return moveType_;
}

THUMB void DqvFieldPlayer::unkfunc_0213c9b0()
{
}

THUMB void DqvFieldPlayer::unkfunc_0213c9b4()
{
}
