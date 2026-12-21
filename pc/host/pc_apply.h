// PC host: settings to the runtime, per-frame runtime calls, rumble (apply.cpp)
#pragma once
#include "pc_host.h"
#include "pc_input.h"

namespace pcapply {
void settings();  // after a setting changed (and at start)
// once a frame (every frame, shown or not): the battle speed keys, run,
// zoom, the runtime's frame work, rumble; returns n: every n-th frame is shown
int frame(const pcinput::State& in);
bool dof();           // HD-2D depth of field
}  // namespace pcapply
