// The Thor's native build: integer division as the DS's routines do it
// (libs/Runtime/src/ll_div.s, _s32_div_f and _u32_div_f). The game's code is
// compiled without the CPU's divide instructions (tools/configure_thor.py), so
// each of its divisions calls these; this file is compiled with them.
// A zero divisor gives the dividend as the quotient and 0 as the remainder;
// so does INT_MIN / -1. The CPU's own instruction would give 0, and the
// game's code relies on the DS's result in places (docs/PC.md).
#include <climits>

extern "C" {

int __aeabi_idiv(int a, int b) {
    if (b == 0 || (b == -1 && a == INT_MIN)) return a;
    return a / b;
}

unsigned __aeabi_uidiv(unsigned a, unsigned b) { return b ? a / b : a; }

// the quotient in r0, the remainder in r1
unsigned long long __aeabi_idivmod(int a, int b) {
    if (b == 0 || (b == -1 && a == INT_MIN)) return static_cast<unsigned>(a);
    int q = a / b, r = a - q * b;
    return static_cast<unsigned long long>(static_cast<unsigned>(r)) << 32 | static_cast<unsigned>(q);
}

unsigned long long __aeabi_uidivmod(unsigned a, unsigned b) {
    if (b == 0) return a;
    unsigned q = a / b, r = a - q * b;
    return static_cast<unsigned long long>(r) << 32 | q;
}

}  // extern "C"
