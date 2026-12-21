#pragma once
#include "globaldefs.h"
#include "ov000/town/TownCharacter.hpp"

struct TownCharacterStorage {
    // DQV's counts and layout (from getContainer); 0xDE30 long
    static const int CHARACTER_MAX = 32;
    static const int MONSTER_MAX = 3;
    static const int MODEL_MAX = 1;
    static const int OBJECT_MAX = 10;
    static const int FUNITURE_MAX = 2;
    // DQV's container types (getContainer)
    enum {
        CONTAINER_CHARACTER = 1,
        CONTAINER_MONSTER = 2,
        CONTAINER_MODEL = 3,
        CONTAINER_OBJECT = 4,
        CONTAINER_FURNITURE = 5
    };

    int characterCount_;                                    // 0x0000
    int monsterCount_;                                      // 0x0004
    int modelCount_;                                        // 0x0008
    int objectCount_;                                       // 0x000C  DQV
    int spriteCount_;                                       // 0x0010
    int funitureCount_;                                     // 0x0014
    TownCharacterDraw normal_[CHARACTER_MAX];               // 0x0018  0x418 each
    TownMonsterDraw monster_[MONSTER_MAX];                  // 0x8318  0x1104 each
    TownModelDraw model_[MODEL_MAX];                        // 0xB624  0x474
    TownObjectDraw object_[OBJECT_MAX];                     // 0xBA98  0x348 each (DQV)
    TownCharacterFuniture funitureChara_[FUNITURE_MAX];     // 0xDB68  0x164 each

    TownCharacterStorage();
    ~TownCharacterStorage();
    void initialize();
    void terminate();
    TownCharacterBase* getContainer(int type);
    void restoreContainer(int type);
};
