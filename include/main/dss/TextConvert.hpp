#pragma once
#include <globaldefs.h>
#include "main/dss/Utf8Iterator.hpp"

// Utf16Iterator: in Utf8Iterator.hpp (DQV keeps it with the other iterators)

extern unsigned short g_normalKanaCharTable[21];        // normal kana
extern unsigned short g_smallKanaCharTable[21];        // small kana
extern unsigned short g_lowerCaseCharTable[52];        // lower case
extern unsigned short g_upperCaseCharTable[52];        // upper case
extern unsigned short g_katakanaCharTable[85];        // katakana
extern unsigned short g_hiraganaCharTable[85];        // hiragana
extern unsigned short g_asciiCharTable[96];        // ASCII
extern unsigned short g_fullWidthCharTable[96];        // full width
// Unicode tables of the Shift-JIS chars (file data), in their order in memory
extern unsigned short* g_sjisTableE0;                   // lead bytes 0xE0-0xEF
extern int g_sjisSizeE0;
extern int g_sjisSize81;
extern unsigned short* g_sjisTable81;                   // lead bytes 0x81-0x9F
extern unsigned char g_sjisTextBuffer[0x800];

void initSjisTables(unsigned short* table81, int size81, unsigned short* tableE0, int sizeE0);
int convertUtf16ToUtf8(char* dst, int size, const char* src);                                     // UTF-16 -> UTF-8
unsigned short unicodeToSjis(unsigned short c);                                              // Unicode -> Shift-JIS
int convertUtf8ToSjis(char* dst, unsigned int size, const char* src);                            // UTF-8 -> Shift-JIS
int convertSjisToUtf8(char* dst, int size, const char* src);                                     // Shift-JIS -> UTF-8
int translateChar(unsigned short* from, unsigned short* to, int c);                          // to[i] -> from[i]
int translateText(unsigned short* from, unsigned short* to, char* dst, int size, const char* src);
int translateTextPrefix(unsigned short* from, unsigned short* to, char* dst, int size, const char* src, int count);
char* convertUtf8ToSjisWork(const char* src);                                                        // UTF-8 -> Shift-JIS work buffer
