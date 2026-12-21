// Dragon Quest V (PC build): portable C for the ARM assembly of
// libs/NitroSDK/src/math/math_sha1_block.c (its asm bodies are under #ifndef DQ5_PC).
#include "../../libs/NitroSDK/src/math/math_internal.h"

/* func_020728a4: the 5 words the ARM code reads pc-relative from just before it (the byte-swap
   mask, then SHA-1's round constants). Nothing else reads them, so on the PC they are this
   file's own table. */
static const u32 s_Sha1Constants[5] = {0x00ff00ff, 0x5a827999, 0x6ed9eba1, 0x8f1bbcdc, 0xca62c1d6};

static u32 Rol(u32 x, int n)
{
    return (x << n) | (x >> (32 - n));
}

/* Reads a big-endian word. */
static u32 LoadBE32(const u8* p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

/* SHA-1 block transform: runs the 64-byte blocks at data through the hash state in
   context->unk_00. At least one block is processed; then len is taken down by 64 while it
   stays above 0 (signed). */
void func_020728b8(UnkSha1Context* context, const void* data, u32 len)
{
    const u8* p = (const u8*)data;
    s32 remaining = (s32)len;

    do {
        u32 w[80];
        u32 a = context->unk_00[0];
        u32 b = context->unk_00[1];
        u32 c = context->unk_00[2];
        u32 d = context->unk_00[3];
        u32 e = context->unk_00[4];
        int t;

        for (t = 0; t < 16; t++) {
            w[t] = LoadBE32(p);
            p += 4;
        }
        for (t = 16; t < 80; t++) {
            w[t] = Rol(w[t - 3] ^ w[t - 8] ^ w[t - 14] ^ w[t - 16], 1);
        }

        for (t = 0; t < 80; t++) {
            u32 f, k, temp;

            if (t < 20) {
                f = ((c ^ d) & b) ^ d;
                k = s_Sha1Constants[1];
            } else if (t < 40) {
                f = b ^ c ^ d;
                k = s_Sha1Constants[2];
            } else if (t < 60) {
                f = ((b | c) & d) | (b & c);
                k = s_Sha1Constants[3];
            } else {
                f = b ^ c ^ d;
                k = s_Sha1Constants[4];
            }
            temp = Rol(a, 5) + f + e + k + w[t];
            e = d;
            d = c;
            c = Rol(b, 30);
            b = a;
            a = temp;
        }

        context->unk_00[0] += a;
        context->unk_00[1] += b;
        context->unk_00[2] += c;
        context->unk_00[3] += d;
        context->unk_00[4] += e;
        remaining -= 64;
    } while (remaining > 0);
}
