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
unsigned compile(const char* vs, const char* fs);  // a program from two shaders
}  // namespace pcgl
