// Dragon Quest V (PC build): the ARM9 BIOS calls the game makes, which have no source on the DS
// (libs/NitroSDK/src/init/secure_area.s only has the swi stubs). Semantics from GBATEK
// ("BIOS Functions") and the ARM7 BIOS's code for the same calls (the owner's orig/biosnds7.rom).
#include <nitro/types.h>

#define BIOS_COUNT_MASK 0x001fffff  // bits 0-20: count (halfwords or words)
#define BIOS_FILL       (1 << 24)   // source is one value to fill with
#define BIOS_32BIT      (1 << 26)   // CpuSet: words, not halfwords

/* SWI 0x03: a delay loop. Nothing to wait for on the PC. */
void WaitByLoop(s32 count)
{
    (void)count;
}

/* SWI 0x0B: copies (or fills with the first unit of src) count halfwords, or words with bit 26.
   The addresses are taken down to the unit's alignment, as the hardware's accesses are. */
void CpuSet(const void* src, void* dest, u32 ctrl)
{
    u32 count = ctrl & BIOS_COUNT_MASK;
    u32 i;

    if (ctrl & BIOS_32BIT) {
        const u32* s = (const u32*)((u32)src & ~3u);
        u32* d = (u32*)((u32)dest & ~3u);

        if (ctrl & BIOS_FILL) {
            u32 value = *s;

            for (i = 0; i < count; i++) {
                d[i] = value;
            }
        } else {
            for (i = 0; i < count; i++) {
                d[i] = s[i];
            }
        }
    } else {
        const u16* s = (const u16*)((u32)src & ~1u);
        u16* d = (u16*)((u32)dest & ~1u);

        if (ctrl & BIOS_FILL) {
            u16 value = *s;

            for (i = 0; i < count; i++) {
                d[i] = value;
            }
        } else {
            for (i = 0; i < count; i++) {
                d[i] = s[i];
            }
        }
    }
}

/* SWI 0x0C: copies (or fills with the word at src) count words. The BIOS moves blocks of 8 words
   first and then the remaining words one at a time, so exactly count words are written (the
   ARM7 BIOS's code, orig/biosnds7.rom at 0x30e4, does so, and GBATEK notes that the NDS moves
   the words left after the 32-byte blocks one by one). Unlike the GBA's, it
   does not round the count up to 8: Coll.cpp copies 12 words (a polygon's 4 vertices) and must
   not overwrite the normal and flags it has just set. */
void CpuFastSet(const void* src, void* dest, u32 ctrl)
{
    u32 count = ctrl & BIOS_COUNT_MASK;
    const u32* s = (const u32*)((u32)src & ~3u);
    u32* d = (u32*)((u32)dest & ~3u);
    u32 i;

    if (ctrl & BIOS_FILL) {
        u32 value = *s;

        for (i = 0; i < count; i++) {
            d[i] = value;
        }
    } else {
        for (i = 0; i < count; i++) {
            d[i] = s[i];
        }
    }
}
