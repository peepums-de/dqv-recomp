// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/character/TownCharacterStorage.cpp, changed to DQV's
// DQV numbers the containers 1-5 and adds one for objects (TownObjectDraw).
#pragma ipa file
#include "ov000/town/TownCharacterStorage.hpp"

// ARM like the file's other inline copies: DQV has them first, before the
// storage's constructor that builds the array of them
TownCharacterFuniture::TownCharacterFuniture()
{
}

TownCharacterFuniture::~TownCharacterFuniture()
{
}

THUMB TownCharacterStorage::TownCharacterStorage()
{
}

THUMB TownCharacterStorage::~TownCharacterStorage()
{
}

THUMB void TownCharacterStorage::initialize()
{
    characterCount_ = 0;
    monsterCount_ = 0;
    modelCount_ = 0;
    objectCount_ = 0;
    funitureCount_ = 0;
}

THUMB void TownCharacterStorage::terminate()
{
}

THUMB TownCharacterBase* TownCharacterStorage::getContainer(int type)
{
    switch (type) {
    case CONTAINER_CHARACTER:
        characterCount_++;
        for (int i = 0; i < CHARACTER_MAX; i++) {
            if (normal_[i].data_.enable == 0) {
                return &normal_[i];
            }
        }
        break;
    case CONTAINER_MONSTER:
        monsterCount_++;
        for (int i = 0; i < MONSTER_MAX; i++) {
            if (monster_[i].data_.enable == 0) {
                return &monster_[i];
            }
        }
        break;
    case CONTAINER_MODEL:
        modelCount_++;
        for (int i = 0; i < MODEL_MAX; i++) {
            if (model_[i].data_.enable == 0) {
                return &model_[i];
            }
        }
        break;
    case CONTAINER_OBJECT:
        objectCount_++;
        for (int i = 0; i < OBJECT_MAX; i++) {
            if (object_[i].data_.enable == 0) {
                return &object_[i];
            }
        }
        break;
    case CONTAINER_FURNITURE:
        funitureCount_++;
        for (int i = 0; i < FUNITURE_MAX; i++) {
            if (funitureChara_[i].data_.enable == 0) {
                return &funitureChara_[i];
            }
        }
        break;
    }
    return 0;
}

THUMB void TownCharacterStorage::restoreContainer(int type)
{
    switch (type) {
    case CONTAINER_CHARACTER:
        characterCount_--;
        break;
    case CONTAINER_MONSTER:
        monsterCount_--;
        break;
    case CONTAINER_MODEL:
        modelCount_--;
        break;
    case CONTAINER_OBJECT:
        objectCount_--;
        break;
    case CONTAINER_FURNITURE:
        funitureCount_--;
        break;
    }
}
