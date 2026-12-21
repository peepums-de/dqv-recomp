// Dragon Quest V: DQIV-DECOMP's Encount::execThinning, checkScreenOver and setThinning
// (src/main/encount/Encount.cpp), in DQV an object of their own that also counts the
// monsters it takes out
#include "main/encount/EncountThinning.hpp"
#include "main/btl/MonsterData.hpp"

THUMB encount::EncountThinning::EncountThinning()
{
    thinCount_ = 0;
}

THUMB encount::EncountThinning::~EncountThinning()
{
}

THUMB void encount::EncountThinning::setup(int* monsterIndex, int* monsterCount)
{
    monsterIndex_ = monsterIndex;
    monsterCount_ = monsterCount;
}

THUMB void encount::EncountThinning::execThinning()
{
    for (int i = 0;; i++) {
        if (!checkScreenOver()) {
            break;
        }
        setThinning(i);
    }
}

THUMB bool encount::EncountThinning::checkScreenOver()
{
    int width_all = 0;
    for (int i = 0; i < 4; i++) {
        monsterGroupWidth_[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (monsterCount_[i] != 0) {
            int width = getMonsterWidthInt(monsterIndex_[i]);
            width_all += monsterCount_[i] * width;
            monsterGroupWidth_[i] += width;
        }
    }
    if (width_all >= 0x100) {
        return true;
    }
    return false;
}

THUMB void encount::EncountThinning::setThinning(int index)
{
    int maxIndex = -1;
    int max = 0;
    for (int i = 0; i < 4; i++) {
        if (monsterCount_[i] >= max) {
            max = monsterCount_[i];
            maxIndex = i;
        }
    }
    if (monsterCount_[maxIndex] >= 2) {
        monsterCount_[maxIndex]--;
        thinCount_++;
        return;
    }
    if (index >= 5 && monsterCount_[maxIndex] >= 1) {
        monsterCount_[maxIndex]--;
        thinCount_++;
    }
}
