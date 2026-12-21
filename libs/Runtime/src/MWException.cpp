// Dragon Quest V: from DQIV-DECOMP's libs/Runtime/src/MWException.cpp (DQV's addresses in the names)
#pragma exceptions on
#pragma unsigned_char on
#include "runtime_internal.h"

// Both runtime handler slots are kept (config/eur/force_active.txt)

/* default terminate handler */
extern "C" void func_02007aa0(void) {
    abort();
}

/* default unexpected handler */
extern "C" void func_02007aac(void) {
    std::terminate();
}

/* current terminate handler */
std::terminate_handler data_02093414 = func_02007aa0;

/* current unexpected handler (its only user, std::unexpected, is not linked) */
std::unexpected_handler data_02093418 = func_02007aac;

namespace std {

    void terminate() {
        data_02093414();
    }

} // namespace std
