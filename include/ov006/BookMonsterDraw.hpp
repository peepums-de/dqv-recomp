#pragma once
#include <globaldefs.h>
#include "main/cmn/CommonEffectResource.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/GameMonster.hpp"
#include "main/object/PaletteAnimationObject.hpp"
#include "main/param/MonsterAnim.hpp"
#include "main/param/Param.hpp"
#include "main/data/LevelData.hpp"
#include "ov006/BookEffectGroup.hpp"

struct BookSystem;

// monster shown in the monster book, with its attack animations/effects
// (DQV's layout: its record from MonsterLevelData, each animation once)
struct BookMonsterDraw {
    MonsterDataRecord* monster_;                // 0x0000
    int actionIndex_;                           // 0x0004
    int defaultAnimation_;                      // 0x0008
    int counter_;                               // 0x000C
    BookSystem* system_;                        // 0x0010 DS-only
    GameMonster character_;                     // 0x0014
    DataObject dataObject_;                     // 0x0F2C palette animation file
    PaletteAnimationObject paletteAnim_;        // 0x0F3C DS-only
    book::BookEffectGroup effect_;              // 0x0F5C
    cmn::CommonEffectResource resource_;        // 0x1350
    int wait_;                                  // 0x1BC0
    int effectID_;                              // 0x1BC4
    unsigned short anims_[6];                   // 0x1BC8  DQV: the actions' animations, each once
    unsigned short actions_[6];                 // 0x1BD4  DQV: their actions
    int actionCount_;                           // 0x1BE0  DQV

    BookMonsterDraw();
    ~BookMonsterDraw();
    static BookMonsterDraw* getSingleton();
    void initialize();
    void terminate();
    void setup(int index);
    static void setCamera(dss::Camera* camera); // DQV
    void cleanup();
    void execute();
    void draw();
    void startAnimation(int animIndex);
    bool isActivate();
    void setPaletteAnim(int animNo);
    void setupEffect(int index);
    void cleanupEffect();
    int getAnimData(unsigned short monster, unsigned short action, unsigned short anim);    // DQV (DQIV: param::MonsterAnim::getAnimData)
};
