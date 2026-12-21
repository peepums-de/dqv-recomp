// Dragon Quest V: the sugoroku board's state (main 0x0203828C-0x02038768,
// Thumb; DQV's own): the board's squares as ov001 sets them up and links
// them, the walk (the squares walked by step, and a history of the squares
// stood on, the newest first), four marked squares the walk passes, and
// where the board was left.
#pragma thumb on
#include "main/global/DqvSugoroku.hpp"

DqvUnk020dc07c data_020dc07c;

THUMB DqvUnk020dc07c::DqvUnk020dc07c()
{
    unk_227c = 0;
    unk_2280 = 0;
    squareCount_ = 0;
    chance_.chance_ = 0;
    unk_22e0 = 0;
    unk_00 = 0;
    unk_2324 = 0;
    chance_.unk_04 = 0;
    for (int i = 0; i < 160; i++) {
        squares_[i].clear();
    }
    steps_ = 0;
    for (int j = 0; j < 60; j++) {
        route_[j] = 0;
    }
    unk_0c = 0;
    chance_.unk_05 = 0;
    chance_.unk_06 = 0;
    chance_.unk_07 = 0;
    chance_.points_ = 0;
    savedBoard_ = 0;
    savedPos_.set(0, 0, 0);
    savedDir_ = 0;
    unk_2300 = 0;
    unk_22cc = 0;
    unk_22d0 = 0;
    unk_22d4 = 0;
    unk_22fc = 0;
    now_.clear();
    unk_22d8 = 0;
    unk_2320 = 0x8ca0;
}

THUMB void DqvUnk020dc07c::reset()
{
    unk_227c = 0;
    unk_2280 = 0;
    squareCount_ = 0;
    chance_.chance_ = 0;
    unk_22d8 = 0;
    for (int i = 0; i < 4; i++) {
        marked_[i] = 0;
        markId_[i] = 0;
    }
    markId_[0] = 0x7603;
    markId_[1] = 0x77ba;
    markId_[2] = 0x778b;
    markId_[3] = 0x78fc;
    chance_.unk_04 = 0;
    for (int j = 0; j < 160; j++) {
        squares_[j].clear();
    }
    steps_ = 0;
    for (int k = 0; k < 60; k++) {
        route_[k] = 0;
    }
    if (unk_0c <= 1) {
        chance_.unk_05 = 0;
        chance_.unk_06 = 0;
        chance_.unk_07 = 0;
        chance_.points_ = 0;
        now_.clear();
        unk_00 = 0;
    }
    if (!isStarted()) {
        unk_22cc = 0;
    }
}

THUMB void DqvUnk020dc07c::addSquare(unsigned short id, unsigned short panel, unsigned short kind, unsigned short exitMap, unsigned short exitSquare, dss::Fix32Vector3* pos)
{
    squares_[squareCount_].set(id, panel, kind, exitMap, exitSquare);
    squares_[squareCount_].getPos() = *pos;
    squareCount_++;
}

THUMB void DqvUnk020dc07c::linkNext(int square, int way, int next)
{
    squares_[square].setNext(way, &squares_[next]);
}

THUMB void DqvUnk020dc07c::linkBack(int square, int back)
{
    squares_[square].unk_28 = &squares_[back];
}

THUMB int DqvUnk020dc07c::getSteps()
{
    return steps_;
}

THUMB void DqvUnk020dc07c::step(DqvSugorokuSquare* square)
{
    route_[steps_] = square;
    if (chance_.unk_05 > 0) {
        chance_.unk_05--;
        steps_++;
    }
    push(square);
}

THUMB void DqvUnk020dc07c::stepBack()
{
    chance_.unk_05++;
    steps_--;
    pop();
}

THUMB int DqvUnk020dc07c::getSavedBoard()
{
    return savedBoard_;
}

THUMB dss::Fix32Vector3* DqvUnk020dc07c::getSavedPos()
{
    return &savedPos_;
}

THUMB short DqvUnk020dc07c::getSavedDir()
{
    return savedDir_;
}

THUMB void DqvUnk020dc07c::startWalk()
{
    steps_ = 0;
}

THUMB void DqvUnk020dc07c::endWalk()
{
}

THUMB void DqvUnk020dc07c::push(DqvSugorokuSquare* square)
{
    for (int i = 59; i > 0; i--) {
        history_[i] = history_[i - 1];
    }
    history_[0] = square;
    if (history_[0] != 0) {
        now_ = *history_[0];
    }
    for (int j = 0; j < 4; j++) {
        unsigned short id = markId_[j];
        if (id == square->id_) {
            marked_[j] = square;
        }
    }
}

THUMB void DqvUnk020dc07c::pop()
{
    if (unk_00 == 0 && history_[0] != 0) {
        for (int i = 0; i < 4; i++) {
            unsigned short id = markId_[i];
            if (id == history_[0]->id_) {
                marked_[i] = 0;
            }
        }
    }
    for (int j = 0; j < 59; j++) {
        history_[j] = history_[j + 1];
    }
    if (history_[0] != 0) {
        now_ = *history_[0];
    }
}

THUMB int DqvUnk020dc07c::isStarted()
{
    if (unk_0c != 0) {
        return 1;
    }
    return 0;
}

THUMB int DqvUnk020dc07c::isMarkWalked(int id)
{
    for (int i = 0; i < 4; i++) {
        if (id == markId_[i]) {
            return 1;
        }
    }
    return 0;
}

THUMB DqvSugorokuSquare* DqvUnk020dc07c::getMarked(int id)
{
    for (int i = 0; i < 4; i++) {
        if (id == markId_[i]) {
            return marked_[i];
        }
    }
    return 0;
}
