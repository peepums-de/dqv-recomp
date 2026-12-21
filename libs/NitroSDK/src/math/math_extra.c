// Dragon Quest V: three SDK helpers that DQV's link placed together at
// 0x0208a8b0, between fx_atan.c and math.c. The empty function is DQIV's
// gx.c stub (DQV's is not in gx.c); MATH_CountLeadingZeros is the count-leading-zeros
// helper that g2d_charcanvas.c calls.
#include <nitro/types.h>

/* DQIV's gx.c has this empty stub; DQV's link puts it here. */
void func_0206366c(void) {
}

/* Fixed-point 32 x 64 multiply: the high word of v64c * v32, rounded. */
s32 FX_Mul32x64c(s32 v32, s64 v64c) {
    s64 tmp = v64c * v32 + 0x80000000LL;
    return (s32)(tmp >> 32);
}

/* Number of leading zero bits (MATH_CountLeadingZeros). */
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm u32 MATH_CountLeadingZeros(register u32 x) {
    clz r0, r0
    bx lr
}
#endif
