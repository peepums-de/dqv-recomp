// Dragon Quest V: from DQIV-DECOMP's libs/MSL/src/arith.c (unchanged)
#include <arith.h>

int abs(int n) {
    if (n < 0) {
        return -n;
    }
    return n;
}
