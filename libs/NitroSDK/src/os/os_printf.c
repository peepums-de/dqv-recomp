// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_printf.c, compiled as Thumb as in DQV
// Must be built with mwccarm 2.0/sp1p2 (2.0/base and 2.0/sp1 also match): with sp1p5/sp1p6 the hoisted
// zero of the 64-bit `val != 0` loop test cannot be spilled, which changes the register allocation of func_02077b48.
#include "os_internal.h"
#pragma thumb on

// Output buffer of the formatter
typedef struct UnkPrintfDst {
    /* 0x00 */ u32   len;
    /* 0x04 */ char* cur;
    /* 0x08 */ char* base;
} UnkPrintfDst;

enum {
    FLAG_BLANK    = 0x0001,
    FLAG_PLUS     = 0x0002,
    FLAG_SHARP    = 0x0004,
    FLAG_MINUS    = 0x0008,
    FLAG_ZERO     = 0x0010,
    FLAG_L        = 0x0020,
    FLAG_H        = 0x0040,
    FLAG_LL       = 0x0080,
    FLAG_HH       = 0x0100,
    FLAG_UNSIGNED = 0x1000
};

u64 func_02005fe4(u64 a, u64 b); // unsigned 64-bit division

// Writes one character
void func_02077a6c(UnkPrintfDst* p, char c) {
    if (p->len > 0) {
        *p->cur = c;
        --p->len;
    }
    ++p->cur;
}

// Writes a character n times
void func_02077a9c(UnkPrintfDst* p, char c, s32 n) {
    if (n > 0) {
        u32 i;
        u32 k = p->len;
        if (k > n) {
            k = n;
        }
        for (i = 0; i < k; ++i) {
            p->cur[i] = c;
        }
        p->len -= k;
        p->cur += n;
    }
}

// Writes n characters of a string
void func_02077af0(UnkPrintfDst* p, const char* s, s32 n) {
    if (n > 0) {
        u32 i;
        u32 k = p->len;
        if (k > n) {
            k = n;
        }
        for (i = 0; i < k; ++i) {
            p->cur[i] = s[i];
        }
        p->len -= k;
        p->cur += n;
    }
}

// vsnprintf
s32 func_02077b48(char* dst, u32 len, const char* fmt, va_list vlist) {
    char         buf[24];
    int          n_buf;
    char         prefix[2];
    int          n_prefix;
    const char*  s = fmt;
    UnkPrintfDst str;

    str.len = len, str.cur = str.base = dst;

    while (*s) {
        if ((unsigned int)(((unsigned char)*s ^ 0x20) - 0xA1) < 0x3C) {
            // Shift-JIS lead byte
            func_02077a6c(&str, *s++);
            if (*s) {
                func_02077a6c(&str, *s++);
            }
        } else if (*s != '%') {
            func_02077a6c(&str, *s++);
        } else {
            int         flag = 0, width = 0, precision = -1, radix = 10;
            char        hex_char = 'a' - 10;
            const char* p_start  = s;

            for (;;) {
                switch (*++s) {
                    case '+':
                        if (s[-1] != ' ') {
                            break;
                        }
                        flag |= FLAG_PLUS;
                        continue;
                    case ' ':
                        flag |= FLAG_BLANK;
                        continue;
                    case '-':
                        flag |= FLAG_MINUS;
                        continue;
                    case '0':
                        flag |= FLAG_ZERO;
                        continue;
                }
                break;
            }
            if (*s == '*') {
                ++s, width = va_arg(vlist, int);
                if (width < 0) {
                    width = -width, flag |= FLAG_MINUS;
                }
            } else {
                while ((*s >= '0') && (*s <= '9')) {
                    width = (width * 10) + *s++ - '0';
                }
            }

            if (*s == '.') {
                ++s, precision = 0;
                if (*s == '*') {
                    ++s, precision = va_arg(vlist, int);
                    if (precision < 0) {
                        precision = -1;
                    }
                } else {
                    while ((*s >= '0') && (*s <= '9')) {
                        precision = (precision * 10) + *s++ - '0';
                    }
                }
            }

            switch (*s) {
                case 'h':
                    if (*++s != 'h') {
                        flag |= FLAG_H;
                    } else {
                        ++s, flag |= FLAG_HH;
                    }
                    break;
                case 'l':
                    if (*++s != 'l') {
                        flag |= FLAG_L;
                    } else {
                        ++s, flag |= FLAG_LL;
                    }
                    break;
            }

            switch (*s) {
                case 'd':
                case 'i':
                    goto put_integer;
                case 'o':
                    radix = 8;
                    flag |= FLAG_UNSIGNED;
                    goto put_integer;
                case 'u':
                    flag |= FLAG_UNSIGNED;
                    goto put_integer;
                case 'X':
                    hex_char = 'A' - 10;
                    goto put_hexadecimal;
                case 'x':
                    goto put_hexadecimal;
                case 'p':
                    flag |= FLAG_SHARP;
                    precision = 8;
                    goto put_hexadecimal;
                case 'c':
                    if (precision >= 0) {
                        goto put_invalid;
                    }
                    {
                        int c = va_arg(vlist, int);
                        width -= 1;
                        if (flag & FLAG_MINUS) {
                            func_02077a6c(&str, (char)c);
                            func_02077a9c(&str, ' ', width);
                        } else {
                            char pad = (char)((flag & FLAG_ZERO) ? '0' : ' ');
                            func_02077a9c(&str, pad, width);
                            func_02077a6c(&str, (char)c);
                        }
                        ++s;
                    }
                    break;
                case 's': {
                    int         n_buf = 0;
                    const char* p_buf = va_arg(vlist, const char*);
                    if (precision < 0) {
                        while (p_buf[n_buf]) {
                            ++n_buf;
                        }
                    } else {
                        while ((n_buf < precision) && p_buf[n_buf]) {
                            ++n_buf;
                        }
                    }
                    width -= n_buf;
                    if (flag & FLAG_MINUS) {
                        func_02077af0(&str, p_buf, n_buf);
                        func_02077a9c(&str, ' ', width);
                    } else {
                        char pad = (char)((flag & FLAG_ZERO) ? '0' : ' ');
                        func_02077a9c(&str, pad, width);
                        func_02077af0(&str, p_buf, n_buf);
                    }
                    ++s;
                } break;
                case 'n': {
                    int pos = str.cur - str.base;
                    if (flag & FLAG_HH) {
                        ;
                    } else if (flag & FLAG_H) {
                        *va_arg(vlist, signed short*) = (signed short)pos;
                    } else if (flag & FLAG_LL) {
                        *va_arg(vlist, u64*) = (u64)pos;
                    } else {
                        *va_arg(vlist, signed int*) = (signed int)pos;
                    }
                }
                    ++s;
                    break;
                case '%':
                    if (p_start + 1 != s) {
                        goto put_invalid;
                    }
                    func_02077a6c(&str, *s++);
                    break;
                default:
                    goto put_invalid;

                put_invalid:
                    func_02077af0(&str, p_start, s - p_start);
                    break;

                put_hexadecimal:
                    radix = 16;
                    flag |= FLAG_UNSIGNED;

                put_integer : {
                    u64 val  = 0;
                    n_prefix = 0;

                    if (flag & FLAG_MINUS) {
                        flag &= ~FLAG_ZERO;
                    }
                    if (precision < 0) {
                        precision = 1;
                    } else {
                        flag &= ~FLAG_ZERO;
                    }

                    if (flag & FLAG_UNSIGNED) {
                        if (flag & FLAG_HH) {
                            val = va_arg(vlist, unsigned char);
                        } else if (flag & FLAG_H) {
                            val = va_arg(vlist, unsigned short);
                        } else if (flag & FLAG_LL) {
                            val = va_arg(vlist, u64);
                        } else {
                            val = va_arg(vlist, unsigned long);
                        }
                        flag &= ~(FLAG_PLUS | FLAG_BLANK);
                        if (flag & FLAG_SHARP) {
                            if (radix == 16) {
                                if (val != 0) {
                                    prefix[0] = (char)(hex_char + (10 + 'x' - 'a'));
                                    prefix[1] = '0';
                                    n_prefix  = 2;
                                }
                            } else if (radix == 8) {
                                prefix[0] = '0';
                                n_prefix  = 1;
                            }
                        }
                    } else {
                        if (flag & FLAG_HH) {
                            val = va_arg(vlist, char);
                        } else if (flag & FLAG_H) {
                            val = va_arg(vlist, short);
                        } else if (flag & FLAG_LL) {
                            val = va_arg(vlist, u64);
                        } else {
                            val = va_arg(vlist, long);
                        }
                        if ((val >> 32) & 0x80000000) {
                            val       = ~val + 1;
                            prefix[0] = '-';
                            n_prefix  = 1;
                        } else {
                            if (val || precision) {
                                if (flag & FLAG_PLUS) {
                                    prefix[0] = '+';
                                    n_prefix  = 1;
                                } else if (flag & FLAG_BLANK) {
                                    prefix[0] = ' ';
                                    n_prefix  = 1;
                                }
                            }
                        }
                    }

                    n_buf = 0;
                    switch (radix) {
                        case 8:
                            while (val != 0) {
                                int d = (int)(val & 0x07);
                                val >>= 3;
                                buf[n_buf++] = (char)(d + '0');
                            }
                            break;
                        case 10:
                            if ((val >> 32) == 0) {
                                u32 v = (u32)val;
                                while (v != 0) {
                                    u32 r = v / 10;
                                    int d = (int)(v - (r * 10));
                                    v     = r;
                                    buf[n_buf++] = (char)(d + '0');
                                }
                            } else {
                                while (val != 0) {
                                    u64 r = val / 10;
                                    int d = (int)(val - (r * 10));
                                    val   = r;
                                    buf[n_buf++] = (char)(d + '0');
                                }
                            }
                            break;
                        case 16:
                            while (val != 0) {
                                int d = (int)(val & 0x0f);
                                val >>= 4;
                                buf[n_buf++] = (char)((d < 10) ? (d + '0') : (d + hex_char));
                            }
                            break;
                    }

                    if ((n_prefix > 0) && (prefix[0] == '0')) {
                        n_prefix     = 0;
                        buf[n_buf++] = '0';
                    }
                }
                    goto put_to_stream;

                put_to_stream : {
                    int n_pad = precision - n_buf;
                    if (flag & FLAG_ZERO) {
                        if (n_pad < width - n_buf - n_prefix) {
                            n_pad = width - n_buf - n_prefix;
                        }
                    }
                    if (n_pad > 0) {
                        width -= n_pad;
                    }
                    width -= n_prefix + n_buf;
                    if (!(flag & FLAG_MINUS)) {
                        func_02077a9c(&str, ' ', width);
                    }
                    while (n_prefix > 0) {
                        func_02077a6c(&str, prefix[--n_prefix]);
                    }
                    func_02077a9c(&str, '0', n_pad);
                    while (n_buf > 0) {
                        func_02077a6c(&str, buf[--n_buf]);
                    }
                    if (flag & FLAG_MINUS) {
                        func_02077a9c(&str, ' ', width);
                    }
                    ++s;
                } break;
            }
        }
    }

    if (str.len > 0) {
        *str.cur = '\0';
    } else if (len > 0) {
        *(str.base + len - 1) = '\0';
    }
    return str.cur - str.base;
}
#pragma thumb reset
