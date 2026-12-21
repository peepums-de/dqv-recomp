// Dragon Quest V: from DQIV-DECOMP's src/main/object/GameMonster.cpp, changed to DQV's
// (Thumb; no getWidth; func_02057d1c)
#include "main/object/GameMonster.hpp"

GameMonsterData GameMonster::gameMonsterData_;

THUMB GameMonster::GameMonster()
{
    dssaCharacterData_ = NULL;
}

THUMB GameMonster::~GameMonster()
{
}

THUMB void GameMonster::setup(int index)
{
    index_ = index;
    dssaCharacterData_ = gameMonsterData_.setup(index_);
    void* texture = dssaCharacterData_->textureData_.getAddr();
    DSSACharacter::setupTexture((TextureObject*)texture, &dssaCharacterData_->animationData_);
}

THUMB void GameMonster::cleanup()
{
    DSSACharacter::cleanup();
    gameMonsterData_.cleanup(index_);
    dssaCharacterData_ = NULL;
}

THUMB void GameMonster::setupTexture(int index)
{
    gameMonsterData_.setupTexture(index);
}

THUMB void GameMonster::cleanupTexture(int index)
{
    gameMonsterData_.cleanupTexture(index);
}

THUMB void GameMonster::func_02057d1c()
{
    gameMonsterData_.func_020580a4();
}
