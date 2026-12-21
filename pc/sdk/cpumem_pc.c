// Dragon Quest V (PC build): portable C for the ARM assembly functions of
// libs/NitroSDK/src/mi/cpumem.c (that file's asm bodies are under #ifndef DQ5_PC).
// Each function does what its ARM code does, access for access where it matters
// (MI_CpuCopyU8 reads ahead the way the ARM code does, so an overlapping copy gives
// the DS's result). Counts are in bytes. The swp/swpb atomic swaps are plain stores.
#include <nitro/types.h>

/* Fills count bytes at dest with the halfword value (count compared signed, as the ARM code does). */
void MI_CpuFillU16(u16 value, u16* dest, u32 count)
{
    s32 i;

    for (i = 0; i < (s32)count; i += 2) {
        *(u16*)((u8*)dest + i) = value;
    }
}

/* Copies count bytes, a halfword at a time, forwards. */
void MI_CpuCopyU16(const u16* src, u16* dest, u32 count)
{
    s32 i;

    for (i = 0; i < (s32)count; i += 2) {
        *(u16*)((u8*)dest + i) = *(const u16*)((const u8*)src + i);
    }
}

/* Fills count bytes at dest with the word value (a word at a time: an odd tail is rounded up to a word). */
void func_0206785c(u32 value, u32* dest, u32 count)
{
    u8* end = (u8*)dest + count;

    while ((u8*)dest < end) {
        *dest++ = value;
    }
}

/* Copies count bytes, a word at a time, forwards (an odd tail is rounded up to a word). */
void MI_CpuCopyU32(const u32* src, u32* dest, u32 count)
{
    u8* end = (u8*)dest + count;

    while ((u8*)dest < end) {
        *dest++ = *src++;
    }
}

/* Writes count bytes of src, a word at a time, to the one word at dest (a FIFO register). */
void MI_CpuFillFromSrc(const u32* src, volatile u32* dest, u32 count)
{
    const u8* end = (const u8*)src + count;

    if ((u32)dest == 0x04000400) {  /* the geometry FIFO: the words are commands for the PC's engine */
        PC_GxFifo(src, (count + 3) / 4);
        return;
    }
    while ((const u8*)src < end) {
        *dest = *src++;  /* every word is written, as to the DS's register */
    }
}

/* Fills count bytes at dest with the word value: 32-byte blocks, then words (tail rounded up to a word). */
void MI_CpuFill(u32 value, void* dest, u32 count)
{
    u32* d = (u32*)dest;
    u8* end = (u8*)dest + count;
    u8* blockEnd = (u8*)dest + (count >> 5 << 5);

    while ((u8*)d < blockEnd) {
        d[0] = value;
        d[1] = value;
        d[2] = value;
        d[3] = value;
        d[4] = value;
        d[5] = value;
        d[6] = value;
        d[7] = value;
        d += 8;
    }
    while ((u8*)d < end) {
        *d++ = value;
    }
}

/* Copies count bytes forwards: 32-byte blocks (all eight words read before they are written), then words. */
void MI_CpuCopy(const u32* src, u32* dest, u32 count)
{
    u8* end = (u8*)dest + count;
    u8* blockEnd = (u8*)dest + (count >> 5 << 5);

    while ((u8*)dest < blockEnd) {
        u32 w0 = src[0], w1 = src[1], w2 = src[2], w3 = src[3];
        u32 w4 = src[4], w5 = src[5], w6 = src[6], w7 = src[7];

        dest[0] = w0;
        dest[1] = w1;
        dest[2] = w2;
        dest[3] = w3;
        dest[4] = w4;
        dest[5] = w5;
        dest[6] = w6;
        dest[7] = w7;
        src += 8;
        dest += 8;
    }
    while ((u8*)dest < end) {
        *dest++ = *src++;
    }
}

/* Copies 3 words, all read before any is written (one ldmia/stmia pair). */
static void Copy3Words(const u32* src, u32* dest)
{
    u32 w0 = src[0];
    u32 w1 = src[1];
    u32 w2 = src[2];

    dest[0] = w0;
    dest[1] = w1;
    dest[2] = w2;
}

/* Copies 32 bytes (3 + 3 + 2 words). */
void func_02067924(const u32* src, u32* dest)
{
    u32 w0, w1;

    Copy3Words(src, dest);
    Copy3Words(src + 3, dest + 3);
    w0 = src[6];
    w1 = src[7];
    dest[6] = w0;
    dest[7] = w1;
}

/* Copies 36 bytes (MI_Copy36B). */
void func_02067940(const u32* src, u32* dest)
{
    Copy3Words(src, dest);
    Copy3Words(src + 3, dest + 3);
    Copy3Words(src + 6, dest + 6);
}

/* Copies 48 bytes. */
void MI_CpuCopy48(const u32* src, u32* dest)
{
    Copy3Words(src, dest);
    Copy3Words(src + 3, dest + 3);
    Copy3Words(src + 6, dest + 6);
    Copy3Words(src + 9, dest + 9);
}

/* Copies 64 bytes (4 x 3 words, then the last 4 words read together). */
void MI_CpuCopy64(const u32* src, u32* dest)
{
    u32 w0, w1, w2, w3;

    MI_CpuCopy48(src, dest);
    w0 = src[12];
    w1 = src[13];
    w2 = src[14];
    w3 = src[15];
    dest[12] = w0;
    dest[13] = w1;
    dest[14] = w2;
    dest[15] = w3;
}

/* Fills count bytes at dest with value (the ARM code writes halfwords and words, keeping the
   neighbouring byte of an odd start or end: the bytes written are the same as a byte fill). */
void MI_CpuSet(void* dest, u8 value, u32 count)
{
    u8* d = (u8*)dest;

    while (count != 0) {
        *d++ = value;
        count--;
    }
}

#define LD16(p)    (*(const u16*)(p))
#define ST16(p, v) (*(u16*)(p) = (u16)(v))
#define LD32(p)    (*(const u32*)(p))
#define ST32(p, v) (*(u32*)(p) = (u32)(v))

/* Copies count bytes forwards with halfword and word accesses (the DS's VRAM takes no byte
   writes). Written access for access after the ARM code: where source and destination differ in
   alignment it reads one halfword ahead, which decides the result of an overlapping copy. */
void MI_CpuCopyU8(const void* src, void* dest, u32 count)
{
    const u8* s = (const u8*)src;
    u8* d = (u8*)dest;
    u32 lo, hi, x, end;

    if (count == 0) {
        return;
    }

    /* odd destination: complete the halfword at dest - 1 */
    if ((u32)d & 1) {
        lo = LD16(d - 1) & 0xff;
        if ((u32)s & 1) {
            hi = LD16(s - 1) >> 8;
        } else {
            hi = LD16(s);
        }
        ST16(d - 1, lo | (hi << 8));
        s++;
        d++;
        if (--count == 0) {
            return;
        }
    }

    /* the destination is even here */
    x = (u32)d ^ (u32)s;
    if (x & 1) {
        /* odd source: build each halfword from two source halfwords */
        s = (const u8*)((u32)s & ~1u);
        hi = LD16(s) >> 8;
        s += 2;
        if (count >= 2) {
            do {
                x = hi | ((u32)LD16(s) << 8);
                s += 2;
                ST16(d, x);
                d += 2;
                hi = x >> 16;
                count -= 2;
            } while (count >= 2);
        }
        if (count & 1) {
            ST16(d, (LD16(d) & 0xff00) | hi);
        }
        return;
    }

    if (x & 2) {
        /* same halfword alignment, different word alignment: halfwords */
        end = count & ~1u;
        if (end != 0) {
            count -= end;
            end += (u32)d;
            do {
                ST16(d, LD16(s));
                s += 2;
                d += 2;
            } while ((u32)d < end);
        }
    } else if (count >= 2) {
        /* same word alignment */
        if ((u32)d & 2) {
            ST16(d, LD16(s));
            s += 2;
            d += 2;
            count -= 2;
            if (count == 0) {
                return;
            }
        }
        end = count & ~3u;
        if (end != 0) {
            count -= end;
            end += (u32)d;
            do {
                ST32(d, LD32(s));
                s += 4;
                d += 4;
            } while ((u32)d < end);
        }
        if (count & 2) {
            ST16(d, LD16(s));
            s += 2;
            d += 2;
        }
    }

    /* last byte */
    if (count & 1) {
        ST16(d, (LD16(d) & 0xff00) | (LD16(s) & 0xff));
    }
}

/* Clears 24 bytes. */
void MI_CpuClear24(u32* dest)
{
    dest[0] = 0;
    dest[1] = 0;
    dest[2] = 0;
    dest[3] = 0;
    dest[4] = 0;
    dest[5] = 0;
}

/* Swaps value with *addr (swp on the DS), returns the old value. */
u32 func_02067b80(u32 value, u32* addr)
{
    u32 old = *addr;

    *addr = value;
    return old;
}
