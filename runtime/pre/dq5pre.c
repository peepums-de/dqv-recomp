// libdq5pre.so: loaded by MainActivity just before libdq5.so. It loads
// libdq5.so itself, at an address outside the game's message numbers
// (runtime/pre/clear_of_messages.h says why), and MainActivity's
// System.loadLibrary("dq5") then finds it already loaded.
//
// (A first try reserved the message windows before the library loaded and
// let Android place it: what Android held there for a moment, it let go
// later, and the library could still land across 0xE0000000.)
#include <android/dlext.h>
#include <android/log.h>
#include <dlfcn.h>
#include <jni.h>
#include <link.h>

#include "clear_of_messages.h"

// the library's span, with room (7.7 MB in 2026-11): the linker refuses a
// smaller one, and libdq5.so then loads where Android puts it
#define DQ5_LIB_SPACE (64u << 20)

static int find_dq5(struct dl_phdr_info* info, size_t size, void* out)
{
    (void)size;
    const char* name = info->dlpi_name;
    size_t n = 0;
    while (name && name[n]) n++;
    if (n < 9 || __builtin_memcmp(name + n - 9, "libdq5.so", 9) != 0) return 0;
    uintptr_t lo = ~(uintptr_t)0, hi = 0;
    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* ph = &info->dlpi_phdr[i];
        if (ph->p_type != PT_LOAD) continue;
        uintptr_t a = info->dlpi_addr + ph->p_vaddr;
        if (a < lo) lo = a;
        if (a + ph->p_memsz > hi) hi = a + ph->p_memsz;
    }
    ((uintptr_t*)out)[0] = lo;
    ((uintptr_t*)out)[1] = hi;
    return 1;
}

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved)
{
    (void)vm;
    (void)reserved;
    void* at = dq5_map_clear_of_messages(DQ5_LIB_SPACE, PROT_NONE);
    if (at == MAP_FAILED) {
        __android_log_print(ANDROID_LOG_WARN, "DQ5", "dq5pre: no room for libdq5.so clear of the message numbers");
        return JNI_VERSION_1_6;
    }
    android_dlextinfo info = {0};
    info.flags = ANDROID_DLEXT_RESERVED_ADDRESS;
    info.reserved_addr = at;
    info.reserved_size = DQ5_LIB_SPACE;
    void* lib = android_dlopen_ext("libdq5.so", RTLD_NOW, &info);
    if (!lib) {
        __android_log_print(ANDROID_LOG_WARN, "DQ5", "dq5pre: libdq5.so not loaded at %p: %s", at, dlerror());
        munmap(at, DQ5_LIB_SPACE);
        return JNI_VERSION_1_6;
    }
    uintptr_t span[2] = {0, 0};
    dl_iterate_phdr(find_dq5, span);
    __android_log_print(ANDROID_LOG_INFO, "DQ5", "dq5pre: libdq5.so at %08x-%08x, clear of the message numbers",
                        (unsigned)span[0], (unsigned)span[1]);
    return JNI_VERSION_1_6;
}
