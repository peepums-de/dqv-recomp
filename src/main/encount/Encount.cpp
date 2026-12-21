// Dragon Quest V: from DQIV-DECOMP's src/main/encount/Encount.cpp, changed to DQV's.
// DQV reads a tile's monsters from its own records (Encount::Tile) instead of
// EncountParam, FormationIdManager and SpecialParty, finds the tile of a map
// or world map block through a member object, and does the thinning in
// EncountThinning. Chapters, the party count and the encounter items are gone.
#pragma ipa file
#include "main/encount/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"

THUMB encount::Encount::Encount()
    : tileId_(-1), timeZone_(TIME_ZONE_NONE), enable_(1), brewCount_(0)
{
}

THUMB encount::Encount* encount::Encount::getSingleton()
{
    static Encount encount;
    return &encount;
}

THUMB encount::Encount::~Encount()
{
}

THUMB void encount::Encount::unkfunc_dqv_02023b84(int a, int timeZone, int mapNo)
{
    unk_00 = a;
    landType_ = (LandType)8;
    timeZone_ = (TIME_ZONE)timeZone;
    lookup_.unkfunc_dqv_02036bc4(unk_00, mapNo);
    tileId_ = lookup_.tileId_;
    if (tileId_ != 0) {
        tile_.unkfunc_dqv_020350a0(tileId_, 1);
        countDown_.setup();
        countDown_.setLandType(landType_);
        countDown_.setTileIdRate(tile_.rate_);
        walkCount_ = 0;
        walkCount16_ = 0;
        brewCount_ = 0;
    }
}

THUMB void encount::Encount::unkfunc_dqv_02023bdc(int a, int timeZone)
{
    unk_00 = a;
    landType_ = (LandType)8;
    timeZone_ = (TIME_ZONE)timeZone;
    countDown_.setup();
    countDown_.setTileIdRate(3);
    walkCount_ = 0;
    walkCount16_ = 0;
    brewCount_ = 0;
}

THUMB void encount::Encount::execDungeon()
{
    if (isEncounted()) {
        exec();
        if (isEncountedNext() && brew()) {
            data_0209d6cc.acceptBattle();
        }
    }
}

THUMB void encount::Encount::unkfunc_dqv_02023c38()
{
    if (isEncounted()) {
        exec();
        if (isEncountedNext() && brew()) {
            data_0209d6cc.acceptBattle();
        }
    }
}

THUMB void encount::Encount::execWalk()
{
    walkCount_++;
    if (walkCount_ < WALK_COUNT) {
        return;
    }
    walkCount_ = 0;
    walkCount16_++;
    exec();
}

THUMB void encount::Encount::exec()
{
    if (enable_ == 0) {
        return;
    }
    if (brewCount_ > 2) {
        return;
    }
    // DQV tests enable_ a second time here
    if (enable_ == 0) {
        return;
    }
    if (!g_Stage.isEncount()) {
        return;
    }
    if (tileId_ == 0) {
        return;
    }
    if (tileId_ == -1) {
        return;
    }
    tile_.unkfunc_dqv_020350a0(tileId_, 1);
    countDown_.setTileIdRate(tile_.rate_);
    countDown_.setLandType(landType_);
    countDown_.exec();
    if (countDown_.counter_ < 0 || brewCount_ != 0) {
        if (brewCount_ == 0) {
            brewCount_ = 1;
        } else {
            brewCount_++;
        }
    }
}

THUMB int encount::Encount::unkfunc_dqv_02023d04()
{
    return tile_.unk_10;
}

THUMB int encount::Encount::isEncounted()
{
    if (brewCount_ == 1) {
        return 1;
    }
    return 0;
}

THUMB int encount::Encount::isEncountedNext()
{
    if (brewCount_ == 2) {
        return 1;
    }
    return 0;
}

THUMB void encount::Encount::unkfunc_dqv_02023d2c(int mode, LandType land, int x, int y)
{
    landType_ = land;
    lookup_.unkfunc_dqv_02036c08(unk_00, mode, land, x, y);
    tileId_ = lookup_.tileId_;
}

THUMB void encount::Encount::setTimeZone(TIME_ZONE timeZone)
{
}

THUMB bool encount::Encount::brew()
{
    if (tileId_ == 0) {
        return false;
    }
    tile_.unkfunc_dqv_020350e0(tileId_, timeZone_, 1);
    for (int i = 0; i < 4; i++) {
        monsterIndex_[i] = tile_.monsterIndex_[i];
        monsterCount_[i] = tile_.monsterCount_[i];
    }
    thinning_.setup(monsterIndex_, monsterCount_);
    thinning_.execThinning();
    setMonsterCountName();
    return true;
}

THUMB void encount::Encount::forceBrew(int tile)
{
    if (tile != -1) {
        setTileId(tile);
    }
    brew();
    data_0209d6cc.acceptBattle();
}

THUMB void encount::Encount::forceEventBrew(int tile)
{
    g_Stage.updateBattleMap();
    forceBrew(tile);
}

THUMB void encount::Encount::forceEncount()
{
    if (tileId_ != 0 && tileId_ != -1) {
        brewCount_ = 1;
    }
}

THUMB int encount::Encount::getEncountNumberType()
{
    int index[4] = {-1, -1, -1, -1};
    int count[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        count[i] = monsterCount_[i];
        if (count[i] != 0) {
            index[i] = monsterIndex_[i];
        }
    }
    if (index[0] != index[1] && index[1] != -1) {
        encountNumberIndex_ = 0xf6;
        return 2;
    }
    if ((index[0] == index[1] || index[0] == index[2] || index[0] == index[3])
        && count[0] + count[1] + count[2] + count[3] >= 1) {
        encountNumberIndex_ = index[0];
        return 1;
    }
    if (index[1] == -1 && count[0] >= 2) {
        encountNumberIndex_ = index[0];
        return 1;
    }
    if (index[1] == -1 && count[0] == 1) {
        encountNumberIndex_ = index[0];
        return 0;
    }
    return 2;
}

THUMB void encount::Encount::setMonsterCountName()
{
    int index[4] = {-1, -1, -1, -1};
    int count[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        if (index[0] == -1) {
            count[0] = monsterCount_[i];
            break;
        }
        if (index[0] == monsterIndex_[i]) {
            count[0] += monsterCount_[i];
            break;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (count[i] > 1) {
            encountCountType_[i] = 1;
        } else {
            encountCountType_[i] = 0;
        }
    }
}

THUMB bool encount::Encount::getMonsterCountName(int monsterIndex)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (monsterIndex == monsterIndex_[i]) {
            count += monsterCount_[i];
        }
    }
    if (count > 1) {
        return true;
    }
    return false;
}
