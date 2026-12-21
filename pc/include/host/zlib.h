// PC build: the two zlib calls the Thor runtime's gx3d.cpp uses (its saved
// area maps), as the zlib format with stored (uncompressed) blocks.
#pragma once
#include <cstring>
typedef unsigned long uLongf;
typedef unsigned long uLong;
typedef unsigned char Bytef;
#define Z_OK 0
#define Z_BUF_ERROR (-5)
#define Z_DATA_ERROR (-3)
inline uLong compressBound(uLong n) { return n + (n / 65535 + 1) * 5 + 6; }
inline unsigned pc_adler32(const unsigned char* p, uLong n) {
    unsigned a = 1, b = 0;
    for (uLong i = 0; i < n; i++) { a = (a + p[i]) % 65521; b = (b + a) % 65521; }
    return (b << 16) | a;
}
inline int compress2(Bytef* dst, uLongf* dn, const Bytef* src, uLong n, int) {
    if (*dn < compressBound(n)) return Z_BUF_ERROR;
    Bytef* o = dst;
    *o++ = 0x78; *o++ = 0x01;
    uLong left = n;
    do {
        unsigned len = left > 65535 ? 65535 : static_cast<unsigned>(left);
        left -= len;
        *o++ = left ? 0 : 1;
        *o++ = len & 255; *o++ = len >> 8; *o++ = ~len & 255; *o++ = (~len >> 8) & 255;
        memcpy(o, src, len); o += len; src += len;
    } while (left);
    unsigned ad = pc_adler32(src - n, n);
    *o++ = ad >> 24; *o++ = ad >> 16; *o++ = ad >> 8; *o++ = ad;
    *dn = static_cast<uLongf>(o - dst);
    return Z_OK;
}
inline int uncompress(Bytef* dst, uLongf* dn, const Bytef* src, uLong n) {  // stored blocks only
    const Bytef* e = src + n;
    if (n < 2) return Z_DATA_ERROR;
    src += 2;
    uLongf out = 0;
    for (;;) {
        if (src + 5 > e || (*src & 6) != 0) return Z_DATA_ERROR;
        bool last = *src & 1;
        unsigned len = src[1] | src[2] << 8;
        src += 5;
        if (src + len > e || out + len > *dn) return Z_DATA_ERROR;
        memcpy(dst + out, src, len); out += len; src += len;
        if (last) break;
    }
    *dn = out;
    return Z_OK;
}
