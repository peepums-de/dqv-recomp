// PC host: the OpenGL context (WGL, desktop OpenGL 4.3 compatibility
// profile, which takes the Thor runtime's GLSL ES 3.00 shaders) and the
// function loader behind pc/include/host/GLES3/gl32.h.
#include "pc_gl.h"
#include "pc_host.h"

#include "version.h"

#include <GL/wglext.h>

#define GL_PC_FUNCTION(name, type) extern "C" type pc_##name = nullptr;
#include "gl_functions.h"
#undef GL_PC_FUNCTION

namespace pcgl {
namespace {
HDC g_dc;
HGLRC g_rc;
PFNWGLSWAPINTERVALEXTPROC g_interval;

void* load(const char* name) {
    void* p = reinterpret_cast<void*>(wglGetProcAddress(name));
    if (p == nullptr || p == reinterpret_cast<void*>(1) || p == reinterpret_cast<void*>(2) ||
        p == reinterpret_cast<void*>(3) || p == reinterpret_cast<void*>(-1)) {
        static HMODULE gl = LoadLibraryA("opengl32.dll");
        p = reinterpret_cast<void*>(GetProcAddress(gl, name));
    }
    return p;
}
}  // namespace

bool init(HWND wnd) {
    g_dc = GetDC(wnd);
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    int pf = ChoosePixelFormat(g_dc, &pfd);
    if (!pf || !SetPixelFormat(g_dc, pf, &pfd)) return false;
    HGLRC tmp = wglCreateContext(g_dc);
    if (!tmp || !wglMakeCurrent(g_dc, tmp)) return false;
    auto create = reinterpret_cast<PFNWGLCREATECONTEXTATTRIBSARBPROC>(wglGetProcAddress("wglCreateContextAttribsARB"));
    if (create) {
        const int attribs[] = {WGL_CONTEXT_MAJOR_VERSION_ARB, 4, WGL_CONTEXT_MINOR_VERSION_ARB, 3,
                               WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB, 0};
        g_rc = create(g_dc, nullptr, attribs);
    }
    if (g_rc) {
        wglMakeCurrent(g_dc, g_rc);
        wglDeleteContext(tmp);
    } else {
        g_rc = tmp;
    }
#define GL_PC_FUNCTION(name, type) pc_##name = reinterpret_cast<type>(load(#name));
#include "gl_functions.h"
#undef GL_PC_FUNCTION
    g_interval = reinterpret_cast<PFNWGLSWAPINTERVALEXTPROC>(wglGetProcAddress("wglSwapIntervalEXT"));
    swap_interval(0);  // the frame pacer keeps the time (V-sync: window.cpp)
    pc_log("OpenGL: %s, %s", reinterpret_cast<const char*>(glGetString(GL_RENDERER)),
           reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    // the version really there: an old or missing driver, Remote Desktop or a virtual machine
    // gives less than was asked for, and the game would draw wrongly (docs/RELEASE.md 4.3)
    int major = 0, minor = 0;
    const char* have = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    if (!have || sscanf(have, "%d.%d", &major, &minor) != 2) major = minor = 0;
    if (test_env("DQV_OLD_GL")) major = 1, minor = 1;
    if (major * 10 + minor < 43 || !pc_glCreateShader) {
        const char* chip = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
        char why[480];
        snprintf(why, sizeof(why),
                 "The game needs OpenGL 4.3, and this PC offers %d.%d.\n\nGraphics found: %.100s\n\n"
                 "Install the newest driver from the maker of your graphics chip (Intel, AMD or NVIDIA), then start the "
                 "game again. It does not run over Remote Desktop or in most virtual machines.",
                 major, minor, chip ? chip : "unknown");
        pc_stop(why);
    }
    return true;
}

void swap() { SwapBuffers(g_dc); }

void swap_interval(int n) {
    static int s_now = -1;
    if (n == s_now || !g_interval) return;
    s_now = n;
    g_interval(n);
}

unsigned compile(const char* vs, const char* fs) {
    auto one = [](GLenum kind, const char* src) {
        GLuint s = glCreateShader(kind);
        glShaderSource(s, 1, &src, nullptr);
        glCompileShader(s);
        GLint ok = 0;
        glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[2048];
            glGetShaderInfoLog(s, sizeof(log), nullptr, log);
            pc_log("shader: %s", log);
        }
        return s;
    };
    GLuint p = glCreateProgram();
    glAttachShader(p, one(GL_VERTEX_SHADER, vs));
    glAttachShader(p, one(GL_FRAGMENT_SHADER, fs));
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        pc_log("program: %s", log);
    }
    return p;
}

}  // namespace pcgl
