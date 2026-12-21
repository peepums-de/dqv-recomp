// PC host: sound out (audio.cpp)
#pragma once
#include "pc_host.h"

namespace pcaudio {
bool init();
void frame(double seconds);  // the game's time passed: the driver runs, its sound is queued
}  // namespace pcaudio
