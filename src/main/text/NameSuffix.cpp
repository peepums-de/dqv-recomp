// Dragon Quest V: two text helpers that DQIV does not have. func_0206c904
// checks whether a name ends in one of the feminine kana suffixes (こ/み/え
// for short names, りん for four-character names); func_0206ca24 splits a
// message body at its newlines into up to eight buffers.
#include "main/text/TextAPI.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/dss/DssUtils.hpp"

#pragma thumb on

extern "C" int func_0206c904(const char* text) {
    Utf8Iterator it;
    int count;
    int pos;
    const char* buf;
    const char* tail;

    it.setText(text);
    count = it.getCount();
    switch (count) {
    case 2:
        break;
    case 3:
        it.nextChar();
        break;
    case 4:
        it.nextChar();
        it.nextChar();
        break;
    default:
        return 0;
    }

    pos = it.pos_;
    buf = it.buf_;
    it.nextChar();
    tail = it.buf_ + it.pos_;

    const char* ko = "こ";
    if (count == 3) {
        if (dss::strcmp(tail, ko) == 0) return 1;
        if (dss::strcmp(tail, "コ") == 0) return 1;
    }
    if (count == 2 || count == 3) {
        if (dss::strcmp(tail, "み") == 0) {
            return 1;
        }
        if (dss::strcmp(tail, "ミ") == 0) {
            return 1;
        }
        if (dss::strcmp(tail, "え") == 0) {
            return 1;
        }
        if (dss::strcmp(tail, "エ") == 0) {
            return 1;
        }
    }
    if (count == 4) {
        if (dss::strcmp(buf + pos, "りん") == 0) {
            return 1;
        }
        if (dss::strcmp(buf + pos, "リン") == 0) {
            return 1;
        }
    }
    return 0;
}

// Splits a message body at its newlines into up to eight caller-provided
// buffers and returns the number of lines. The last line keeps the message's
// terminator, as putChar(0xffff) ends it.
extern "C" int func_0206ca24(int msgId, char* line0, char* line1, char* line2, char* line3,
                             char* line4, char* line5, char* line6, char* line7) {
    char* lines[8];
    char buf[0x200];
    Utf8Iterator src;
    Utf8Iterator dst;
    int count = 0;
    char** next;
    int c;

    lines[0] = line0;
    if (line0) *line0 = 0;
    lines[1] = line1;
    if (line1) *line1 = 0;
    lines[2] = line2;
    if (line2) *line2 = 0;
    lines[3] = line3;
    if (line3) *line3 = 0;
    lines[4] = line4;
    if (line4) *line4 = 0;
    lines[5] = line5;
    if (line5) *line5 = 0;
    lines[6] = line6;
    if (line6) *line6 = 0;
    lines[7] = line7;
    if (line7) *line7 = 0;

    TextAPI::getMessageBody(buf, 0x200, msgId);
    src.setText(buf);
    dst.setBuffer(lines[0], 0x100);
    count++;
    if (src.getChar() == 0) {
        goto done;
    }
    next = &lines[count];
    while (1) {
        c = src.getChar();
        src.nextChar();
        if (c != '\n') {
            dst.putChar(c);
        } else {
            dst.putChar(0xffff);
            if (*next == 0) {
                return count;
            }
            dst.setBuffer(*next, 0x100);
            next++;
            count++;
        }
        if (c == 0) {
            break;
        }
    }
done:
    dst.putChar(0xffff);
    return count;
}
