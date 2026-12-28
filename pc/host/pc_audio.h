// PC host: sound out (audio.cpp)
#pragma once
#include "pc_host.h"

namespace pcaudio {
bool init();
void mute(bool on);          // silent, the driver running on (the window in the background)
bool muted();
void frame(double seconds);  // the game's time passed: the driver runs, its sound is queued
}  // namespace pcaudio
