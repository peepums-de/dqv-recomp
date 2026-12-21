// PC build: portable C for the functions of
// libs/NitroSystem/src/g2d/g2d_charcanvas.c whose DQV body is ARM (Thumb)
// assembly (docs/PC.md). Same names and signatures; the asm there is the
// reference for what each one does.
#include "../../libs/NitroSystem/src/g2d/g2d_charcanvas.h"

#define CHR_SIZE(bpp) (8 * 8 * (bpp) / 8)

u32 MATH_CountLeadingZeros(u32 x);
void func_02069324(UnkGlyphCharParam* i);

/* OBJ area of 1/2/4/8 x 1/2/4/8 characters [h][w] -> (width shift, height shift),
   the same table as data_020ba560 in g2d_charcanvas.c */
static const u8 s_ObjShiftWH[4][4][2] = {
    {{0, 0}, {1, 0}, {2, 0}, {2, 0}},
    {{0, 1}, {1, 1}, {2, 1}, {2, 1}},
    {{0, 2}, {1, 2}, {2, 2}, {3, 2}},
    {{0, 2}, {1, 2}, {2, 3}, {3, 3}},
};

/* Shifts by a register as the ARM does them: the amount is the low byte of
   the register, and 32 or more shifts every bit out (C leaves that undefined). */
static inline u32 ShiftLeft(u32 v, u32 n)
{
    n &= 0xff;
    return (n >= 32) ? 0 : (v << n);
}

static inline u32 ShiftRight(u32 v, u32 n)
{
    n &= 0xff;
    return (n >= 32) ? 0 : (v >> n);
}

/* 4 bpp: one pixel per nibble; 8 bpp: one per byte. A color index repeated over a word. */
static u32 FillPattern(int bpp, u32 cl)
{
    u32 pat;

    if (bpp == 4) {
        pat = cl | (cl << 4);
        pat |= pat << 8;
    } else {
        pat = cl | (cl << 8);
    }
    return pat | (pat << 16);
}

/* Returns the character number of character (x, y) in an OBJ area made of 2D-mapped objects. */
u32 func_020690f4(u32 x, u32 y, int areaW, int areaH, int wShift, int hShift)
{
    u32 charNo = 0;

    for (;;) {
        u32 maskW = ShiftLeft(0xffffffff, wShift);
        u32 maskH = ShiftLeft(0xffffffff, hShift);
        u32 fullW = (u32)areaW & maskW;
        u32 fullH = (u32)areaH & maskH;

        if (fullH <= y) {
            charNo += (u32)areaW * fullH;
            if (fullW <= x) {
                areaH -= fullH;
                charNo += fullW * (u32)areaH;
                x -= fullW;
                y -= fullH;
                areaW -= fullW;
            } else {
                areaW = fullW;
                y -= fullH;
                areaH -= fullH;
            }
        } else {
            if (fullW <= x) {
                charNo += fullW * fullH;
                areaH = fullH;
                x -= fullW;
                areaW -= fullW;
            } else {
                charNo += fullW * (y & maskH);
                return charNo + ShiftLeft(x & maskW, hShift) + ShiftLeft(y & ~maskH, wShift) + (x & ~maskW);
            }
        }

        {
            int sw = (areaW >= 8) ? 3 : 31 - (int)MATH_CountLeadingZeros(areaW);
            int sh = (areaH >= 8) ? 3 : 31 - (int)MATH_CountLeadingZeros(areaH);

            wShift = s_ObjShiftWH[sh][sw][0];
            hShift = s_ObjShiftWH[sh][sw][1];
        }
    }
}

/* Fills a w*h pixel rectangle at (x, y) of one character with a color pattern. */
void func_020691ec(void* chr, int x, int y, int w, int h, u32 pattern, u32 bpp)
{
    if (w == 8 && h == 8) {
        MI_CpuFill(pattern, chr, bpp * 8);
        return;
    }

    if (bpp == 4) {
        u32 lsft = (u32)x * 4;
        u32 rsft = 32 - (lsft + (u32)w * 4);
        u32 mask = ShiftRight(ShiftLeft(ShiftRight(0xffffffff, lsft), lsft + rsft), rsft);
        u32 val = pattern & mask;
        u32* p = (u32*)chr + y;
        u32* end = p + h;

        mask = ~mask;
        for (; p < end; p++) {
            *p = (*p & mask) | val;
        }
    } else {
        /* a row is 64 bits: word 0 holds pixels 0-3, word 1 pixels 4-7 */
        u32 lsft = (u32)x * 8;
        u32 rsft = 64 - (lsft + (u32)w * 8);
        u32 maskLo;
        u32 maskHi;
        u32 valLo;
        u32 valHi;
        UnkChar8bppRow* p;
        UnkChar8bppRow* end;

        maskLo = ShiftRight(0xffffffff, lsft);
        if (rsft >= 32) {
            u32 s = rsft - 32;
            maskLo = ShiftRight(ShiftLeft(maskLo, lsft + s), s);
        } else {
            maskLo = ShiftLeft(maskLo, lsft);
        }

        maskHi = ShiftLeft(0xffffffff, rsft);
        if (lsft >= 32) {
            u32 s = lsft - 32;
            maskHi = ShiftLeft(ShiftRight(maskHi, s + rsft), s);
        } else {
            maskHi = ShiftRight(maskHi, rsft);
        }

        p = (UnkChar8bppRow*)chr + y;
        end = p + h;
        valLo = pattern & maskLo;
        valHi = pattern & maskHi;
        maskLo = ~maskLo;
        maskHi = ~maskHi;
        for (; p < end; p++) {
            p->unk_00 = (p->unk_00 & maskLo) | valLo;
            p->unk_04 = (p->unk_04 & maskHi) | valHi;
        }
    }
}

/* Draws a glyph into a BG-style canvas (characters laid out in rows of unk_10). */
void func_02069564(UnkCharCanvas* cc, UnkFont* font, int x, int y, int cl, UnkGlyph* glyph)
{
    u8* charBase = cc->unk_00;
    int charSize = CHR_SIZE(cc->unk_0c);
    int glyphW = glyph->unk_00->unk_01;
    int glyphH = font->unk_00->unk_08->unk_01;
    u32 areaW = (u32)cc->unk_04;
    u32 areaH = (u32)cc->unk_08;
    u32 cx0;
    u32 cy0;
    u32 cx1;
    u32 cy1;
    int cw;
    int ch;
    int rowSkip;
    int xEnd;
    int yEnd;
    int px;
    u8* dst;
    UnkGlyphCharParam param;

    if (glyphW == 0) {
        return;
    }
    if (x + glyphW < 0 || y + glyphH < 0) {
        return;
    }

    cx0 = (x > 0) ? (u32)x >> 3 : 0;
    cy0 = (y > 0) ? (u32)y >> 3 : 0;
    cx1 = (u32)(x + glyphW + 7) >> 3;
    if (cx1 >= areaW) {
        cx1 = areaW;
    }
    cy1 = (u32)(y + glyphH + 7) >> 3;
    if (cy1 >= areaH) {
        cy1 = areaH;
    }
    cw = (int)(cx1 - cx0);
    ch = (int)(cy1 - cy0);
    if (cw < 0 || ch < 0) {
        return;
    }

    dst = charBase + charSize * (int)(cx0 + cy0 * cc->unk_10.unk_00);
    rowSkip = (cc->unk_10.unk_00 - cw) * charSize;
    if (x >= 0) {
        x &= 7;
    }
    if (y >= 0) {
        y &= 7;
    }
    xEnd = x - cw * 8;
    yEnd = y - ch * 8;

    param.unk_04 = glyph->unk_04;
    param.unk_10 = glyphW;
    param.unk_14 = glyphH;
    param.unk_24 = cl - 1;
    param.unk_1c = font->unk_00->unk_08->unk_06;
    param.unk_20 = cc->unk_0c;
    param.unk_18 = font->unk_00->unk_08->unk_00 * param.unk_1c;

    for (; y > yEnd; y -= 8) {
        param.unk_0c = y;
        for (px = x; px > xEnd; px -= 8) {
            param.unk_00 = dst;
            param.unk_08 = px;
            func_02069324(&param);
            dst += charSize;
        }
        dst += rowSkip;
    }
}

/* Clears a BG-style canvas row by row. */
void func_0206995c(UnkCharCanvas* cc, int cl)
{
    u32 pat = FillPattern(cc->unk_0c, (u32)cl);
    int charSize = CHR_SIZE(cc->unk_0c);
    int stride = cc->unk_10.unk_00 * charSize;
    int rowSize = cc->unk_04 * charSize;
    u8* p = cc->unk_00;
    int i;

    for (i = 0; i < cc->unk_08; i++) {
        MI_CpuFill(pat, p, rowSize);
        p += stride;
    }
}

/* The part of character column/row starting at c (a multiple of 8) that the
   span [start, end) covers: offset in the character and length. */
static inline int SpanOffset(int c, int start)
{
    return (c < start) ? start - c : 0;
}

static inline int SpanLength(int c, int end, int offset)
{
    int len = end - c;

    if (len > 8) {
        len = 8;
    }
    return len - offset;
}

/* Clears a pixel rectangle of a BG-style canvas. */
void func_020699dc(UnkCharCanvas* cc, int cl, int x, int y, int w, int h)
{
    int bpp = cc->unk_0c;
    int xEnd = x + w;
    int yEnd = y + h;
    u32 pat = FillPattern(bpp, (u32)cl);
    int cxStart = x & ~7;
    int cy = y & ~7;
    int cxEnd = (xEnd + 7) & ~7;
    int cyEnd = (yEnd + 7) & ~7;
    int charSize = CHR_SIZE(bpp);
    int stride = charSize * cc->unk_10.unk_00;
    u8* row = cc->unk_00 + charSize * (cxStart / 8 + cy / 8 * cc->unk_10.unk_00);

    for (; cy < cyEnd; cy += 8) {
        int dy = SpanOffset(cy, y);
        int dh = SpanLength(cy, yEnd, dy);
        u8* chr = row;
        int cx;

        for (cx = cxStart; cx < cxEnd; cx += 8) {
            int dx = SpanOffset(cx, x);
            int dw = SpanLength(cx, xEnd, dx);

            func_020691ec(chr, dx, dy, dw, dh, pat, bpp);
            chr += charSize;
        }
        row += stride;
    }
}

/* Clears a pixel rectangle of an OBJ-style canvas (2D-mapped objects). */
void func_02069b78(UnkCharCanvas* cc, int cl, int x, int y, int w, int h)
{
    int bpp = cc->unk_0c;
    int xEnd = x + w;
    int yEnd = y + h;
    u32 pat = FillPattern(bpp, (u32)cl);
    int cxStart = x & ~7;
    int cy = y & ~7;
    int cxEnd = (xEnd + 7) & ~7;
    int cyEnd = (yEnd + 7) & ~7;
    int areaW = cc->unk_04;
    int areaH = cc->unk_08;
    u8* charBase = cc->unk_00;
    int wShift = cc->unk_10.unk_obj.unk_00;
    int hShift = cc->unk_10.unk_obj.unk_08;
    int charSize = CHR_SIZE(bpp);
    int ccxStart = cxStart / 8;
    int ccy = cy / 8;

    for (; cy < cyEnd; ccy++, cy += 8) {
        int dy = SpanOffset(cy, y);
        int dh = SpanLength(cy, yEnd, dy);
        int ccx = ccxStart;
        int cx;

        for (cx = cxStart; cx < cxEnd; ccx++, cx += 8) {
            u32 charNo = func_020690f4(ccx, ccy, areaW, areaH, wShift, hShift);
            int dx = SpanOffset(cx, x);
            int dw = SpanLength(cx, xEnd, dx);

            func_020691ec(charBase + charSize * charNo, dx, dy, dw, dh, pat, bpp);
        }
    }
}
