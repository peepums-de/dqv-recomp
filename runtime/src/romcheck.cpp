// The setup's ROM check (romcheck.h): SHA-1 (FIPS 180-4), a small inflater
// for .zip files (RFC 1951, decoded as Mark Adler's puff does: canonical
// Huffman codes by count and symbol tables), the zip directory, and what the
// DS header says about a file that is not the one this release needs.
#include "romcheck.h"

#include <cstring>

namespace romcheck {

// Dragon Quest V: The Hand of the Heavenly Bride (Europe), YV5P
const char ROM_SHA1[] = "2b9c82283776026d931075de8b87994cd0ee948e";

namespace {

// The cartridge's bytes from 0x8000 on (all but the header and the secure
// area): a dump whose secure area was decrypted matches this and not ROM_SHA1
const char REST_SHA1[] = "e971bffc7af1a764144267991b8d07ca4cc94864";
constexpr size_t SECURE_END = 0x8000;

uint32_t rd16(const uint8_t* p) { return p[0] | p[1] << 8; }
uint32_t rd32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }

std::string with_commas(uint64_t v) {
    std::string s = std::to_string(v);
    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(static_cast<size_t>(i), ",");
    return s;
}

std::string size_text(uint64_t n) {
    if (n < 1024) return with_commas(n) + (n == 1 ? " byte" : " bytes");
    const bool mb = n >= (1u << 20);
    const uint64_t unit = mb ? (1u << 20) : 1024;
    const uint64_t tenths = (n * 10 + unit / 2) / unit;
    std::string s = with_commas(tenths / 10);
    if (tenths % 10) s += "." + std::to_string(tenths % 10);
    return s + (mb ? " MB" : " KB");
}

// ------------------------------------------------------------------ SHA-1

struct Sha1 {
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    uint64_t total = 0;
    uint8_t buf[64];
    size_t used = 0;

    static uint32_t rol(uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }
    void block(const uint8_t* p) {
        uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = static_cast<uint32_t>(p[4 * i]) << 24 | p[4 * i + 1] << 16 | p[4 * i + 2] << 8 | p[4 * i + 3];
        for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t f, k;
            if (i < 20) f = (b & c) | (~b & d), k = 0x5A827999;
            else if (i < 40) f = b ^ c ^ d, k = 0x6ED9EBA1;
            else if (i < 60) f = (b & c) | (b & d) | (c & d), k = 0x8F1BBCDC;
            else f = b ^ c ^ d, k = 0xCA62C1D6;
            const uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d, d = c, c = rol(b, 30), b = a, a = t;
        }
        h[0] += a, h[1] += b, h[2] += c, h[3] += d, h[4] += e;
    }
    void add(const uint8_t* p, size_t n) {
        total += n;
        if (used) {
            const size_t k = n < 64 - used ? n : 64 - used;
            memcpy(buf + used, p, k);
            used += k, p += k, n -= k;
            if (used < 64) return;
            block(buf);
            used = 0;
        }
        for (; n >= 64; p += 64, n -= 64) block(p);
        memcpy(buf, p, n);
        used = n;
    }
    std::string hex() {
        const uint64_t bits = total * 8;
        const uint8_t one = 0x80, zero = 0;
        add(&one, 1);
        while (used != 56) add(&zero, 1);
        uint8_t len[8];
        for (int i = 0; i < 8; i++) len[i] = static_cast<uint8_t>(bits >> (56 - 8 * i));
        add(len, 8);
        static const char digits[] = "0123456789abcdef";
        std::string s;
        for (uint32_t v : h)
            for (int sh = 28; sh >= 0; sh -= 4) s += digits[(v >> sh) & 15];
        return s;
    }
};

// ---------------------------------------------------------------- inflate

struct Huff {
    int16_t count[16];   // codes of each length
    int16_t symbol[320]; // the symbols in code order
};

// The code lengths into a decoding table; < 0 over-subscribed, > 0 incomplete
int build(Huff& h, const int16_t* length, int n) {
    memset(h.count, 0, sizeof(h.count));
    for (int s = 0; s < n; s++) h.count[length[s]]++;
    if (h.count[0] == n) return 0;
    int left = 1;
    for (int len = 1; len < 16; len++) {
        left <<= 1;
        left -= h.count[len];
        if (left < 0) return left;
    }
    int16_t offs[16];
    offs[1] = 0;
    for (int len = 1; len < 15; len++) offs[len + 1] = static_cast<int16_t>(offs[len] + h.count[len]);
    for (int s = 0; s < n; s++)
        if (length[s]) h.symbol[offs[length[s]]++] = static_cast<int16_t>(s);
    return left;
}

const int16_t kLenBase[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
                              35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
const int16_t kLenExtra[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
const int16_t kDistBase[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
                               257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
const int16_t kDistExtra[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

struct Inflater {
    const uint8_t* in;
    size_t n, pos = 0;
    uint32_t bitbuf = 0;
    int bitcnt = 0;
    bool bad = false;
    std::vector<uint8_t>& out;
    size_t limit;  // the size the zip says (more is an error)
    Progress* p;
    size_t next_report = 0;

    Inflater(const uint8_t* data, size_t len, std::vector<uint8_t>& o, size_t lim, Progress* pr)
        : in(data), n(len), out(o), limit(lim), p(pr) {}

    int bits(int need) {
        uint32_t val = bitbuf;
        while (bitcnt < need) {
            if (pos >= n) {
                bad = true;
                return 0;
            }
            val |= static_cast<uint32_t>(in[pos++]) << bitcnt;
            bitcnt += 8;
        }
        bitbuf = val >> need;
        bitcnt -= need;
        return static_cast<int>(val & ((1u << need) - 1));
    }

    int decode(const Huff& h) {
        int code = 0, first = 0, index = 0;
        for (int len = 1; len < 16; len++) {
            code |= bits(1);
            if (bad) return -1;
            const int count = h.count[len];
            if (code - count < first) return h.symbol[index + (code - first)];
            index += count;
            first += count;
            first <<= 1;
            code <<= 1;
        }
        return -1;
    }

    bool stored() {
        bitbuf = 0, bitcnt = 0;  // to a byte boundary
        if (pos + 4 > n) return false;
        const uint32_t len = rd16(in + pos), nlen = rd16(in + pos + 2);
        pos += 4;
        if (len != (~nlen & 0xFFFF) || pos + len > n || out.size() + len > limit) return false;
        out.insert(out.end(), in + pos, in + pos + len);
        pos += len;
        return true;
    }

    bool codes(const Huff& lc, const Huff& dc) {
        for (;;) {
            int sym = decode(lc);
            if (sym < 0) return false;
            if (sym < 256) {
                out.push_back(static_cast<uint8_t>(sym));
            } else if (sym == 256) {
                return true;
            } else {
                sym -= 257;
                if (sym >= 29) return false;
                const int len = kLenBase[sym] + bits(kLenExtra[sym]);
                const int ds = decode(dc);
                if (ds < 0 || ds >= 30) return false;
                const size_t dist = static_cast<size_t>(kDistBase[ds] + bits(kDistExtra[ds]));
                if (bad || dist > out.size() || out.size() + len > limit) return false;
                const size_t from = out.size() - dist;
                for (int i = 0; i < len; i++) {
                    const uint8_t b = out[from + i];
                    out.push_back(b);
                }
            }
            if (out.size() > limit) return false;
            if (out.size() >= next_report) {
                next_report = out.size() + (1u << 20);
                if (p) {
                    if (p->cancelled()) return false;
                    p->progress(static_cast<int>(1000 * static_cast<uint64_t>(out.size()) / (limit ? limit : 1)));
                }
            }
        }
    }

    bool fixed() {
        static Huff lc, dc;
        static bool made;
        if (!made) {
            int16_t len[288];
            int s = 0;
            for (; s < 144; s++) len[s] = 8;
            for (; s < 256; s++) len[s] = 9;
            for (; s < 280; s++) len[s] = 7;
            for (; s < 288; s++) len[s] = 8;
            build(lc, len, 288);
            for (s = 0; s < 30; s++) len[s] = 5;
            build(dc, len, 30);
            made = true;
        }
        return codes(lc, dc);
    }

    bool dynamic() {
        static const int16_t order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
        const int nlen = bits(5) + 257, ndist = bits(5) + 1, ncode = bits(4) + 4;
        if (bad || nlen > 286 || ndist > 30) return false;
        int16_t len[320] = {};
        for (int i = 0; i < ncode; i++) len[order[i]] = static_cast<int16_t>(bits(3));
        Huff lc, dc;
        if (bad || build(lc, len, 19) != 0) return false;
        for (int i = 0; i < nlen + ndist;) {
            int sym = decode(lc);
            if (sym < 0) return false;
            if (sym < 16) {
                len[i++] = static_cast<int16_t>(sym);
                continue;
            }
            int16_t v = 0;
            int rep;
            if (sym == 16) {
                if (i == 0) return false;
                v = len[i - 1];
                rep = 3 + bits(2);
            } else if (sym == 17) {
                rep = 3 + bits(3);
            } else {
                rep = 11 + bits(7);
            }
            if (bad || i + rep > nlen + ndist) return false;
            while (rep--) len[i++] = v;
        }
        if (len[256] == 0) return false;  // no end-of-block code
        int err = build(lc, len, nlen);
        if (err < 0 || (err > 0 && nlen - lc.count[0] != 1)) return false;
        err = build(dc, len + nlen, ndist);
        if (err < 0 || (err > 0 && ndist - dc.count[0] != 1)) return false;
        return codes(lc, dc);
    }

    bool run() {
        int last;
        do {
            last = bits(1);
            const int type = bits(2);
            if (bad) return false;
            bool ok = type == 0 ? stored() : type == 1 ? fixed() : type == 2 ? dynamic() : false;
            if (!ok) return false;
        } while (!last);
        return true;
    }
};

char lower(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; }

bool ends_with(const uint8_t* name, size_t len, const char* end) {
    const size_t n = strlen(end);
    if (len < n) return false;
    for (size_t i = 0; i < n; i++)
        if (lower(static_cast<char>(name[len - n + i])) != lower(end[i])) return false;
    return true;
}

// The DS header's CRC-16 (over 0x000-0x15D, stored at 0x15E)
uint16_t crc16(const uint8_t* p, uint32_t n) {
    uint16_t c = 0xFFFF;
    for (uint32_t i = 0; i < n; i++) {
        c ^= p[i];
        for (int k = 0; k < 8; k++) c = (c & 1) ? static_cast<uint16_t>((c >> 1) ^ 0xA001) : static_cast<uint16_t>(c >> 1);
    }
    return c;
}

// A DS ROM's game code (header 0x0C-0x0F) and title (0x00-0x0B)
bool ds_header(const uint8_t* h, size_t len, std::string& code, std::string& title) {
    if (len < 0x160 || crc16(h, 0x15E) != rd16(h + 0x15E)) return false;
    code.clear();
    title.clear();
    for (int i = 0; i < 4; i++) {
        const uint8_t c = h[0x0C + i];
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) return false;
        code += static_cast<char>(c);
    }
    for (int i = 0; i < 12 && h[i] >= 0x20 && h[i] < 0x7F; i++) title += static_cast<char>(h[i]);
    while (!title.empty() && title.back() == ' ') title.pop_back();
    return true;
}

const char kChooseAgain[] = "\n\nPlease choose another file.";

}  // namespace

std::string sha1_hex(const uint8_t* data, size_t n, Progress* p, int from, int to) {
    Sha1 s;
    const size_t chunk = 1u << 20;
    for (size_t done = 0; done < n;) {
        if (p && p->cancelled()) return std::string();
        const size_t k = n - done < chunk ? n - done : chunk;
        s.add(data + done, k);
        done += k;
        if (p) p->progress(from + static_cast<int>((to - from) * static_cast<uint64_t>(done) / n));
    }
    return s.hex();
}

bool is_zip(const uint8_t* data, size_t n) { return n >= 4 && rd32(data) == 0x04034b50; }

bool unzip_nds(const uint8_t* zip, size_t n, std::vector<uint8_t>& nds, std::string& why, Progress* p) {
    return unzip_file(zip, n, ".nds", ROM_SIZE + (1u << 20), nds, why, p);
}

bool unzip_file(const uint8_t* zip, size_t n, const char* end, uint64_t limit, std::vector<uint8_t>& nds, std::string& why,
                Progress* p) {
    // the end of the central directory: its signature within the last 64 KB + 22 bytes
    size_t eocd = SIZE_MAX;
    for (size_t i = n >= 22 ? n - 22 : 0, stop = n > 65557 ? n - 65557 : 0; n >= 22; i--) {
        if (rd32(zip + i) == 0x06054b50) {
            eocd = i;
            break;
        }
        if (i == stop) break;
    }
    if (eocd == SIZE_MAX) {
        why = "This .zip file is damaged or incomplete (its list of files is missing).";
        return false;
    }
    const uint32_t entries = rd16(zip + eocd + 10), dir = rd32(zip + eocd + 16);
    if (entries == 0xFFFF || dir == 0xFFFFFFFF) {
        why = "This .zip file uses a format this cannot read (ZIP64). Please unzip it and choose the .nds file.";
        return false;
    }
    size_t at = dir;
    for (uint32_t e = 0; e < entries; e++) {
        if (at + 46 > n || rd32(zip + at) != 0x02014b50) break;
        const uint32_t flags = rd16(zip + at + 8), method = rd16(zip + at + 10);
        const uint32_t csize = rd32(zip + at + 20), usize = rd32(zip + at + 24);
        const uint32_t nlen = rd16(zip + at + 28), xlen = rd16(zip + at + 30), clen = rd16(zip + at + 32);
        const uint32_t local = rd32(zip + at + 42);
        if (at + 46 + nlen > n) break;
        if (ends_with(zip + at + 46, nlen, end)) {
            if (flags & 1) {
                why = "The .nds file in this .zip is protected by a password. Please unzip it and choose the .nds file.";
                return false;
            }
            if (csize == 0xFFFFFFFF || usize == 0xFFFFFFFF) {
                why = "This .zip file uses a format this cannot read (ZIP64). Please unzip it and choose the .nds file.";
                return false;
            }
            if (usize > limit) {
                why = "The .nds file in this .zip is " + size_text(usize) + ", larger than any DS cartridge.";
                return false;
            }
            if (local + 30 > n || rd32(zip + local) != 0x04034b50) break;
            const size_t data = local + 30 + rd16(zip + local + 26) + rd16(zip + local + 28);
            if (data + csize > n) break;
            nds.clear();
            nds.reserve(usize);
            if (method == 0) {
                if (csize != usize) break;
                nds.assign(zip + data, zip + data + csize);
                return true;
            }
            if (method != 8) {
                why = "The .nds file in this .zip is packed in a way this cannot read (method " + std::to_string(method) +
                      "). Please unzip it and choose the .nds file.";
                return false;
            }
            if (p) p->phase("Unpacking the .zip file...");
            Inflater inf(zip + data, csize, nds, usize, p);
            if (inf.run() && nds.size() == usize) return true;
            if (p && p->cancelled()) {
                why.clear();
                return false;
            }
            why = "The .nds file in this .zip could not be unpacked: the .zip file is damaged or incomplete.";
            return false;
        }
        at += 46 + nlen + xlen + clen;
    }
    if (why.empty()) why = "There is no .nds file in this .zip file (or the .zip file is damaged).";
    return false;
}

Outcome check(std::vector<uint8_t>& rom, const std::string& name, std::string& why, std::string& note, Progress* p, int from,
              int to) {
    why.clear();
    note.clear();
    const size_t n = rom.size();
    const std::string chosen = "The file you chose, " + name + ", ";
    std::string code, title;
    if (!ds_header(rom.data(), n, code, title)) {
        why = "This is not the Dragon Quest V (Europe) ROM.\n\n" + chosen + "does not look like a DS game (" + size_text(n) +
              ")." + kChooseAgain;
        return WRONG_FILE;
    }
    if (code != "YV5P") {
        why = "This is not the ROM this release needs.\n\n" + chosen + "is ";
        if (code == "YV5E") why += "the North American version of Dragon Quest V (game code YV5E).";
        else if (code == "YV5J") why += "the Japanese version of Dragon Quest V (game code YV5J).";
        else if (code.compare(0, 3, "YV5") == 0) why += "Dragon Quest V from another region (game code " + code + ").";
        else why += "another DS game (" + (title.empty() ? std::string() : title + ", ") + "game code " + code + ").";
        why += " This release needs your dump of the European cartridge, game code YV5P." + std::string(kChooseAgain);
        return WRONG_FILE;
    }
    // the right game: a trimmed dump padded back as the cartridge is (0xFF
    // after the game's data), an over-long one cut to the cartridge's size
    const uint32_t used = rd32(rom.data() + 0x80);
    if (n < ROM_SIZE) {
        if (n < used) {
            why = "This is Dragon Quest V (Europe), but the file is incomplete: " + with_commas(n) +
                  " bytes where the game takes " + with_commas(used) +
                  ". The dump or the copy may have been cut short." + kChooseAgain;
            return WRONG_FILE;
        }
        rom.resize(ROM_SIZE, 0xFF);
        note = "The file was a trimmed dump (" + size_text(n) + "); it was filled back to the cartridge's 128 MB.";
    } else if (n > ROM_SIZE) {
        const uint8_t fill = rom[ROM_SIZE];
        for (size_t i = ROM_SIZE; i < n; i++)
            if (rom[i] != fill || (fill != 0x00 && fill != 0xFF)) {
                why = "This is Dragon Quest V (Europe), but the file is " + size_text(n) +
                      ", larger than the cartridge (128 MB), with data after the game." + kChooseAgain;
                return WRONG_FILE;
            }
        rom.resize(ROM_SIZE);
        note = "The file was larger than the cartridge; the empty part after the game was left out.";
    }
    if (p) p->phase("Checking the ROM...");
    const std::string h = sha1_hex(rom.data(), ROM_SIZE, p, from, to);
    if (h.empty()) return CANCELLED;
    if (h == ROM_SHA1) return READY;
    if (sha1_hex(rom.data() + SECURE_END, ROM_SIZE - SECURE_END) == REST_SHA1) {
        why = "This is your Dragon Quest V (Europe) dump, but the tool that made it changed its first 32 KB: the "
              "cartridge's protected start (the secure area) was decrypted. This release needs the dump exactly as "
              "the cartridge holds it. Please dump the cartridge again with the secure area left encrypted (GodMode9i "
              "does by default; other tools have an \"encrypted\" or \"original\" option).";
    } else {
        why = "This is Dragon Quest V (Europe), but this copy differs from the original cartridge: it may be patched "
              "(a translation or a hack) or damaged. This release needs an unmodified dump." +
              std::string(kChooseAgain);
    }
    return WRONG_FILE;
}

}  // namespace romcheck
