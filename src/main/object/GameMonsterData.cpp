// Dragon Quest V: from DQIV-DECOMP's src/main/object/GameMonsterData.cpp, changed to DQV's
// (Thumb; the LinkList table given from outside: func_02058098; the caches can be emptied:
// func_02057e04, func_020580a4)
#pragma ipa file
#include "main/object/GameMonsterData.hpp"
#include "main/dss/DssUtils.hpp"

static short (*s_linkList)[2];

THUMB DataCache::DataCache()
{
    for (int i = 0; i < 4; i++) {
        indexArray_[i] = -1;
        referenceCount_[i] = 0;
    }
}

THUMB DataCache::~DataCache()
{
}

THUMB void DataCache::func_02057e04()
{
    for (int i = 0; i < 4; i++) {
        indexArray_[i] = -1;
        referenceCount_[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        cleanup(i);
    }
}

THUMB void DataCache::setup(int index)
{
    index_ = -1;
    for (int i = 0; i < 4; i++) {
        if (index == indexArray_[i]) {
            index_ = i;
            referenceCount_[i]++;
            break;
        }
    }
    if (index_ != -1) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (indexArray_[i] == -1) {
            index_ = i;
            indexArray_[i] = index;
            referenceCount_[i]++;
            setup();
            return;
        }
    }
}

THUMB void DataCache::cleanup(int index)
{
    for (int i = 0; i < 4; i++) {
        if (index == indexArray_[i] && --referenceCount_[i] == 0) {
            index_ = i;
            indexArray_[i] = -1;
            cleanup();
        }
    }
}

THUMB void DataCache::setFilePath(char* filePath)
{
    dss::strcpy_s(filePath_, 0x80, filePath);
}

THUMB void* DataCache::getAddr()
{
    if (index_ == -1) {
        return 0;
    }
    return data_[index_].getAddr();
}

THUMB void DataCache::setup()
{
    char path[0x80];
    dss::sprintf(path, filePath_, indexArray_[index_]);
    data_[index_].setup(path, 1, 1);
    unkfunc_020566a8(index_);
}

ARM void DataCache::unkfunc_020566a8(int index)
{
}

THUMB void DataCache::cleanup()
{
    unkfunc_020566d8(index_);
    data_[index_].cleanup();
}

ARM void DataCache::unkfunc_020566d8(int index)
{
}

THUMB void TextureDataCache::unkfunc_020566a8(int index)
{
    void* addr = data_[index].getAddr();
    ((TextureObject*)addr)->setupVram(1);
    dss::memcpy(&texture_[index_], addr, sizeof(TextureObject));
    data_[index_].cleanup();
}

THUMB void TextureDataCache::unkfunc_020566d8(int index)
{
    texture_[index].freeVram();
}

THUMB void* TextureDataCache::getAddr()
{
    return &texture_[index_];
}

ARM DSSACharacterData::DSSACharacterData()
{
}

ARM DSSACharacterData::~DSSACharacterData()
{
}

THUMB GameMonsterData::GameMonsterData()
{
    func_020580a4();
}

THUMB GameMonsterData::~GameMonsterData()
{
}

THUMB void func_02058098(short (*linkList)[2])
{
    s_linkList = linkList;
}

THUMB void GameMonsterData::func_020580a4()
{
    for (int i = 0; i < 4; i++) {
        dataIndex_[i] = -1;
        dssaIndexArray_[i] = -1;
        dssaReferenceCount_[i] = 0;
    }
    textureData_.func_02057e04();
    animationData_.func_02057e04();
}

THUMB DSSACharacterData* GameMonsterData::setup(int index)
{
    setupTexture(index);
    setupAnimation(index);
    setupDSSACharacterData(index);
    if (dssaIndex_ == -1) {
        return 0;
    }
    return &dssaCharacterData_[dssaIndex_];
}

THUMB void GameMonsterData::cleanup(int index)
{
    cleanupDSSACharacterData(index);
    cleanupTexture(index);
    cleanupAnimation(index);
}

THUMB void GameMonsterData::setupTexture(int index)
{
    textureData_.setFilePath("data/monster/m%03d.tex.lz");
    textureData_.setup(s_linkList[index][0]);
}

THUMB void GameMonsterData::cleanupTexture(int index)
{
    textureData_.cleanup(s_linkList[index][0]);
}

THUMB void GameMonsterData::setupAnimation(int index)
{
    animationData_.setFilePath("data/monster/m%03d.anm.lz");
    animationData_.setup(s_linkList[index][1]);
}

THUMB void GameMonsterData::cleanupAnimation(int index)
{
    animationData_.cleanup(s_linkList[index][1]);
}

THUMB void GameMonsterData::setupDSSACharacterData(int index)
{
    dssaIndex_ = -1;
    for (int i = 0; i < 4; i++) {
        if (index == dssaIndexArray_[i]) {
            dssaIndex_ = i;
            dssaReferenceCount_[i]++;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (dssaIndexArray_[i] == -1) {
            dssaIndexArray_[i] = index;
            dssaReferenceCount_[i]++;
            dssaCharacterData_[i].setup(textureData_.getAddr(), animationData_.getAddr());
            dssaIndex_ = i;
            return;
        }
    }
}

THUMB void GameMonsterData::cleanupDSSACharacterData(int index)
{
    for (int i = 0; i < 4; i++) {
        if (index == dssaIndexArray_[i]) {
            dssaReferenceCount_[i]--;
            if (dssaReferenceCount_[i] == 0) {
                dssaIndexArray_[i] = -1;
                dssaCharacterData_[i].cleanup();
            }
            return;
        }
    }
}
