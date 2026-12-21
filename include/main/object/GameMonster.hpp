#pragma once
#include <globaldefs.h>
#include "main/dss/Position.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/DSSACharacter.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/dss/TextureObject.hpp"

struct GameMonster : DSSACharacter {
    int index_;                                 // 0xF10 (DQIV 0xD30)
    DSSACharacterData* dssaCharacterData_;      // 0xF14

    static GameMonsterData gameMonsterData_;

    GameMonster();
    ~GameMonster();
    void setup(int index);
    void cleanup();
    static void setupTexture(int index);
    static void cleanupTexture(int index);
    static void func_02057d1c();                // DQV: gameMonsterData_.func_020580a4
};

// DQV's town monsters and battle monsters use DSSACharacter itself (0xF10 long).
typedef DSSACharacter DqvGameMonster;
