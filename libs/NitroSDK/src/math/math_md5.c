// Dragon Quest V: the MD5 used by MATH_CalcMD5 (0x0208A920); DQIV did not have it
// linked. Reconstructed from DQV's code at 0x020720B0 (the SDK's MATH_MD5* in
// another shape: the transform walks the constant table and a word-order
// table, and takes the context).
#pragma thumb on
#include <nitro/types.h>
#include <nitro/mi/cpumem.h>

typedef struct UnkMd5Context {
    /* 0x00 */ u32 state[4];
    /* 0x10 */ u64 count;
    /* 0x18 */ u8  buffer[64];
} UnkMd5Context;

/* one padding byte, padded to a word so the tables below stay aligned */
static u8 data_0209c210[4] = { 0x80 };

/* message-word order for rounds 2..4 */
static u32 data_0209c214[48] = {
    0x01, 0x06, 0x0b, 0x00, 0x05, 0x0a, 0x0f, 0x04,
    0x09, 0x0e, 0x03, 0x08, 0x0d, 0x02, 0x07, 0x0c,
    0x05, 0x08, 0x0b, 0x0e, 0x01, 0x04, 0x07, 0x0a,
    0x0d, 0x00, 0x03, 0x06, 0x09, 0x0c, 0x0f, 0x02,
    0x00, 0x07, 0x0e, 0x05, 0x0c, 0x03, 0x0a, 0x01,
    0x08, 0x0f, 0x06, 0x0d, 0x04, 0x0b, 0x02, 0x09,
};

static u32 data_0209c2d4[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
    0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
    0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
    0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
    0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
    0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};

#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

/* one round step: the constant and the message word are read before the sum */
#define STEP(f, a, b, c, d, w, s)                                       \
    {                                                                   \
        u32 kk = *k++;                                                  \
        u32 xx = (w);                                                   \
        (a) = ROTL((a) + f((b), (c), (d)) + xx + kk, (s)) + (b);        \
    }

void func_020721e4(UnkMd5Context* context);

void MATH_MD5Init(UnkMd5Context* context) {
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->count    = 0;
}

void MATH_MD5Update(UnkMd5Context* context, const void* data, u32 len) {
    u32 index = (u32)context->count & 0x3f;
    u32 partLen;

    context->count += len;

    partLen = 0x40 - index;
    if (partLen > len) {
        if (len != 0) {
            MI_CpuCopyU8(data, context->buffer + index, len);
        }
    } else {
        const u8* src;

        MI_CpuCopyU8(data, context->buffer + index, partLen);
        func_020721e4(context);

        src = (const u8*)data + partLen;
        len -= partLen;

        {
            s32 blocks = (s32)(len >> 6);
            while (blocks > 0) {
                MI_CpuCopyU8(src, context->buffer, 0x40);
                src += 0x40;
                func_020721e4(context);
                blocks--;
            }
        }

        len &= 0x3f;
        if (len != 0) {
            MI_CpuCopyU8(src, context->buffer, len);
        }
    }
}

void MATH_MD5GetHash(void* digest, UnkMd5Context* context) {
    u64 bits = context->count << 3;
    u32 low  = (u32)bits;
    u32 high = (u32)(bits >> 32);
    s32 index;
    u32 len;

    MATH_MD5Update(context, data_0209c210, 1);

    index = (s32)(context->count & 0x3f);
    len   = 0x40 - index;
    if (len < 8) {
        MI_CpuSet(context->buffer + index, 0, len);
        func_020721e4(context);
        index = 0;
        len   = 0x40;
    }
    if (len > 8) {
        MI_CpuSet(context->buffer + index, 0, len - 8);
    }

    ((u32*)context->buffer)[14] = low;
    ((u32*)context->buffer)[15] = high;
    func_020721e4(context);

    MI_CpuCopyU8(context, digest, 0x10);
    MI_CpuSet(context, 0, sizeof(*context));
}

void func_020721e4(UnkMd5Context* context) {
    u32  a = context->state[0];
    u32  b = context->state[1];
    u32  c = context->state[2];
    u32  d = context->state[3];
    u32* x = (u32*)context->buffer;
    u32* p = x;
    u32* m;
    u32* k = data_0209c2d4;
    int  i;

    for (i = 0; i < 4; i++) {
        STEP(F, a, b, c, d, *p++, 7);
        STEP(F, d, a, b, c, *p++, 12);
        STEP(F, c, d, a, b, *p++, 17);
        STEP(F, b, c, d, a, *p++, 22);
    }
    m = data_0209c214;
    for (i = 0; i < 4; i++) {
        STEP(G, a, b, c, d, x[*m++], 5);
        STEP(G, d, a, b, c, x[*m++], 9);
        STEP(G, c, d, a, b, x[*m++], 14);
        STEP(G, b, c, d, a, x[*m++], 20);
    }
    for (i = 0; i < 4; i++) {
        STEP(H, a, b, c, d, x[*m++], 4);
        STEP(H, d, a, b, c, x[*m++], 11);
        STEP(H, c, d, a, b, x[*m++], 16);
        STEP(H, b, c, d, a, x[*m++], 23);
    }
    for (i = 0; i < 4; i++) {
        STEP(I, a, b, c, d, x[*m++], 6);
        STEP(I, d, a, b, c, x[*m++], 10);
        STEP(I, c, d, a, b, x[*m++], 15);
        STEP(I, b, c, d, a, x[*m++], 21);
    }

    context->state[0] += a;
    context->state[1] += b;
    context->state[2] += c;
    context->state[3] += d;
}
#pragma thumb reset
