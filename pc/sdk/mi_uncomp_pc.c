// Dragon Quest V (PC build): portable C for the ARM assembly functions of
// libs/NitroSDK/src/mi/mi_uncomp.c (that file's asm bodies are under #ifndef DQ5_PC).
// The remaining size is a signed count, as in the ARM code: a block that runs past the
// size in the header is written out whole. The swpb byte writes are plain stores.
#include <nitro/types.h>

/* LZ77 decompression: src = compressed data with its 4-byte header, dest = output. DQV: also the
   extended format (header bits 0-3 not zero: lengths 0x11-0x110 and 0x111-0x10110 take one or two
   more bytes). */
void MI_UncompressLZ8(const void* src, void* dest)
{
    const u8* s = (const u8*)src;
    u8* d = (u8*)dest;
    u32 header = *(const u32*)s;
    s32 remaining = (s32)(header >> 8);
    BOOL extended = (header & 0xf) != 0;

    s += 4;
    while (remaining > 0) {
        u32 flags = *s++;
        int bit;

        for (bit = 0; bit < 8; bit++) {
            if (!(flags & 0x80)) {
                *d++ = *s++;
                remaining--;
            } else {
                u32 b = *s;
                s32 length;
                u32 offset;

                if (!extended) {
                    length = 3;
                } else if (b & 0xe0) {
                    length = 1;
                } else {
                    s++;
                    length = (b & 0xf) << 4;
                    if (b & 0x10) {
                        length <<= 8;
                        length += *s++ << 4;
                        length += 0x100;
                    }
                    length += 0x11;
                    b = *s;
                }
                length += b >> 4;
                s++;
                offset = (((b & 0xf) << 8) | *s++) + 1;
                remaining -= length;
                do {
                    *d = *(d - offset);
                    d++;
                } while (--length > 0);
            }
            if (remaining <= 0) {
                break;
            }
            flags <<= 1;
        }
    }
}

/* Shift left by n as the ARM's register shift does (n >= 32 gives 0). */
static u32 ShiftLeft(u32 x, u32 n)
{
    return n >= 32 ? 0 : x << n;
}

/* Huffman decompression (4- or 8-bit data; the tree follows the header, the bit stream is in
   little-endian words read from bit 31 down). */
void MI_UncompressHuffman(const void* src, void* dest)
{
    const u8* treeSize = (const u8*)src + 4;
    const u8* root = treeSize + 1;
    const u8* node = root;
    u32 dataBits = *(const u8*)src & 0xf;
    u32 codesPerWord = (dataBits & 7) + 4;
    s32 remaining = (s32)(*(const u32*)src >> 8);
    const u32* stream = (const u32*)(treeSize + (*treeSize + 1) * 2);
    u32* d = (u32*)dest;
    u32 out = 0;
    u32 codes = 0;

    while (remaining > 0) {
        u32 bits = *stream++;
        int i;

        for (i = 0; i < 32; i++) {
            u32 bit = bits >> 31;
            u32 leaf = ((u32)*node << bit) & 0x80;

            node = (const u8*)(((u32)node & ~1u) + ((*node & 0x3f) + 1) * 2 + bit);
            if (leaf) {
                out = (out >> dataBits) | ShiftLeft(*node, 32 - dataBits);
                node = root;
                codes++;
                if (codes == codesPerWord) {
                    *d++ = out;
                    remaining -= 4;
                    codes = 0;
                }
            }
            if (remaining <= 0) {
                break;
            }
            bits <<= 1;
        }
    }
}

/* Run-length decompression. */
void MI_UncompressRL8(const void* src, void* dest)
{
    const u8* s = (const u8*)src;
    u8* d = (u8*)dest;
    s32 remaining = (s32)(*(const u32*)s >> 8);

    s += 4;
    while (remaining > 0) {
        u32 flag = *s++;
        s32 length = flag & 0x7f;

        if (!(flag & 0x80)) {
            length += 1;
            remaining -= length;
            do {
                *d++ = *s++;
            } while (--length > 0);
        } else {
            u8 value;

            length += 3;
            remaining -= length;
            value = *s++;
            do {
                *d++ = value;
            } while (--length > 0);
        }
    }
}
