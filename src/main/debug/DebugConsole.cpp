// Dragon Quest V: the debug console's print functions (main
// 0x02043430-0x0204358C) and three debug switches, ported from DQIV's.
// DQV has no updateDebugConsole here.
#include "main/debug/DebugConsole.hpp"
#include "main/dss/DssCore.hpp"

int g_debugConsolePrintEnabled;
int data_020f3258;
int data_020f3260;

ARM void clearDebugConsole(const char* title)
{
    g_DebugConsole.clearRect(0, 0, 0x20, 0x30);
    if (g_debugConsolePrintEnabled != 0) {
        debugConsolePrint(0, 0, title);
    }
}

ARM void debugConsolePrint(int x, int y, const char* str)
{
    if (g_debugConsolePrintEnabled != 0) {
        g_DebugConsole.printf(x, y, str);
    }
}

ARM void debugConsolePrintfIfEnabled(int x, int y, const char* fmt, ...)
{
    char out[0x21];
    char buf[0x200];
    va_list args;
    if (g_debugConsolePrintEnabled == 0) {
        return;
    }
    va_start(args, fmt);
    OS_VSNPrintf(buf, 0x1fe, fmt, args);
    int i = 0;
    while (buf[i] != '\0') {
        if (buf[i] < ' ') {
            out[i] = ' ';
        } else {
            out[i] = buf[i];
        }
        i++;
        if (i == 0x20) {
            break;
        }
    }
    out[i] = '\0';
    debugConsolePrint(x, y, out);
}
