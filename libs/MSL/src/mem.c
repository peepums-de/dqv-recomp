// Dragon Quest V: from DQIV-DECOMP's libs/MSL/src/mem.c; DQV has no memcmp
#include <mem_funcs.h>
#include <stddef.h>

void* memcpy(void* dst, const void* src, int n) {
    const char* p = (char*)src;
    char*       q = (char*)dst;

    for (n++; --n;) {
        *q++ = *p++;
    }

    return dst;
}

void* memset(void* dest, int val, int n) {
    __fill_mem(dest, val, n);
    return dest;
}

void* memchr(const void* src, int val, int n) {
    const unsigned char* p;

    unsigned int v = (val & 0xff);

    for (p = (unsigned char*)src, n++; --n;) {
        if (*p++ == v) {
            return ((void*)(p - 1));
        }
    }

    return NULL;
}
