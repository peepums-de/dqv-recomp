// Dragon Quest V (PC build): portable C for the ARM assembly function of
// libs/NitroSDK/src/math/math.c (its asm body is under #ifndef DQ5_PC).
#include <nitro/types.h>

typedef s32 (*UnkCompareFunc)(void *a, void *b);

u32 MATH_CountLeadingZeros(u32 x);

/* Swaps size bytes (the ARM code swaps words when size is a multiple of 4: same result). */
static void SwapElements(u8* a, u8* b, u32 size)
{
    u32 i;

    for (i = 0; i < size; i++) {
        u8 t = a[i];

        a[i] = b[i];
        b[i] = t;
    }
}

/* Non-recursive quicksort of num elements of the given size, written after the ARM code so the
   order of equal elements and the calls to compare are the DS's. Ranges [left, right] (pointers
   to the first and last element) are kept on an explicit stack: stackBuf, or one on the C stack
   when it is NULL (the ARM code takes (32 - clz(num)) * 8 bytes; the smaller part is always
   sorted first, so that is enough). */
void MATH_QSort(void *head, u32 num, u32 size, UnkCompareFunc compare, void *stackBuf)
{
    u8* localStack[64];
    u8** stack;
    u8** top;
    u32 sizeBits;

    if ((s32)num <= 1) {
        return;
    }
    stack = stackBuf != NULL ? (u8**)stackBuf : localStack;
    top = stack;
    *top++ = (u8*)head;
    *top++ = (u8*)head + (num - 1) * size;
    sizeBits = 32 - MATH_CountLeadingZeros(size);

    while (top != stack) {
        u8* right = top[-1];
        u8* left = top[-2];
        u8* l;
        u8* r;

        top -= 2;

        /* two elements */
        if ((u32)(right - left) == size) {
            if (compare(left, right) > 0) {
                SwapElements(left, right, size);
            }
            continue;
        }

        /* the pivot (the element about halfway) goes to the front */
        SwapElements(left + ((u32)(right - left) >> sizeBits) * size, left, size);

        l = left + size;
        r = right;
        for (;;) {
            while (l < right && compare(l, left) < 0) {
                l += size;
            }
            while (compare(r, left) > 0) {
                r -= size;
            }
            if (l >= r) {
                break;
            }
            SwapElements(l, r, size);
            l += size;
            r -= size;
            if (l > r) {
                break;
            }
        }
        SwapElements(left, r, size);

        /* push the larger part first, so the smaller one is sorted next */
        if (r - left > right - r) {
            if (left < r - size) {
                *top++ = left;
                *top++ = r - size;
            }
            if (r + size < right) {
                *top++ = r + size;
                *top++ = right;
            }
        } else {
            if (r + size < right) {
                *top++ = r + size;
                *top++ = right;
            }
            if (left < r - size) {
                *top++ = left;
                *top++ = r - size;
            }
        }
    }
}
