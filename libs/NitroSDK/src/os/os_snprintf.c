// Dragon Quest V: the public printf wrappers (OS_SNPrintf and OS_VSNPrintf in
// the SDK). The formatter itself, func_02077b48, is in os_printf.c.
#include <nitro/types.h>
#include <stdarg.h>
#pragma thumb on

extern s32 func_02077b48(char* dst, u32 len, const char* fmt, va_list vlist);

s32 OS_VSNPrintf(char* dst, u32 len, const char* fmt, va_list vlist);

s32 OS_SNPrintf(char* dst, u32 len, const char* fmt, ...) {
    va_list vlist;
    va_start(vlist, fmt);
    return OS_VSNPrintf(dst, len, fmt, vlist);
}

s32 OS_VSNPrintf(char* dst, u32 len, const char* fmt, va_list vlist) {
    return func_02077b48(dst, len, fmt, vlist);
}

#pragma thumb reset
