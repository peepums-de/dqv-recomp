// Dragon Quest V (PC build): portable C for the ARM assembly function of
// libs/NitroSDK/src/mi/mi_uncomp_stream.c (its asm body is under #ifndef DQ5_PC).
#include <nitro/types.h>

/* The context of mi_uncomp_stream.c (set up by func_020708d4) */
typedef struct {
    u8* destp;      // 0x00
    s32 destCount;  // 0x04
    u32 tag;        // 0x08
    u16 unk_0c;     // 0x0c
    u8 unk_0e;      // 0x0e
    u8 bitstream;   // 0x0f
    u8 bitcount;    // 0x10
    u8 state;       // 0x11
    u8 flag;        // 0x12
} UncompContextLZ;

/* Streaming LZ77 decompression (DQV: the extended format when flag is set): decodes size bytes
   of src, which may end anywhere in a block; the state carries over to the next call. Returns the
   number of bytes still to write (the ARM code leaves it in r0; DssCore.cpp loops on it).

   state is how many bytes of a back reference's length/offset are still to read before the last
   (offset) byte: 3 = none read yet; tag collects them, (length << 4) | offset bits 8-11. */
s32 func_020708fc(UncompContextLZ* context, const u8* src, s32 size)
{
    u8* dest = context->destp;
    s32 count = context->destCount;
    u32 bits = context->bitstream;
    u32 bitcount = context->bitcount;
    s32 tag = (s32)context->tag;
    u32 state = context->state;
    u32 flag = context->flag;
    u32 offset;
    s32 length;

    for (;;) {
        if (count <= 0) {
            break;
        }
        if (bitcount == 0) {
            goto refill;
        }
    next_token:
        if (size == 0) {
            break;
        }
        if (!(bits & 0x80)) {
            *dest++ = *src++;
            count--;
            size--;
            goto next_bit;
        }
    backref:
        if (state == 0) {
            goto have_length;
        }
        if (flag != 1) {
            /* standard format: lengths 3-18 */
            tag = *src++ + 0x30;
            state = 0;
            goto read_length_done;
        }
        state--;
        if (state == 0) {
            tag += *src++;
            goto read_length_done;
        }
        if (state == 1) {
            tag += *src++ << 8;
            goto read_more;
        }
        /* first byte of an extended reference */
        tag = *src++;
        if (tag & 0xe0) {
            /* lengths 1-16 (byte >> 4 is 2-15) */
            tag += 0x10;
            state = 0;
            goto read_length_done;
        }
        if (tag & 0x10) {
            /* lengths 0x111-0x10110: two more bytes */
            tag = 0x1110 + ((tag & 0xf) << 16);
        } else {
            /* lengths 0x11-0x110: one more byte */
            tag = 0x110 + ((tag & 0xf) << 8);
            state = 1;
        }
    read_more:
        if (--size == 0) {
            break;
        }
        goto backref;
    read_length_done:
        if (--size == 0) {
            break;
        }
    have_length:
        offset = (((tag & 0xf) << 8) | *src++) + 1;
        state = 3;
        size--;
        length = tag >> 4;
        tag = 0;
        if (length != 0) {
            do {
                *dest = *(dest - offset);
                count--;
                dest++;
            } while (--length > 0);
        }
    next_bit:
        if (count == 0) {
            break;
        }
        bits <<= 1;
        if (--bitcount != 0) {
            goto next_token;
        }
    refill:
        if (size == 0) {
            break;
        }
        bits = *src++;
        bitcount = 8;
        size--;
    }

    context->destp = dest;
    context->destCount = count;
    context->bitstream = (u8)bits;
    context->bitcount = (u8)bitcount;
    context->tag = (u32)tag;
    context->state = (u8)state;
    context->flag = (u8)flag;
    return count;
}
