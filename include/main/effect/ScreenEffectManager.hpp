#pragma once
#include <globaldefs.h>
#include "main/effect/ScreenEffect.hpp"
#include "main/effect/ScreenEffectRiremito.hpp"
#include "main/effect/ScreenEffectTravelDoor.hpp"

// runs the screen transition effects (mobile: Global::SetScreenEffect / IsScreenEffectEnd)
// DQV's layout: no type 2 effect, a frame count and an "active" flag
struct ScreenEffectManager {
    int type_;                                  // 0x00
    int count_;                                 // 0x04  DQV: frames since the effect started
    int step_;                                  // 0x08  the white flash's step
    int active_;                                // 0x0C  DQV
    int fadeIn_;                                // 0x10
    ScreenEffect* current_;                     // 0x14
    ScreenEffect base_;                         // 0x18
    ScreenEffectRanaruta effect5_;              // 0x38
    ScreenEffectRiremito effect6_;              // 0xA4
    ScreenEffectTravelDoor effect3_;            // 0x104
    ScreenEffectBattle effect4_;                // 0x134

    static int unk_020edc40;

    static ScreenEffectManager* getSingleton();
    ~ScreenEffectManager();
    void initialize();
    void execute();
    void draw();
    void terminate();
    void stopEffect();
    void startEffect(int type);
    bool isEffectDrawing();
    bool isEffectStarted();                     // DQV
    bool isEnd();                               // DQV: also restarts the field's animations
    void startWhiteFlash();
    void updateWhiteFlash();
};
extern ScreenEffectManager data_020c33b4;
