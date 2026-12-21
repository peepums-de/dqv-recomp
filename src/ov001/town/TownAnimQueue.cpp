// Dragon Quest V: not in DQIV. A map object's queue of up to four animations
// (TownStageManager keeps four of them: pushAnimQueue, restartAnimQueue,
// execAnimQueue).
#include "ov000/town/TownStageManager.hpp"

THUMB TownAnimQueue::TownAnimQueue()
{
    clear();
}

THUMB int TownAnimQueue::hasNext()
{
    int next = index_ + 1;
    if (next >= count_) {
        return 0;
    }
    if (anim_[next] != -1) {
        return 1;
    }
    return 0;
}

THUMB void TownAnimQueue::clear()
{
    for (int i = 0; i < 4; i++) {
        anim_[i] = -1;
    }
    uid_ = 0;
    index_ = -1;
    count_ = 0;
}

THUMB int TownAnimQueue::push(int anim)
{
    if (count_ >= 4) {
        return 0;
    }
    anim_[count_] = anim;
    count_++;
    return 1;
}

THUMB int TownAnimQueue::next()
{
    index_++;
    if (index_ >= count_) {
        return 0;
    }
    return anim_[index_];
}
