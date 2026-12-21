// Dragon Quest V (PC build): portable C for the ARM assembly function of
// libs/NitroSDK/src/math/math_extra.c (its asm body is under #ifndef DQ5_PC).
#include <nitro/types.h>

/* Number of leading zero bits (the ARM's clz: 32 for 0). */
u32 MATH_CountLeadingZeros(u32 x)
{
    u32 n = 0;

    if (x == 0) {
        return 32;
    }
    while (!(x & 0x80000000)) {
        x <<= 1;
        n++;
    }
    return n;
}
