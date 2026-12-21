// Dragon Quest V: a sugoroku board square's links (DQV's, not in DQIV): three
// ways ahead and the squares that lead to it (DqvSugorokuSquare,
// main/global/DqvSugoroku.hpp; the board's state is DqvSugorokuState.cpp)
#include "main/global/DqvSugoroku.hpp"

THUMB void DqvSugorokuSquare::set(unsigned short id, unsigned short panel, unsigned short kind, unsigned short exitMap, unsigned short exitSquare)
{
    id_ = id;
    panel_ = panel;
    kind_ = kind;
    exitMap_ = exitMap;
    exitSquare_ = exitSquare;
}

THUMB void DqvSugorokuSquare::setNext(int way, DqvSugorokuSquare* square)
{
    next_[way] = square;
    next_[way]->addPrev(this);
}

THUMB void DqvSugorokuSquare::addPrev(DqvSugorokuSquare* square)
{
    for (int i = 1; i < 3; i++) {
        if (prev_[i] == 0) {
            prev_[i] = square;
            return;
        }
    }
}

THUMB void DqvSugorokuSquare::clear()
{
    for (int i = 0; i < 3; i++) {
        next_[i] = 0;
        prev_[i] = 0;
    }
    unk_28 = 0;
    id_ = 0;
    panel_ = 0;
    exitMap_ = 0;
    exitSquare_ = 0;
    kind_ = 0;
}
