// Dragon Quest V: from DQIV-DECOMP's src/main/dss/ScreenPosition.cpp, changed to DQV's (Thumb; an on/off flag, the buffer of this frame)
// DQV: Thumb from the start (the Vector2<int> constructor of the header too)
#pragma thumb on
#include "main/dss/ScreenPosition.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/Camera.hpp"

int g_screenPositionEnabled;  // DQV: 0: positions not updated
static dss::Fix32Vector3 s_worldPosition[64];
static dss::Vector2<int> s_screenPosition[64][2];

THUMB void setWorldPosition(int index, dss::Fix32Vector3* position)
{
    s_worldPosition[index] = *position;
}

THUMB dss::Vector2<int>* getScreenPosition(int index)
{
    int buf = getDisplayFrame() & 1;
    return &s_screenPosition[index][buf];
}

THUMB void updateScreenPositions()
{
    if (g_screenPositionEnabled == 0) {
        return;
    }
    int buf = (getDisplayFrame() & 1) ? 1 : 0;  // DQIV: ? 0 : 1
    for (int i = 0; i < 64; i++) {
        if (func_0206dfcc(&s_worldPosition[i], &s_screenPosition[i][buf].vx, &s_screenPosition[i][buf].vy) == -1) {
            s_screenPosition[i][buf].vx = -1;
            s_screenPosition[i][buf].vy = -1;
        }
    }
}
