// PC host: OpenGL (gl.cpp)
#pragma once
#include "pc_host.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <GLES3/gl32.h>

namespace pcgl {
#ifdef _WIN32
bool init(HWND wnd);  // a context current on this thread
#endif
void swap();
void swap_interval(int n);  // 1: swap() waits for the screen (V-sync), 0: not
unsigned compile(const char* vs, const char* fs);  // a program from two shaders
}  // namespace pcgl
