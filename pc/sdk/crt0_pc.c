// Dragon Quest V (PC build): portable C for an ARM assembly function of
// libs/NitroSDK/src/init/crt0.c (the PC build leaves that file out; the rest of the startup
// code has no meaning on the PC). MIi_UncompressBackward also unpacks the static module and
// the compressed overlays for the PC loader.
#include "../../libs/NitroSDK/src/init/crt0_local.h"

/* Parked 2026-11-05 (docs/REVIEW.md PC-1): nothing on the PC calls it (only crt0.c's startup
   code, which the PC build leaves out). Out of the build, kept for reference. */
#if 0
/* Fills size bytes at dst with the word value (a word at a time: an odd tail is rounded up to a word). */
void func_0200093c(unsigned long value, void* dst, unsigned long size)
{
    unsigned long* d = (unsigned long*)dst;
    unsigned char* end = (unsigned char*)dst + size;

    while ((unsigned char*)d < end) {
        *d++ = value;
    }
}
#endif

/* In-place backward LZ decompression (the "BLZ" format of the static module and the overlays).
   bottom = end of the compressed data. The two words before it give:
     bottom[-8]: bits 0-23 = length of the compressed part (from its start to bottom),
                 bits 24-31 = length of the footer (these words and padding) at its end;
     bottom[-4]: how much longer the data is once unpacked (it grows up from bottom).
   It is read from the end down: a flag byte, then 8 tokens from bit 7: a literal byte, or two
   bytes giving a length (top 4 bits + 3) and a distance (12 bits + 3) back up to output already
   written. The part before the compressed start is left as it is. */
void MIi_UncompressBackward(void* bottom)
{
    unsigned char* end = (unsigned char*)bottom;
    unsigned long info;
    unsigned char* src;
    unsigned char* srcStart;
    unsigned char* dst;

    if (bottom == 0) {
        return;
    }
    info = ((unsigned long*)end)[-2];
    dst = end + ((unsigned long*)end)[-1];
    src = end - (info >> 24);
    srcStart = end - (info & 0x00ffffff);

    while (src > srcStart) {
        unsigned int flags = *--src;
        int i;

        for (i = 0; i < 8; i++) {
            if (!(flags & 0x80)) {
                *--dst = *--src;
            } else {
                unsigned int hi = *--src;
                unsigned int lo = *--src;
                unsigned int disp = (((hi << 8) | lo) & 0x0fff) + 2;
                int n = (int)hi + 0x20;

                /* (hi >> 4) + 3 bytes, each from disp + 3 bytes above the one written */
                do {
                    unsigned char b = dst[disp];

                    *--dst = b;
                    n -= 0x10;
                } while (n >= 0);
            }
            if (src <= srcStart) {
                return;
            }
            flags <<= 1;
        }
    }
}
