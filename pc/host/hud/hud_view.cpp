// PC host: HudView.java (the Thor app's HD window layer) in C++, translated
// method by method in the Java's order, with its comments, so later fixes can
// be mirrored between the two. What differs, and why:
// - Android's View: onDraw runs from pchud::draw(w, h) once a frame (the
//   game's thread), on a canvas of the view's size (canvas.h, GDI+);
//   invalidate/postInvalidateOnAnimation are not needed.
// - Java's String[] rows and float[] sprites are compared by identity in
//   places (HashMap keys, q == sp): here they live in per-frame arenas and
//   are passed as pointers (RowP, const Spr*).
// - Collections.sort is TimSort (stable; its comparators here are not all
//   consistent): javaSort does what TimSort does on short lists (the run,
//   then binary insertion), so the orders are the same.
// - The restart row (RestartActivity on the Thor) sets a flag the host reads
//   (pchud::take_restart). speakers.txt is read from the data folder.
// - The native calls (HudView.native*, MainActivity.nativeParty and
//   nativeRaEvents, Achievements.badge) are hud_native.h's functions.
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <deque>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <sys/stat.h>
#include <vector>

#include "canvas.h"
#include "dq_style.h"
#include "game_font.h"
#include "hud_native.h"
#include "pc_hud.h"
#include "pc_panel.h"
#include "version.h"

namespace pchud {

volatile int message_text_size;
volatile bool show_battle_party = true;
volatile bool battle_party_side = true;  // the party at the bottom right, turned up and to the left (the owner's choice, 2026-11-12); false: in the middle, their backs
volatile int battle_speed = 1;
volatile bool battle_now;

namespace {

typedef std::vector<std::wstring> Row;  // a description row's fields (String[])
typedef const Row* RowP;
typedef std::array<float, 8> Spr;  // a sprite: x y w h ax ay icon prio (float[])
typedef std::array<float, 2> Cur;  // a cursor: x y

const float FLOAT_MAX = 3.4028235e38f;

// ---- Java's String and number helpers
std::wstring utf8_to_w(const std::string& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size();) {
        unsigned c = static_cast<unsigned char>(s[i]);
        unsigned cp;
        int n;
        if (c < 0x80) cp = c, n = 1;
        else if ((c & 0xe0) == 0xc0) cp = c & 0x1f, n = 2;
        else if ((c & 0xf0) == 0xe0) cp = c & 0x0f, n = 3;
        else if ((c & 0xf8) == 0xf0) cp = c & 0x07, n = 4;
        else cp = 0xfffd, n = 1;
        if (i + n > s.size()) cp = 0xfffd, n = 1;
        for (int k = 1; k < n && cp != 0xfffd; k++) {
            unsigned d = static_cast<unsigned char>(s[i + k]);
            if ((d & 0xc0) != 0x80) {
                cp = 0xfffd, n = k;
                break;
            }
            cp = cp << 6 | (d & 0x3f);
        }
        i += n;
        if (cp >= 0x10000) {  // (UTF-16, as Java's strings)
            cp -= 0x10000;
            out += static_cast<wchar_t>(0xd800 + (cp >> 10));
            out += static_cast<wchar_t>(0xdc00 + (cp & 0x3ff));
        } else {
            out += static_cast<wchar_t>(cp);
        }
    }
    return out;
}

std::string w_to_utf8(const std::wstring& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned cp = static_cast<unsigned short>(s[i]);
        if (cp >= 0xd800 && cp < 0xdc00 && i + 1 < s.size()) {
            cp = 0x10000 + ((cp - 0xd800) << 10) + (static_cast<unsigned short>(s[++i]) - 0xdc00);
        }
        if (cp < 0x80) out += static_cast<char>(cp);
        else if (cp < 0x800) out += static_cast<char>(0xc0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 0x3f));
        else if (cp < 0x10000)
            out += static_cast<char>(0xe0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 0x3f)),
                out += static_cast<char>(0x80 | (cp & 0x3f));
        else
            out += static_cast<char>(0xf0 | cp >> 18), out += static_cast<char>(0x80 | (cp >> 12 & 0x3f)),
                out += static_cast<char>(0x80 | (cp >> 6 & 0x3f)), out += static_cast<char>(0x80 | (cp & 0x3f));
    }
    return out;
}

// s.split(sep, -1): every field, trailing empty ones too
std::vector<std::wstring> split_all(const std::wstring& s, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t from = 0;
    for (;;) {
        size_t at = s.find(sep, from);
        if (at == std::wstring::npos) {
            out.push_back(s.substr(from));
            return out;
        }
        out.push_back(s.substr(from, at - from));
        from = at + 1;
    }
}

// String.trim: the characters up to ' ' off both ends
std::wstring trim(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && s[a] <= L' ') a++;
    while (b > a && s[b - 1] <= L' ') b--;
    return s.substr(a, b - a);
}

bool contains(const std::wstring& s, const wchar_t* t) { return s.find(t) != std::wstring::npos; }
bool starts_with(const std::wstring& s, const std::wstring& t) { return s.compare(0, t.size(), t) == 0; }
bool ends_with(const std::wstring& s, const std::wstring& t) {
    return s.size() >= t.size() && s.compare(s.size() - t.size(), t.size(), t) == 0;
}

// s.matches("[A-Za-z]{1,8}")
bool is_name8(const std::wstring& s) {
    if (s.empty() || s.size() > 8) return false;
    for (wchar_t c : s)
        if (!((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z'))) return false;
    return true;
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
// s.matches("[0-9,]+G?")
bool is_amount(const std::wstring& s) {
    size_t n = s.size();
    if (n && s[n - 1] == L'G') n--;
    if (n == 0) return false;
    for (size_t i = 0; i < n; i++)
        if (!((s[i] >= L'0' && s[i] <= L'9') || s[i] == L',')) return false;
    return true;
}
#endif

// Float.parseFloat, 0 when it is not a number
float num(const std::wstring& v) {
    std::wstring t = trim(v);
    if (t.empty()) return 0;
    wchar_t* end = nullptr;
    float f = std::wcstof(t.c_str(), &end);
    return end && *end == 0 ? f : 0;
}

// Integer.parseInt; false when it is not a number
bool parse_int(const std::wstring& v, int& out) {
    if (v.empty()) return false;
    size_t i = v[0] == L'-' || v[0] == L'+' ? 1 : 0;
    if (i == v.size()) return false;
    long long n = 0;
    for (size_t k = i; k < v.size(); k++) {
        if (v[k] < L'0' || v[k] > L'9') return false;
        n = n * 10 + (v[k] - L'0');
        if (n > 0x80000000LL) return false;
    }
    if (v[0] == L'-') n = -n;
    if (n > 0x7fffffffLL || n < -0x80000000LL) return false;
    out = static_cast<int>(n);
    return true;
}

int fcmp(float a, float b) { return a < b ? -1 : a > b ? 1 : 0; }  // Float.compare
int jround(float v) { return static_cast<int>(std::floor(v + 0.5f)); }  // Math.round

long long uptime_ms() {  // SystemClock.uptimeMillis
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

// Collections.sort / Arrays.sort with a comparator: TimSort, which on lists
// shorter than 32 takes the first run (reversed when descending) and
// binary-inserts the rest. The same here for any length (stable).
template <class T, class Cmp> void java_sort(std::vector<T>& a, Cmp cmp) {
    int n = static_cast<int>(a.size());
    if (n < 2) return;
    int run = 1;
    if (cmp(a[1], a[0]) < 0) {
        run = 2;
        while (run < n && cmp(a[run], a[run - 1]) < 0) run++;
        std::reverse(a.begin(), a.begin() + run);
    } else {
        run = 2;
        while (run < n && cmp(a[run], a[run - 1]) >= 0) run++;
    }
    for (int start = run; start < n; start++) {
        T pivot = a[start];
        int left = 0, right = start;
        while (left < right) {
            int mid = static_cast<int>(static_cast<unsigned>(left + right) >> 1);
            if (cmp(pivot, a[mid]) < 0) right = mid;
            else left = mid + 1;
        }
        for (int k = start; k > left; k--) a[k] = a[k - 1];
        a[left] = pivot;
    }
}

bool file_exists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

long long file_time(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0 ? static_cast<long long>(st.st_mtime) * 1000 + 1 : 0;
}

}  // namespace

/**
 * The HD window layer over the top screen's wide view, in the style of the
 * HD-2D remakes: the game's windows drawn anew from what the runtime reads
 * in game memory (nativeHud, a line per window, fields split by tabs).
 * Positions are fractions of the 16:9 view.
 */
class HudView {
public:

    HudView();
    void onDraw(Canvas& c);
    void setSize(int w, int h) { w_ = w, h_ = h; }
    bool restartWanted = false;  // (the host's: RestartActivity on the Thor)

private:
    int w_ = 0, h_ = 0;
    int getWidth() const { return w_; }
    int getHeight() const { return h_; }

    GameFont& gameFont = GameFont::shared();

    // the game's sprites (cursor arrow, menu icons), drawn with their DS pixels
    std::vector<uint32_t> atlasPx = std::vector<uint32_t>(ATLAS * ATLAS);
    std::unique_ptr<Bitmap> atlas = Bitmap::createBitmap(ATLAS, ATLAS);
    Paint pixels;  // no filtering: sharp pixels
    // the windows' contents as the game renders them (texts, numbers, gauges), 256x384
    std::vector<uint32_t> winPx = std::vector<uint32_t>(256 * 384);
    std::unique_ptr<Bitmap> winBmp = Bitmap::createBitmap(256, 384);
    // ... and the pictures in the windows (BG3: the field menu's icons), drawn under them
    std::vector<uint32_t> picPx = std::vector<uint32_t>(256 * 384);
    std::unique_ptr<Bitmap> picBmp = Bitmap::createBitmap(256, 384);
    Rect src;

    Paint text{Paint::ANTI_ALIAS_FLAG};
    Paint fill{Paint::ANTI_ALIAS_FLAG};
    Paint line{Paint::ANTI_ALIAS_FLAG};
    RectF box;
    Path arrow;

    long long frame = 0;
    bool battle = false;  // the description's mode
    const wchar_t* const BATTLE_SPEEDS[4] = {L"Normal", L"Fast", L"Very fast", L"Ultra-fast"};
    bool screens = false;  // ... the casino's games, the slime races (layoutScreens)
    bool book = false;   // ... the Big Book of Beasts (drawBook)
    bool start = false;  // ... the start menus (adventure logs): windows keep their DS shape

    struct ItemList;
    /** A BG menu window and what the game drew in it (DS pixels, 256x384). */
    struct Panel {
        float x = 0, y = 0, w = 0, h = 0;
        // DS pixels added on the right for its icons (the DS draws them over its
        // right edge), and moved right in its group for its neighbours' (iconRoom)
        float grow = 0, shift = 0;
        // DS pixels of room on the left for the cursor (the DS draws it over its
        // buttons' left edges), and its icons moved right off its text
        float padL = 0, iconDx = 0;
        // a battle's list: its blank rows left out (compact): the rows kept (DS y0, y1 and how
        // far they move up), the DS pixels saved, and how far the window itself moves up in its
        // group (what the windows above it saved)
        std::vector<std::array<float, 3>> rows;
        float cut = 0, up = 0;
        float shownH() const { return h - cut; }
        ItemList* list = nullptr;  // the game's item list in it (or null)
        std::vector<Panel*> members;  // a group of touching windows: them (laid out as one); empty: none
        std::vector<RowP> texts;
        std::vector<Cur> cursors;
        std::vector<RowP> labels;
        std::vector<const Spr*> sprites;  // x y w h ax ay
        bool empty() const { return texts.empty() && labels.empty(); }
        bool contains(float px, float py) const { return px >= x && px < x + w && py >= y && py < y + h; }
        std::wstring all() const {
            std::wstring b;
            for (RowP t : texts) b += (*t)[4] + L' ';
            return b;
        }
    };

    /** A menu's items (menu::MenuItem: rectangles 256x384, the selected one), from the native side. */
    struct ItemList {
        int active = 0;
        std::vector<std::array<float, 4>> rects;
    };

    // the frame's rows, panels, lists and sprites (Java's objects, compared by identity)
    std::deque<Row> rowArena;
    std::deque<Panel> panelArena;
    std::deque<ItemList> listArena;
    std::deque<Spr> spriteArena;
    RowP newRow(const Row& r) {
        rowArena.push_back(r);
        return &rowArena.back();
    }
    Panel* newPanel() {
        panelArena.push_back(Panel());
        return &panelArena.back();
    }

    // RetroAchievements' pop-ups (Achievements, achievements.cpp): one at a time, in turn
    std::deque<Row> raQueue;
    bool raOn = false;
    Row raShown;
    long long raSince = 0;
    Paint badgePaint{Paint::FILTER_BITMAP_FLAG};
    std::map<std::string, std::unique_ptr<Bitmap>> badges;  // (Achievements.badge's)
    Bitmap* badge(const std::wstring& url);

    void drawAchievements(Canvas& c);
    static long long raLife(const std::wstring& kind);

    // the game info (Settings > Gameplay > Game info): its lines in a box, top left
    std::vector<std::wstring> debugLines;
    Paint debugText{Paint::ANTI_ALIAS_FLAG};
    void drawDebug(Canvas& c);
    void drawBook(Canvas& c);
    void layoutScreens(std::vector<Panel*>& ps, std::vector<RectF>& rs);

    bool restarting = false;
    std::vector<ItemList*> itemLists;          // the game's open item lists
    std::vector<float> plateRows;              // battle name plates' DS rows
    std::vector<RowP> plateInfo;               // their monsters' book lines
    std::vector<Cur> allCursors;               // the game's cursor arrows (DS)

    void drawPlateInfo(Canvas& c);
    std::vector<std::array<float, 8>> plates();
    void drawPlates(Canvas& c, const std::vector<std::array<float, 8>>& pl);
    void joinRuns(std::vector<RowP>& texts);
    RectF layout(Panel* p);
    void separate(std::vector<Panel*>& ps, std::vector<RectF>& rs);
    std::vector<bool> cascade(std::vector<Panel*>& ps, std::vector<RectF>& rs);
    static int rank(Panel* p);
    static bool isGold(Panel* p);
    static bool isStatus(Panel* p);
    RectF nativeMenu(Canvas* c, Panel* p, const RectF* at);
    bool hasContent(Panel* p);
    void groupTouching(std::vector<Panel*>& ps, std::vector<RectF>& rs);
    void pictureMenu(Canvas& c, Panel* p, const RectF& r, const std::vector<const Spr*>* skip);
    static std::wstring menuText(const std::wstring& t);
    static void addCluster(std::vector<float>& list, float v, float tol);

    // battle: the round's turn order (turns.cpp): key, p|m, letter, acting
    std::vector<RowP> turnRows;
    std::map<std::wstring, std::unique_ptr<Bitmap>> portraits;
    std::map<std::wstring, long long> portraitMiss;  // frame last asked
    std::map<std::wstring, float> turnX;             // boxes' x as they slide
    float turnAlpha = 0;                             // the bar fading in
    Paint portraitSharp;
    Paint portraitSmooth{Paint::FILTER_BITMAP_FLAG};
    Bitmap* portrait(const std::wstring& key);

    // The party on the battlefield, seen from behind as in the HD-2D remakes (turns.cpp's
    // "pm" rows: the back view's walk frames, the member's HP, whether it is acting)
    std::vector<RowP> partyRows;
    std::map<std::wstring, float> partyLift;  // acting: steps forward
    RectF spriteDst;
    Rect spriteSrc;
    Paint fallen;
    Paint hurt;  // a hit's flash: the sprite tinted red
    std::map<std::wstring, long long> strikeStart, hitStart;
    static constexpr int STRIKE_FRAMES = 16;
    void drawBattleParty(Canvas& c);
    void drawBattleSpeed(Canvas& c, const std::vector<RectF>& menus);
    float drawKeyCap(Canvas& c, const std::wstring& key, float x, float y, float w, float h, float k, bool on);
    void drawTurns(Canvas& c);
    void drawTurnBox(Canvas& c, const RectF& r, Bitmap* face, bool monster, bool acting, const std::wstring& letter);

    std::string partyNames[4];
    bool message = false;  // a message box is shown this frame
    // The party's windows (panel.cpp, in the corner panel's look: the one display of the party,
    // 2026-12-28): where they end (0: not shown). The HUD's windows start below them.
    float stripBottom = 0, stripRight = 0;
    float menuTop() { return stripBottom > 0 ? stripBottom + getHeight() * 0.010f : getHeight() * 0.05f; }
    float menuLeft() { return stripBottom > 0 ? 6 * dsPixel() : getWidth() * 0.05f; }
    // a battle's lists, compacted: the rows seen in use since the list opened (256x384 rows)
    std::vector<bool> listRows = std::vector<bool>(384);
    int listAge = 0;  // frames it is open
    std::array<float, 4> listAt{};
    void compact(Panel* p);
    long long messageSeen = -1000;  // the frame a battle's message last had text

    // battle: the member whose card gets the cursor (the one choosing a command, or the
    // ally the game's cursor is on), and the game's cursor sprite with its offset (DS px)
    bool hasCardMark = false;
    std::wstring cardMark;
    const Spr* cardCursor = nullptr;
    float cardCursorDx = 0;

    // The game's 256x384 window space (both DS screens) as tall as the view, centred
    float dsScale() { return getHeight() / 384.0f; }
    float dsLeft() { return (getWidth() - 256 * dsScale()) / 2; }
    void layoutDs(std::vector<Panel*>& ps, std::vector<RectF>& rs);
    void keepAboveMessage(std::vector<Panel*>& ps, std::vector<RectF>& rs);
    float dsPixel() { return std::max(1.0f, std::floor(getHeight() / 360.0f)); }
    RectF dsMenuRect(Panel* p);
    float iconOverhang(const Panel* p);
    float iconRoom(Panel* p);
    static bool isButton(const Panel* p);
    bool isCursor(Panel* p, const Spr* sp);
    float textRight(const Panel* p);
    bool pictureColumn(const Panel* p, int x);
    std::map<long, float> cursorRooms;  // a group of touching windows (by its place): its cursor's room
    RectF ds(float x, float y, float w, float h);
    static std::wstring plain(const std::wstring& t);

    // every sprite of the frame being laid out (the panels keep only the square ones)
    std::vector<const Spr*> allSprites;
    // the size of the last cursor arrow seen (DS pixels)
    float arrowW = 0, arrowH = 0;
    const Spr* cursorSprite(Panel* p, const Cur& cur);
    bool partOfPicture(Panel* p, const Spr* sp);
    void drawSprite(Canvas& c, const Spr* sp, float x, float y, float scale);
    void drawChevron(Canvas& c, float x, float y, float a);
    static constexpr wchar_t COIN = 0x246A;  // the game's coin character
    static constexpr uint32_t PANEL_FILL = 0xdc0e1116;
    void drawPanel(Canvas& c, const RectF& r);
    std::vector<const Spr*> yesNoPictures();
    void drawYesNo(Canvas& c, bool no);

    float messageTop = FLOAT_MAX;  // the message box's top (its speaker tab's) this frame
    int talkChara = -1;            // the sprite (data/CHR/hNNN) of the town character talked to; -1: none
    bool haveSpeakerLabels = false;
    std::map<int, std::wstring> speakerLabels;
    long long speakerLabelsTime = 0;
    long long speakerCheckedAt = 0, speakerFileTime = 0;  // speakerLabel's files, looked at once a second
    bool speakerDebug = false;
    std::wstring speakerLabel(int chara);
    static bool speaker(const std::wstring& page, std::wstring& name);

    static constexpr wchar_t LINE_BREAK = 1;  // the game's line breaks in the page text
    std::vector<int> lineStarts, lineEnds;
    void drawMessage(Canvas& c, RowP f);
};

HudView::HudView() {
    text.setTypeface(Paint::SERIF);
    text.setColor(Color::rgb(242, 240, 236));
    text.setShadowLayer(3.0f, 1.5f, 2.0f, Color::argb(200, 0, 0, 0));
    line.setStyle(Paint::STROKE);
    hurt.setColorFilter(ColorFilter::lighting(0xffff6060, 0x00400000));
    fallen.setColorFilter(ColorFilter::saturation(0));
    fallen.setAlpha(150);
}

void HudView::onDraw(Canvas& c) {
    frame++;
    rowArena.clear();
    panelArena.clear();
    listArena.clear();
    spriteArena.clear();
    std::wstring desc = utf8_to_w(native_hud_sprites(atlasPx.data()));
    if (contains(desc, L"\nsprite\t")) atlas->setPixels(atlasPx.data(), 0, ATLAS, 0, 0, ATLAS, ATLAS);
    if (contains(desc, L"\npanel\t")) {
        native_hud_windows(winPx.data(), picPx.data());
        winBmp->setPixels(winPx.data(), 0, 256, 0, 0, 256, 384);
        picBmp->setPixels(picPx.data(), 0, 256, 0, 0, 256, 384);
    }
    battle = false;
    book = false;
    screens = false;
    start = false;
    message = false;
    talkChara = -1;
    messageTop = FLOAT_MAX;
    stripBottom = pcpanel::strip_bottom(getHeight());
    stripRight = pcpanel::strip_right(getHeight());
    allSprites.clear();
    itemLists.clear();
    plateRows.clear();
    plateInfo.clear();
    allCursors.clear();
    turnRows.clear();
    partyRows.clear();
    std::vector<Panel*> panels;
    std::vector<RowP> rows;
    for (const std::wstring& row : split_all(desc, L'\n')) {
        if (row.empty()) continue;
        RowP fp = newRow(split_all(row, L'\t'));
        const Row& f = *fp;
        rows.push_back(fp);
        if (f[0] == L"talk" && f.size() >= 2) talkChara = static_cast<int>(num(f[1]));
        if (f[0] == L"panel" && f.size() >= 5) {
            Panel* p = newPanel();
            p->x = num(f[1]), p->y = num(f[2]), p->w = num(f[3]), p->h = num(f[4]);
            if (p->y < 192 && p->y + p->h > 192) {
                // over both DS screens (the shops' windows touch): a panel each, placed apart
                Panel* q = newPanel();
                q->x = p->x, q->y = 192, q->w = p->w, q->h = p->y + p->h - 192;
                p->h = 192 - p->y;
                panels.push_back(q);
            }
            panels.push_back(p);
        }
        if (f[0] == L"items" && f.size() >= 6) {
            listArena.push_back(ItemList());
            ItemList* l = &listArena.back();
            l->active = static_cast<int>(num(f[1]));
            int n = static_cast<int>((f.size() - 2) / 4);
            for (int i = 0; i < n; i++)
                l->rects.push_back({num(f[2 + 4 * i]), num(f[3 + 4 * i]), num(f[4 + 4 * i]), num(f[5 + 4 * i])});
            itemLists.push_back(l);
        }
    }
    for (RowP f : rows)
        if ((*f)[0] == L"restart" && !restarting) {
            restarting = true;  // the game asks for a power cycle
            restartWanted = true;
            return;
        }
    debugLines.clear();
    for (RowP f : rows)
        if ((*f)[0] == L"debug" && f->size() >= 2) debugLines.push_back((*f)[1]);
    for (RowP f : rows)
        if ((*f)[0] == L"dark") {  // the game's screen black (a fade): nothing over it
            drawDebug(c);
            drawAchievements(c);
            return;
        }
    for (RowP fp : rows) {
        const Row& f = *fp;
        if (f[0] == L"mode") {
            battle = battle_now = f.size() > 1 && f[1] == L"battle";
            start = f.size() > 1 && f[1] == L"start";
            book = f.size() > 1 && f[1] == L"book";
            screens = f.size() > 1 && f[1] == L"screens";
        } else if (f[0] == L"turn" && f.size() >= 5) {
            turnRows.push_back(fp);
        } else if (f[0] == L"pm" && f.size() >= 4) {
            partyRows.push_back(fp);
        } else if (f[0] == L"message") {
            message = true;
            drawMessage(c, fp);
        } else if (f[0] == L"yesno" && f.size() >= 2) {
            // (drawn after the windows: on the start menus the game's own may be in a DS window)
        } else if (f[0] == L"label" && f.size() >= 4) {
            // battle: the enemies' name plates (sprites over the battlefield, at the label's
            // row of the lower screen), shown over the enemies (plates())
            if (battle) {
                plateRows.push_back(num(f[2]) + 192);
                if (f.size() >= 11 && !f[4].empty()) plateInfo.push_back(fp);  // the monster's book line
            } else {
                for (Panel* p : panels)
                    if (p->contains(num(f[1]) + 4, num(f[2]) + 4)) {
                        p->labels.push_back(fp);
                        break;
                    }
            }
        } else if (f[0] == L"text" && f.size() >= 5) {
            for (Panel* p : panels)
                if (p->contains(num(f[1]) + 2, num(f[2]) + 4)) {
                    p->texts.push_back(fp);
                    break;
                }
        } else if (f[0] == L"sprite" && f.size() >= 8) {
            spriteArena.push_back(Spr{num(f[1]), num(f[2]), num(f[3]), num(f[4]), num(f[5]), num(f[6]), num(f[7]),
                                      f.size() >= 9 ? num(f[8]) : 0});
            const Spr* sp = &spriteArena.back();
            allSprites.push_back(sp);
            // a menu icon (drawn with the 3D engine), or a sprite: the cursor arrow,
            // up to 32 square (wider ones are text and window shadows)
            if ((*sp)[6] == 1 || ((*sp)[2] == (*sp)[3] && (*sp)[2] <= 32))
                for (Panel* p : panels)
                    if (p->contains((*sp)[0] + (*sp)[2] / 2, (*sp)[1] + (*sp)[3] / 2)) {
                        p->sprites.push_back(sp);
                        break;
                    }
        } else if (f[0] == L"cursor" && f.size() >= 3) {
            float cx = num(f[1]), cy = num(f[2]);
            allCursors.push_back({cx, cy});
            // the arrow display's screen is not always the one it points at (battle
            // targets: given on the bottom screen, the names are on the top one)
            bool placed = false;
            for (Panel* p : panels)
                if (p->contains(cx + 6, cy)) {
                    p->cursors.push_back({cx, cy});
                    placed = true;
                    break;
                }
            if (!placed && cy >= 192)
                for (Panel* p : panels)
                    if (p->contains(cx + 6, cy - 192)) {
                        p->cursors.push_back({cx, cy - 192});
                        break;
                    }
        }
    }
    if (book) {
        if (!panels.empty()) drawBook(c);  // (none: nothing written on the page, winBmp an older frame's)
        drawDebug(c);
        drawAchievements(c);
        return;
    }
    bool yesNo = false;
    int yesNoCursor = 0;
    for (RowP f : rows)
        if ((*f)[0] == L"yesno") {
            yesNo = true;
            yesNoCursor = f->size() > 1 ? static_cast<int>(num((*f)[1])) : 0;
        }
    // windows holding one of the game's item lists: drawn natively (the start menus so far)
    for (Panel* p : panels)
        for (ItemList* l : itemLists) {
            bool in = !l->rects.empty();
            for (const auto& q : l->rects) in &= p->contains(q[0] + q[2] / 2, q[1] + q[3] / 2);
            if (in) {
                p->list = l;
                break;
            }
        }
    // every window is drawn natively: the start menus' with an item list as HD lists
    // (nativeMenu), the rest as the game lays them out (pictureMenu)
    for (Panel* p : panels) joinRuns(p->texts);
    hasCardMark = false;
    cardCursor = nullptr;
    if (battle) {
        bool commands = false;  // the command window (its windows 72 wide on the lower screen)
        for (Panel* p : panels) commands |= p->y >= 320 && p->w == 72 && !p->texts.empty();
        for (Panel* p : panels) {
            // the member choosing: the name strip left of the commands (DS x 0)
            if (commands && p->y >= 344 && p->x < 32)
                for (RowP f : p->texts)
                    if (is_name8(trim(plain((*f)[4])))) cardMark = trim(plain((*f)[4])), hasCardMark = true;
            for (const Cur& cur : p->cursors) {
                const Spr* sp = cursorSprite(p, cur);
                if (sp != nullptr && cardCursor == nullptr) {
                    cardCursor = sp;
                    cardCursorDx = (*sp)[0] + (*sp)[2] / 2 - cur[0];
                }
            }
        }
        for (Panel* p : panels) {
            // an ally targeted: the game's cursor in the status window, on a member's name
            if (!isStatus(p) || p->cursors.empty()) continue;
            const Cur& cur = p->cursors[0];
            float best = 1e9f;
            for (RowP f : p->texts) {
                std::wstring t = trim(plain((*f)[4]));
                if (!is_name8(t)) continue;
                float d = std::fabs(num((*f)[1]) - cur[0]) + std::fabs(num((*f)[2]) + 4 - cur[1]) * 4;
                if (d < best) {
                    best = d;
                    cardMark = t, hasCardMark = true;
                }
            }
        }
    }
    pcpanel::mark(hasCardMark ? cardMark : std::wstring());
    std::vector<Panel*> shown;
    bool lists = false;
    std::vector<RectF> rects;
    for (Panel* p : panels) {
        // a frame with nothing in it now (the DS shows it empty); drawn natively, what the
        // game rendered into it counts (texts not recorded: the battle's Flee and Tactics)
        if (p->empty() && !hasContent(p)) continue;
        // battle: the DS's name and HP gauge strip at the bottom left (with the chosen
        // command's tab while targeting); the party card shows HP instead
        // (at the left edge: the command windows beside it are as low)
        // (during the actions each member has one, side by side: 64 wide, the
        // command windows beside them 72)
        if (battle && p->y >= 344 && p->h <= 32 && p->w <= 64) continue;
        // battle: the box above the battlefield (the command and its target): the
        // name plates and the target arrow over the enemies instead
        if (battle && p->y + p->h <= 96) continue;
        if (!screens && isStatus(p)) continue;  // the party's windows show it instead
        if (!screens && !start && !battle && isGold(p) && stripBottom > 0) continue;  // (and the gold)
        shown.push_back(p);
        if (battle && p->y >= 192 && p->h > 96) {
            lists = true;
            compact(p);
        }
        if (!start && !screens) {
            p->iconDx = iconRoom(p);
            p->grow = iconOverhang(p);
        }
        rects.push_back(start && p->list != nullptr ? nativeMenu(nullptr, p, nullptr) : dsMenuRect(p));
    }
    if (!lists) listAt = {};
    // touching windows (the field menu's buttons, the item menu's): laid out as one
    if (!start && !screens) groupTouching(shown, rects);
    if (screens) layoutScreens(shown, rects);
    else if (!battle && !start) layoutDs(shown, rects);
    else separate(shown, rects);
    if (message && !battle && !screens) keepAboveMessage(shown, rects);
    // the groups' windows, each where it is in its group
    for (int k = static_cast<int>(shown.size()) - 1; k >= 0; k--) {
        Panel* g = shown[k];
        if (g->members.empty()) continue;
        RectF gr = rects[k];
        rects.erase(rects.begin() + k);
        shown.erase(shown.begin() + k);
        float s = dsPixel();
        for (Panel* m : g->members) {
            float l = gr.left + (m->x + m->shift - g->x) * s, t = gr.top + (m->y - m->up - g->y) * s;
            shown.insert(shown.begin() + k, m);
            rects.insert(rects.begin() + k, RectF(l, t, l + (m->padL + m->w + m->grow) * s, t + m->shownH() * s));
        }
    }
    std::vector<const Spr*> skip;  // the game's yes/no pictures (ours is drawn instead)
    if (yesNo) skip = yesNoPictures();
    for (size_t k = 0; k < shown.size(); k++) {
        if (start && shown[k]->list != nullptr) nativeMenu(&c, shown[k], &rects[k]);
        else pictureMenu(c, shown[k], rects[k], yesNo && !skip.empty() ? &skip : nullptr);
    }
    drawPlates(c, plates());
    // the yes/no: ours (on the start menus, with a window shown)
    if (yesNo && (!start || !shown.empty())) drawYesNo(c, yesNoCursor == 1);
    if (battle && show_battle_party) drawBattleParty(c);
    if (battle) drawTurns(c);
    if (battle) drawBattleSpeed(c, rects);
    // Superseded 2026-12-28 by the party's windows (panel.cpp): the party shown in one look, in
    // one place. The cards' code is below, out of the build (#if 0).
    // if (status) drawPartyCards(c, rects);
    if (battle && !plateInfo.empty()) drawPlateInfo(c);
    drawDebug(c);
    drawAchievements(c);
}

Bitmap* HudView::badge(const std::wstring& url) {
    if (url.empty()) return nullptr;
    std::string u = w_to_utf8(url);
    auto it = badges.find(u);
    if (it != badges.end()) return it->second.get();
    std::vector<uint32_t> px;
    int w = 0, h = 0;
    if (!native_ra_badge(u, px, w, h) || w <= 0 || h <= 0 || px.size() < static_cast<size_t>(w) * h) return nullptr;
    if (badges.size() > 32) badges.clear();
    return (badges[u] = Bitmap::createBitmap(px.data(), 0, w, w, h)).get();
}

/**
 * An unlock (or the game's progress at the start, a mastery, a connection
 * notice) at the top middle: badge, a small gold heading, the title and
 * its description; it slides down, stays a few seconds, slides back.
 */
void HudView::drawAchievements(Canvas& c) {
    std::string ev = native_ra_events();
    if (!ev.empty())
        for (const std::wstring& l : split_all(utf8_to_w(ev), L'\n'))
            if (!l.empty()) raQueue.push_back(split_all(l, L'\t'));  // kind, title, text, badge URL, points
    long long now = uptime_ms();
    if (raOn && now - raSince > raLife(raShown[0])) raOn = false;
    if (!raOn && !raQueue.empty()) {
        raShown = raQueue.front();
        raQueue.pop_front();
        raOn = true;
        raSince = now;
        badge(raShown.size() > 3 ? raShown[3] : std::wstring());  // (starts loading it)
    }
    if (!raOn || raShown.size() < 5) return;
    const Row& f = raShown;
    long long life = raLife(f[0]), t = now - raSince;
    float in = std::min(1.0f, std::min(t, life - t) / 300.0f);  // the slide, in and out
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    // in the game's letters: the heading, the title, the description on up to two lines
    float k = std::max(1.0f, dsPixel() - 1), lh = (gameFont.cellH + 1) * k;
    float bw = w * 0.42f, pad = 6 * k, bh = 4 * lh + 2 * pad;
    RectF r((w - bw) / 2, 0, (w + bw) / 2, bh);
    r.offset(0, -bh + in * (bh + h * 0.02f));
    drawPanel(c, r);
    float x = r.left + pad;
    Bitmap* b = badge(f[3]);
    if (b != nullptr) {
        float s = bh - 2 * pad;
        c.drawBitmap(*b, nullptr, RectF(x, r.top + pad, x + s, r.top + pad + s), &badgePaint);
        x += s + pad * 1.2f;
    }
    std::wstring head;
    if (f[0] == L"unlock") head = L"Achievement unlocked" + (f[4].empty() ? std::wstring() : L"   " + f[4] + L" points");
    else if (f[0] == L"mastered") head = L"Mastered";
    else if (f[0] == L"progress") head = L"Progress";
    else head = L"RetroAchievements";
    float right = r.right - pad * 1.4f, y = r.top + pad;
    gameFont.setColor(0xfff8d048);
    gameFont.drawFit(c, head, x, y, right, k);
    y += lh;
    gameFont.setColor(Color::rgb(242, 240, 236));
    gameFont.drawFit(c, f[1], x, y, right, k);
    y += lh;
    gameFont.setColor(Color::rgb(200, 196, 186));
    std::wstring rest = f[2];
    int end = static_cast<int>(rest.size());
    while (end > 0 && x + gameFont.width(rest, 0, end, k) > right) end--;
    if (end < static_cast<int>(rest.size())) {
        size_t sp = rest.rfind(L' ', end);
        if (sp != std::wstring::npos && sp > 0) end = static_cast<int>(sp);
        gameFont.draw(c, rest.substr(0, end), x, y, k);
        y += lh;
        rest = trim(rest.substr(end));
    }
    gameFont.drawFit(c, rest, x, y, right, k);
}

/** How long a pop-up stays (ms). */
long long HudView::raLife(const std::wstring& kind) {
    return kind == L"progress" ? 2500 : kind == L"mastered" ? 7000 : 5000;
}

void HudView::drawDebug(Canvas& c) {
    if (debugLines.empty()) return;
    float size = getHeight() / 40.0f;
    debugText.setTypeface(Paint::MONOSPACE);
    debugText.setTextSize(size);
    debugText.setColor(Color::rgb(200, 255, 200));
    float w = 0;
    for (const std::wstring& s : debugLines) w = std::max(w, debugText.measureText(s));
    float pad = size * 0.4f, lh = size * 1.25f;
    fill.setShader(nullptr);
    fill.setStyle(Paint::FILL);
    fill.setColor(Color::argb(170, 0, 0, 0));
    box.set(pad, pad, pad * 3 + w, pad * 3 + lh * debugLines.size());
    c.drawRoundRect(box, pad, pad, fill);
    for (size_t i = 0; i < debugLines.size(); i++) c.drawText(debugLines[i], pad * 2, pad * 2 + lh * (i + 0.8f), debugText);
}

/**
 * Battle: along the top edge, right of the party's windows (where the turn order
 * is once the round starts), the enemy group's monster book line: times defeated,
 * EXP, gold and the drop ("???" until known). With several groups the one the
 * target arrow is on.
 */
void HudView::drawPlateInfo(Canvas& c) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), k = std::max(1.0f, dsPixel() - 1);
    RowP target = nullptr;
    float best = 24;
    for (RowP f : plateInfo)
        for (const Cur& cur : allCursors)
            for (float dy : {0.0f, -192.0f}) {  // the arrow may be given on the other screen
                float d = std::fabs(cur[0] + 8 - num((*f)[1])) + std::fabs(cur[1] + dy - num((*f)[2]) - 8);
                if (d < best) {
                    best = d;
                    target = f;
                }
            }
    for (RowP fp : plateInfo) {
        if (plateInfo.size() > 1 && fp != target) continue;
        const Row& f = *fp;
        // f: label x y text | name kills drops exp gold drop met
        std::wstring drop = f[9] == L"?" ? L"???" : f[9].empty() ? L"none" : f[9];
        std::wstring s = DqStyle::title(trim(plain(f[4]))) + L"   Defeated " + f[5] + L"   " + f[7] + L" EXP   " + f[8] + std::wstring(1, COIN) + L"   Drop: " + drop;
        float tw = gameFont.width(s, k), pad = 4 * k, bh = gameFont.cellH * k + 2 * pad;
        float x = std::max(w * 0.025f, stripRight + h * 0.012f) + 2 * pad, y = 6 * dsPixel();
        box.set(x - 2 * pad, y, x + tw + 2 * pad, y + bh);
        drawPanel(c, box);
        gameFont.setColor(Color::rgb(242, 240, 236));
        gameFont.draw(c, s, x, y + pad, k);
    }
}

/**
 * Battle: the enemies' name plates with the target arrow, as the DS draws
 * them over the enemies (sprites on the battlefield's screen, the lower
 * one), where the enemies are in the HD battle view: the game's battle
 * camera is 16:9 already (wide.cpp), so DS x 0-256 spans the view's width.
 * Each a menu entry (source rect, then the view rect as fractions).
 */
std::vector<std::array<float, 8>> HudView::plates() {
    std::vector<std::array<float, 8>> out;
    std::vector<float> done;
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), k = dsPixel();
    float vw = w, vh = w * 9 / 16;
    if (vh > h) {
        vh = h;
        vw = h * 16 / 9;
    }
    float ox = (w - vw) / 2, oy = (h - vh) / 2;
    for (float row : plateRows) {
        bool seen = false;
        for (float d : done) seen |= std::fabs(d - row) < 4;
        if (seen) continue;
        done.push_back(row);
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (const Spr* spp : allSprites) {
            const Spr& sp = *spp;
            if (sp[6] == 1 || sp[3] > 16 || sp[1] < row - 6 || sp[1] > row + 14) continue;
            x0 = std::min(x0, sp[0]), y0 = std::min(y0, sp[1]);
            x1 = std::max(x1, sp[0] + sp[2]), y1 = std::max(y1, sp[1] + sp[3]);
        }
        if (x0 > x1) continue;
        x0 = std::max(x0, 0.0f), x1 = std::min(x1, 256.0f), y1 = std::min(y1, 384.0f);
        float cx = ox + (x0 + x1) / 2 / 256 * vw, cy = oy + ((y0 + y1) / 2 - 192) / 192 * vh;
        float dw = (x1 - x0) * k, dh = (y1 - y0) * k;
        float l = std::max(w * 0.01f, std::min(cx - dw / 2, w * 0.99f - dw));
        out.push_back({x0, y0, x1 - x0, y1 - y0, l / w, (cy - dh / 2) / h, dw / w, dh / h});
    }
    return out;
}

/**
 * The name plates (plates(): DS source, view place) drawn from their sprites
 * at whole view pixels a DS pixel, the game's order (the first sprite on
 * top), the see-through ones (the plates' backs) half see-through.
 */
void HudView::drawPlates(Canvas& c, const std::vector<std::array<float, 8>>& pl) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), k = dsPixel();
    for (const auto& q : pl) {
        float l = q[4] * w, t = q[5] * h;
        for (int prio = 3; prio >= 0; prio--)  // back to front: priority, then the later sprites
            for (int i = static_cast<int>(allSprites.size()) - 1; i >= 0; i--) {
                const Spr& sp = *allSprites[i];
                if (sp[7] != prio || sp[6] == 1 || sp[3] > 16 || sp[0] + sp[2] <= q[0] || sp[0] >= q[0] + q[2] ||
                    sp[1] + sp[3] <= q[1] || sp[1] >= q[1] + q[3])
                    continue;
                pixels.setAlpha(sp[6] == 2 ? 128 : 255);
                drawSprite(c, &sp, l + (sp[0] + sp[2] - q[0]) * k, t + (sp[1] + sp[3] / 2.0f - q[1]) * k, k);
            }
        pixels.setAlpha(255);
    }
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-2): for windows copied from the DS's picture;
// every window is drawn natively since 740862c3, so this changed nothing.
// Out of the build, kept for reference.
#if 0
/**
 * Sprites drawn across a window's edge (the battle portrait reaches above the
 * command window): mostly inside, the window takes them in; mostly outside,
 * it stops short of them (else a sliver of them shows with it).
 */
void HudView::fitToSprites(std::vector<Panel*>& panels) {
    // the sprites in touching groups (a portrait is several)
    std::vector<std::array<float, 4>> groups;
    for (const Spr* spp : allSprites) {
        const Spr& sp = *spp;
        if (sp[6] == 1) continue;  // menu icons (3D)
        std::array<float, 4> g = {sp[0], sp[1], sp[0] + sp[2], sp[1] + sp[3]};
        for (int i = static_cast<int>(groups.size()) - 1; i >= 0; i--) {
            const std::array<float, 4> o = groups[i];
            if (g[0] <= o[2] && o[0] <= g[2] && g[1] <= o[3] && o[1] <= g[3]) {
                g[0] = std::min(g[0], o[0]), g[1] = std::min(g[1], o[1]);
                g[2] = std::max(g[2], o[2]), g[3] = std::max(g[3], o[3]);
                groups.erase(groups.begin() + i);
            }
        }
        groups.push_back(g);
    }
    for (Panel* p : panels) {
        if (p->nat) continue;  // drawn natively: its sprites drawn with it
        for (const auto& g : groups) {
            float ix = std::min(g[2], p->x + p->w) - std::max(g[0], p->x);
            float iy = std::min(g[3], p->y + p->h) - std::max(g[1], p->y);
            if (ix <= 0 || iy <= 0) continue;
            if (g[1] >= p->y && g[3] <= p->y + p->h && g[0] >= p->x && g[2] <= p->x + p->w) continue;  // inside
            if ((g[1] < 192) != (p->y < 192)) continue;  // another screen
            if (ix * iy * 2 >= (g[2] - g[0]) * (g[3] - g[1])) {
                float x0 = std::min(p->x, g[0]), y0 = std::min(p->y, g[1]);
                p->w = std::max(p->x + p->w, g[2]) - x0, p->h = std::max(p->y + p->h, g[3]) - y0;
                p->x = x0, p->y = y0;
            } else if (g[1] > p->y) {
                p->h = g[1] - p->y;  // below its top: the window ends above them
            } else if (g[3] < p->y + p->h) {
                p->h = p->y + p->h - g[3], p->y = g[3];
            }
        }
    }
}
#endif

/**
 * Texts the game drew a character at a time (the adventure logs: "1", ":",
 * "AA"; the play time digit by digit) joined into one: on the same line,
 * each starting where the one before ends (about 6 DS pixels a character),
 * after a piece of at most 3 characters (texts that just touch stay apart).
 */
void HudView::joinRuns(std::vector<RowP>& texts) {
    java_sort(texts, [](RowP a, RowP b) {
        float ya = num((*a)[2]), yb = num((*b)[2]);
        return ya != yb ? fcmp(ya, yb) : fcmp(num((*a)[1]), num((*b)[1]));
    });
    std::vector<RowP> out;
    RowP run = nullptr;
    float end = 0;
    int last = 0;  // the characters of the piece before: only pieces of 1-3 join
    for (RowP f : texts) {
        float x = num((*f)[1]);
        if (run != nullptr && last <= 3 && num((*run)[2]) == num((*f)[2]) && (*run)[3] == (*f)[3] && x >= end - 12 &&
            x <= end + 3) {
            run = newRow(Row{(*run)[0], (*run)[1], (*run)[2], (*run)[3], (*run)[4] + (*f)[4]});
            out.back() = run;
        } else {
            run = f;
            out.push_back(f);
        }
        last = static_cast<int>(plain((*f)[4]).size());
        end = x + 6 * last;
    }
    texts = out;
}

/**
 * Where a window goes in the 16:9 view (fractions of the view), like the
 * remakes: the command menu top left and large, gold under it, a
 * character's status bottom left; anything else stays where the DS had it.
 */
RectF HudView::layout(Panel* p) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    std::wstring t = plain(p->all());
    if (battle) {
        // the remakes' battle screen: commands left, party right, names on top
        if (p->y >= 192) return RectF(w * 0.04f, h * 0.60f, w * 0.40f, h * 0.88f);
        if (p->y < 96) return RectF(w * 0.30f, h * 0.04f, w * 0.70f, h * 0.22f);
    }
    if (contains(t, L"Talk") && contains(t, L"Magic")) return RectF(w * 0.05f, h * 0.05f, w * 0.36f, h * 0.30f);
    if (isGold(p)) return RectF(w * 0.78f, h * 0.64f, w * 0.96f, h * 0.73f);
    // others: where the DS had them, in the 256x384 space as tall as the view
    return ds(p->x, p->y, p->w, p->h);
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
/**
 * The game's windows can touch (a menu and the tab of the command it came
 * from): split a window where a gap between its text rows is clearly
 * bigger than its usual row spacing, each part with its texts, labels and cursors.
 */
std::vector<HudView::Panel*> HudView::splitAtGaps(const std::vector<Panel*>& in) {
    std::vector<Panel*> out;
    for (Panel* p : in) {
        std::vector<float> ys;
        for (RowP f : p->texts) addCluster(ys, num((*f)[2]), 6);
        std::sort(ys.begin(), ys.end());
        // a gap clearly bigger than the window's usual row spacing (median)
        std::vector<float> gaps;
        for (size_t k = 1; k < ys.size(); k++) gaps.push_back(ys[k] - ys[k - 1]);
        std::vector<float> sorted(gaps);
        std::sort(sorted.begin(), sorted.end());
        float median = sorted.empty() ? 0 : sorted[sorted.size() / 2];
        float limit = std::max(30.0f, median * 1.4f);
        std::vector<float> cuts;
        for (size_t k = 1; k < ys.size(); k++)
            if (gaps[k - 1] > limit) cuts.push_back(ys[k] - 4);
        if (cuts.empty()) {
            out.push_back(p);
            continue;
        }
        float top = p->y;
        cuts.push_back(p->y + p->h);
        for (float cut : cuts) {
            Panel* q = newPanel();
            q->x = p->x, q->w = p->w, q->y = top, q->h = cut - top;
            for (RowP f : p->texts)
                if (num((*f)[2]) >= top - 4 && num((*f)[2]) < cut) q->texts.push_back(f);
            for (RowP f : p->labels)
                if (num((*f)[2]) >= top - 4 && num((*f)[2]) < cut) q->labels.push_back(f);
            for (const Cur& cu : p->cursors)
                if (cu[1] >= top && cu[1] < cut + 4) q->cursors.push_back(cu);
            for (const Spr* sp : p->sprites)
                if ((*sp)[1] + (*sp)[3] / 2 >= top && (*sp)[1] + (*sp)[3] / 2 < cut + 4) q->sprites.push_back(sp);
            out.push_back(q);
            top = cut;
        }
    }
    return out;
}
#endif

/**
 * HD rows are taller than the DS's, so a window can grow into the one
 * below it (the settings and the Misc. tab under them): in DS order, a
 * window overlapping one above it moves below it, and a stack that then
 * runs off the bottom moves up as a whole. Gold stays right, moved above
 * any window it overlaps.
 */
void HudView::separate(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    float h = static_cast<float>(getHeight()), gap = h * 0.012f, bottom = h * 0.97f;
    int n = static_cast<int>(ps.size());
    std::vector<bool> placed = cascade(ps, rs);
    std::vector<int> order(n);
    for (int k = 0; k < n; k++) order[k] = k;
    java_sort(order, [&](int a, int b) { return fcmp(ps[a]->y, ps[b]->y); });
    std::vector<int> group(n);
    for (int k = 0; k < n; k++) group[k] = k;
    for (int i = 0; i < n; i++) {
        int a = order[i];
        if (isGold(ps[a]) || placed[a]) continue;
        for (int j = 0; j < i; j++) {
            int b = order[j];
            if (isGold(ps[b])) continue;
            RectF& ra = rs[a];
            RectF& rb = rs[b];
            if (RectF::intersects(ra, rb)) {
                ra.offset(0, rb.bottom + gap - ra.top);
                group[a] = group[b];
            }
        }
    }
    for (int g = 0; g < n; g++) {
        if (placed[g]) continue;
        float over = 0;
        for (int k = 0; k < n; k++)
            if (group[k] == g) over = std::max(over, rs[k].bottom - bottom);
        if (over > 0)
            for (int k = 0; k < n; k++)
                if (group[k] == g) rs[k].offset(0, -over);
    }
    for (int k = 0; k < n; k++) {
        if (!isGold(ps[k])) continue;
        RectF& r = rs[k];
        for (int j = 0; j < n; j++)
            if (j != k && RectF::intersects(r, rs[j])) r.offset(0, rs[j].top - gap - r.bottom);
    }
}

/**
 * The field menu's windows (the DS's lower screen) at the top left, like
 * the command menu: the command menu, then the chosen command's tab
 * (Misc.: one line at the bottom of the DS screen), then the rest in DS
 * order, one under another; a window that would reach the party cards
 * starts a new column right of the ones before. Returns which it placed.
 */
std::vector<bool> HudView::cascade(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    int n = static_cast<int>(ps.size());
    std::vector<bool> placed(n, false);
    if (battle) return placed;
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), gap = h * 0.012f, limit = h * (stripBottom > 0 ? 0.80f : 0.78f);
    std::vector<int> col;
    for (int k = 0; k < n; k++) {
        Panel* p = ps[k];
        // (the start menus keep their place with a message too: the delete question)
        if (p->y >= 192 && !isGold(p) && (!message || start)) col.push_back(k);
    }
    java_sort(col, [&](int a, int b) {
        int ra = rank(ps[a]), rb = rank(ps[b]);
        return ra != rb ? ra - rb : fcmp(ps[a]->y, ps[b]->y);
    });
    const float top = start ? h * 0.05f : menuTop();
    float x = start ? w * 0.05f : menuLeft(), y = top, right = x;
    for (int k : col) {
        RectF& r = rs[k];
        if (y > top && y + r.height() > limit) {  // a new column
            x = right + gap;
            y = top;
        }
        r.offsetTo(x, y);
        y = r.bottom + gap;
        right = std::max(right, r.right);
        placed[k] = true;
    }
    return placed;
}

/** The cascade's order: the command menu, a command's tab, the rest. */
int HudView::rank(Panel* p) {
    std::wstring t = plain(p->all());
    if (contains(t, L"Talk") && contains(t, L"Magic")) return 0;
    std::vector<float> ys;
    for (RowP f : p->texts) addCluster(ys, num((*f)[2]), 6);
    return p->y >= 340 && ys.size() == 1 ? 1 : 2;
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
/** A text that is one of the panel's name plates (without its count). */
bool HudView::isLabelName(Panel* p, const std::wstring& t) {
    if (t.empty()) return false;
    for (RowP f : p->labels)
        if (starts_with(trim(plain((*f)[3])), t)) return true;
    return false;
}
#endif

/** The gold window (a number and G). */
bool HudView::isGold(Panel* p) { return p->texts.size() <= 2 && ends_with(trim(plain(p->all())), L"G"); }

/**
 * The party's status window (HP, MP, level; one column a member, so
 * 64-256 pixels wide): shown as party cards instead.
 */
bool HudView::isStatus(Panel* p) {
    std::wstring t = plain(p->all());
    return contains(t, L"HP") && contains(t, L"MP") && p->h <= 96;
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
/**
 * A BG menu window laid out compactly: the game's texts grouped into rows
 * and columns (by their DS positions), each column as wide as its widest
 * text, rows one HD line apart; the window sized to fit, at its layout
 * rectangle's top left. The cursor's chevron sits left of its item.
 * With no canvas it only measures (the window's rectangle); with `at`
 * it draws there.
 */
RectF HudView::drawMenuPanel(Canvas* c, Panel* p, const RectF* at) {
    float h = static_cast<float>(getHeight()), size = h * 0.040f, line = size * 1.32f, gap = size * 0.9f;
    float padX = h * 0.025f, padY = h * 0.018f, chev = size * 0.75f;
    text.setTextSize(size);
    // battle commands: the acting character's name becomes the window's title
    bool hasTitle = false;
    std::wstring title;
    std::vector<RowP> items;
    for (RowP f : p->texts) {
        // the acting character's name: left of the commands (DS x 8; the commands start at 72)
        if (battle && p->y >= 192 && num((*f)[1]) < 40 && p->texts.size() > 2 && is_name8(trim(plain((*f)[4]))))
            title = trim(plain((*f)[4])), hasTitle = true;
        else if (!p->labels.empty() && isLabelName(p, trim(plain((*f)[4])))) continue;  // the chosen target's name again
        else if (trim(plain((*f)[4])) == L"▼") continue;  // the DS's arrow from the action to the targets
        else items.push_back(f);
    }
    // name plates (battle targets) are one row, at the top plate's line (the DS staggers them)
    float labelY = 1e9f;
    for (RowP f : p->labels) labelY = std::min(labelY, num((*f)[2]));
    // rows and columns: distinct DS y (within 6 px) and x (within 10 px)
    std::vector<float> rowsY, colsX;
    for (RowP f : items) {
        addCluster(rowsY, num((*f)[2]), 6);
        addCluster(colsX, num((*f)[1]), 5);
    }
    if (!p->labels.empty()) addCluster(rowsY, labelY, 6);
    std::sort(rowsY.begin(), rowsY.end());
    std::sort(colsX.begin(), colsX.end());
    std::vector<float> colW(colsX.size());
    for (RowP f : items) {
        int k = cluster(colsX, num((*f)[1]), 5);
        colW[k] = std::max(colW[k], text.measureText(plain((*f)[4])));
    }
    // name plates (battle targets): one row per DS line, plates on the same line side by side
    std::map<RowP, float> labelX;  // offset from the row's left
    std::vector<float> rowLabelW(std::max<size_t>(1, rowsY.size()));
    std::vector<RowP> byX(p->labels);
    java_sort(byX, [](RowP a, RowP b) { return fcmp(num((*a)[1]), num((*b)[1])); });
    for (RowP f : byX) {
        int rk = std::max(0, cluster(rowsY, labelY, 6));
        if (rowLabelW[rk] > 0) rowLabelW[rk] += gap;
        labelX[f] = rowLabelW[rk];
        rowLabelW[rk] += text.measureText(plain((*f)[3]));
    }
    float labelW = 0;
    for (float v : rowLabelW) labelW = std::max(labelW, v);
    // the game's sprites: the cursor arrow (at a cursor), icons (left of an item on their row)
    float px = line / 16.0f;  // HD pixels a DS pixel (DS rows: 16 apart)
    std::set<const Spr*> arrows;
    for (const Cur& cur : p->cursors) {
        const Spr* a = cursorSprite(p, cur);
        if (a != nullptr) {
            arrows.insert(a);
            chev = std::max(chev, (*a)[2] * px * 0.9f + size * 0.25f);
        }
    }
    // icons: each with the nearest item on its row (the DS puts some right of
    // the name), drawn left of it, as tall as the row at most
    std::map<RowP, const Spr*> icon;
    std::vector<float> colIcon(colsX.size());
    for (const Spr* spp : p->sprites) {
        const Spr& sp = *spp;
        if (arrows.count(spp) || partOfPicture(p, spp)) continue;
        float cx = sp[0] + sp[2] / 2, cy = sp[1] + sp[3] / 2;
        RowP best = nullptr;
        float bestD = 1e9f;
        for (RowP f : items) {
            float d = std::fabs(num((*f)[1]) - cx);
            if (std::fabs(num((*f)[2]) + 6 - cy) <= std::max(10.0f, sp[3] / 2) && d < bestD) {
                best = f;
                bestD = d;
            }
        }
        if (best == nullptr || icon.count(best)) continue;
        icon[best] = spp;
        int k = cluster(colsX, num((*best)[1]), 5);
        colIcon[k] = std::max(colIcon[k], sp[2] * iconScale(spp, px, line) + size * 0.25f);
    }
    std::vector<float> colL(colsX.size());
    float contentW = 0;
    for (size_t k = 0; k < colW.size(); k++) {
        colL[k] = contentW + chev + colIcon[k];
        contentW = colL[k] + colW[k] + (k + 1 < colW.size() ? gap : 0);
    }
    // each item's left edge and the room left of it for its icon
    std::map<RowP, float> itemL, itemIcon;
    for (RowP f : items) {
        int ck = cluster(colsX, num((*f)[1]), 5);
        itemL[f] = colL[ck];
        itemIcon[f] = colIcon[ck];
    }
    if (start && !items.empty()) {
        // the start menus: as the DS placed them (scaled), each text pushed right
        // only as far as the one before it on its line needs
        float minX = 1e9f;
        for (RowP f : items) minX = std::min(minX, num((*f)[1]));
        std::vector<RowP> byPos(items);
        java_sort(byPos, [](RowP a, RowP b) {
            float ya = num((*a)[2]), yb = num((*b)[2]);
            return ya != yb ? fcmp(ya, yb) : fcmp(num((*a)[1]), num((*b)[1]));
        });
        contentW = 0;
        float end = 0, rowY = -1;
        for (RowP f : byPos) {
            if (num((*f)[2]) != rowY) {
                rowY = num((*f)[2]);
                end = 0;
            }
            float iw = icon.count(f) ? (*icon[f])[2] * iconScale(icon[f], px, line) + size * 0.25f : 0;
            float x = std::max(chev + (num((*f)[1]) - minX) * px, end + (end > 0 ? size * 0.3f : 0) + iw);
            itemL[f] = x;
            itemIcon[f] = iw;
            end = x + text.measureText(plain((*f)[4]));
            contentW = std::max(contentW, end);
        }
    }
    contentW = std::max(contentW, labelW);
    RectF r = layout(p);
    float titleH = hasTitle ? size * 0.85f : 0;
    r.right = r.left + padX * 2 + std::max(contentW, hasTitle ? size * 4 : 0);
    r.bottom = r.top + padY * 2 + titleH + std::max<size_t>(1, rowsY.size()) * line;
    if (!p->labels.empty() && items.empty()) r.offset(getWidth() / 2 - r.centerX(), 0);  // names: centred
    // gold: far right, just above the message box (its right edge with the cards' row)
    if (!battle && isGold(p)) r.offset(getWidth() * 0.96f - r.right, h * 0.73f - r.bottom);
    if (r.right > getWidth() * 0.97f) r.offset(getWidth() * 0.97f - r.right, 0);
    if (r.bottom > h * 0.97f) r.offset(0, h * 0.97f - r.bottom);
    if (c == nullptr) return r;
    if (at != nullptr) r.set(*at);
    drawPanel(*c, r);
    if (hasTitle) {
        text.setTextSize(size * 0.7f);
        text.setColor(Color::rgb(200, 196, 186));
        c->drawText(title, r.left + padX, r.top + padY + size * 0.6f, text);
        text.setTextSize(size);
    }
    float top = r.top + padY + titleH;
    for (RowP f : items) {
        int rk = cluster(rowsY, num((*f)[2]), 6), ck = cluster(colsX, num((*f)[1]), 5);
        int rgb = static_cast<int>(num((*f)[3]));
        text.setColor(Color::rgb((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255));
        std::wstring s2 = plain((*f)[4]);
        float x = r.left + padX + itemL[f];
        if (!start && is_amount(trim(s2))) x += colW[ck] - text.measureText(s2);  // numbers: right aligned
        c->drawText(s2, x, top + rk * line + size * 0.95f, text);
        auto ic = icon.find(f);
        if (ic != icon.end())
            drawSprite(*c, ic->second, r.left + padX + itemL[f] - size * 0.25f, top + rk * line + size * 0.6f,
                       iconScale(ic->second, px, line));
    }
    text.setColor(Color::rgb(242, 240, 236));
    for (RowP f : p->labels) {  // name plates (battle enemies): each row centred
        std::wstring s2 = plain((*f)[3]);
        int rk = std::max(0, cluster(rowsY, labelY, 6));
        c->drawText(s2, r.centerX() - rowLabelW[rk] / 2 + labelX[f], top + rk * line + size * 0.95f, text);
    }
    for (const Cur& cur : p->cursors) {
        RowP best = nullptr;  // the item on the cursor's line, nearest to its right
        for (RowP f : items) {
            float fy = num((*f)[2]), fx = num((*f)[1]);
            if (cur[1] >= fy - 2 && cur[1] <= fy + 14 && fx >= cur[0] - 4 && (best == nullptr || fx < num((*best)[1])))
                best = f;
        }
        if (best == nullptr) {
            // a name plate (battle target): the arrow sits 8 px below its line's top
            RowP lab = nullptr;
            for (RowP f : p->labels)
                if (std::fabs(cur[1] - (num((*f)[2]) + 8)) <= 8 &&
                    (lab == nullptr || std::fabs(num((*f)[1]) - cur[0]) < std::fabs(num((*lab)[1]) - cur[0])))
                    lab = f;
            if (lab == nullptr) continue;
            int rk = std::max(0, cluster(rowsY, labelY, 6));
            drawChevron(*c, r.centerX() - rowLabelW[rk] / 2 + labelX[lab] - size * 0.3f, top + rk * line + size * 0.6f,
                        size * 0.34f);
            continue;
        }
        int rk = cluster(rowsY, num((*best)[2]), 6);
        const Spr* a = cursorSprite(p, cur);
        float ax = r.left + padX + itemL[best] - itemIcon[best] - size * 0.15f, ay = top + rk * line + size * 0.6f;
        if (a != nullptr) drawSprite(*c, a, ax, ay, px * 0.9f);
        else drawChevron(*c, ax, ay, size * 0.34f);
    }
    return r;
}
#endif

/**
 * A window holding one of the game's item lists, drawn natively in the HD
 * style: the game's texts by DS line (6 px), each line with the item whose
 * band it is in (from its rectangle's top to the next one's: a log's
 * name, level and time, then its place), lines above the first item a
 * centred header; on a line the texts in the DS's order and spacing,
 * pushed apart where the game font needs more room. The selected item
 * shows the game's own cursor sprite (animated as the game animates it)
 * at its first line. Without a canvas it only measures (its rectangle at
 * the layout's top left); with `at` it draws there.
 */
RectF HudView::nativeMenu(Canvas* c, Panel* p, const RectF* at) {
    float h = static_cast<float>(getHeight()), k = std::max(1.0f, std::floor(h / 360.0f));
    float lineH = gameFont.cellH * k * 1.18f, padX = h * 0.028f, padY = h * 0.022f, cursorW = 12 * k;
    float kx = k * 1.25f, gap = k * 6;
    ItemList* l = p->list;
    // the texts by line
    std::vector<RowP> ts(p->texts);
    java_sort(ts, [](RowP a, RowP b) {
        float ya = num((*a)[2]), yb = num((*b)[2]);
        return std::fabs(ya - yb) > 6 ? fcmp(ya, yb) : fcmp(num((*a)[1]), num((*b)[1]));
    });
    std::vector<std::vector<RowP>> lines;
    std::vector<int> lineItem;
    float minX = 1e9f;
    for (RowP f : ts) minX = std::min(minX, num((*f)[1]));
    if (l != nullptr)
        for (const auto& q : l->rects) minX = std::min(minX, q[0]);
    float lastY = -1e9f;
    for (RowP f : ts) {
        float y = num((*f)[2]);
        if (lines.empty() || std::fabs(y - lastY) > 6) {
            lines.push_back(std::vector<RowP>());
            int item = -1;
            for (int i = 0; l != nullptr && i < static_cast<int>(l->rects.size()); i++) {
                float top = l->rects[i][1] - 6;
                float bottom = i + 1 < static_cast<int>(l->rects.size()) ? l->rects[i + 1][1] - 6
                                                                         : top + 6 + std::max(l->rects[i][3] * 2.2f, 20.0f);
                if (y >= top && y < bottom) item = i;
            }
            lineItem.push_back(item);
            lastY = y;
        }
        lines.back().push_back(f);
    }
    // each line's texts placed: DS spacing, pushed right past the one before
    std::vector<std::vector<float>> xs;
    float contentW = 0;
    for (const std::vector<RowP>& ln : lines) {
        std::vector<float> x(ln.size());
        float end = 0;
        for (size_t i = 0; i < ln.size(); i++) {
            std::wstring s = menuText((*ln[i])[4]);
            x[i] = std::max((num((*ln[i])[1]) - minX) * kx, i > 0 ? end + gap : 0.0f);
            end = x[i] + gameFont.width(s, k);
        }
        contentW = std::max(contentW, end);
        xs.push_back(x);
    }
    RectF r(0, 0, padX * 2 + cursorW + contentW, padY * 2 + std::max<size_t>(1, lines.size()) * lineH);
    RectF place = layout(p);
    r.offsetTo(isGold(p) ? place.right - r.width() : place.left, place.top);  // the gold: at the right
    if (c == nullptr) return r;
    if (at != nullptr) r.set(at->left, at->top, at->left + r.width(), at->top + r.height());
    drawPanel(*c, r);
    float left = r.left + padX + cursorW, y = r.top + padY;
    std::map<RowP, std::array<float, 2>> at2;  // texts' HD places
    for (size_t i = 0; i < lines.size(); i++) {
        const std::vector<RowP>& ln = lines[i];
        float ly = y + i * lineH;
        float shift = 0;
        if (l != nullptr && lineItem[i] < 0 && i == 0) {  // a title line: centred
            const std::vector<float>& x = xs[i];
            float w = x[x.size() - 1] + gameFont.width(menuText((*ln[ln.size() - 1])[4]), k);
            shift = (r.width() - padX * 2 - cursorW - w) / 2;
        }
        for (size_t j = 0; j < ln.size(); j++) {
            RowP f = ln[j];
            int rgb = static_cast<int>(num((*f)[3]));
            gameFont.setColor(0xff000000u | static_cast<uint32_t>(rgb));
            gameFont.draw(*c, menuText((*f)[4]), left + shift + xs[i][j], ly + (lineH - gameFont.cellH * k) / 2, k);
            at2[f] = {left + shift + xs[i][j], ly + lineH / 2};
        }
    }
    gameFont.setColor(Color::WHITE);
    // the game's cursor: its sprite where the DS has it, kept as far from the text
    // it points at (the selected item's first, else the next on its line) as there
    for (const Cur& cur : p->cursors) {
        const Spr* a = cursorSprite(p, cur);
        if (a == nullptr) continue;
        RowP to = nullptr;
        if (l != nullptr && l->active >= 0 && l->active < static_cast<int>(l->rects.size())) {
            const auto& q = l->rects[l->active];
            for (RowP f : ts)
                if (num((*f)[1]) + 2 >= q[0] && num((*f)[1]) < q[0] + q[2] && num((*f)[2]) + 4 >= q[1] &&
                    num((*f)[2]) < q[1] + q[3] &&
                    (to == nullptr || num((*f)[2]) < num((*to)[2]) - 6 ||
                     (std::fabs(num((*f)[2]) - num((*to)[2])) <= 6 && num((*f)[1]) < num((*to)[1]))))
                    to = f;
        }
        if (to == nullptr)
            for (RowP f : ts)
                if (num((*f)[1]) >= (*a)[0] && std::fabs(num((*f)[2]) + 6 - cur[1]) <= 8 &&
                    (to == nullptr || num((*f)[1]) < num((*to)[1])))
                    to = f;
        auto t = to == nullptr ? at2.end() : at2.find(to);
        if (t == at2.end()) break;
        float dx = ((*a)[0] + (*a)[2] - num((*to)[1])) * k, dy = ((*a)[1] + (*a)[3] / 2 - (num((*to)[2]) + 6)) * k;
        drawSprite(*c, a, t->second[0] + dx, t->second[1] + dy, k);  // x: its right edge
        break;
    }
    return r;
}

/**
 * A battle's list (spells, items): the rows with nothing on them left out, but
 * for a few between two lines, so the window stays low, under the monsters. The
 * rows seen in use since it opened count (the cursor and the help line come and
 * go: the window would change size with them).
 */
void HudView::compact(Panel* p) {
    const std::array<float, 4> at = {p->x, p->y, p->w, p->h};
    if (at != listAt) {
        listAt = at;
        listAge = 0;
    }
    // (its first frames may still hold what was there before)
    if (++listAge < 8) std::fill(listRows.begin(), listRows.end(), false);
    int x0 = std::max(0, static_cast<int>(p->x)), x1 = std::min(256, static_cast<int>(p->x + p->w));
    int y0 = std::max(0, static_cast<int>(p->y)), y1 = std::min(384, static_cast<int>(p->y + p->h));
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1 && !listRows[y]; x++)
            if (winPx[y * 256 + x] != 0 || picPx[y * 256 + x] != 0) listRows[y] = true;
    for (const Spr* s : allSprites)
        if ((*s)[6] != 2 && p->contains((*s)[0] + (*s)[2] / 2, (*s)[1] + (*s)[3] / 2))
            for (int y = std::max(y0, static_cast<int>((*s)[1])); y < std::min<int>(y1, static_cast<int>((*s)[1] + (*s)[3])); y++)
                listRows[y] = true;
    // the rows in use, and up to GAP blank ones before each run of them
    constexpr int GAP = 5;
    p->rows.clear();
    float up = 0;
    int from = y0;
    for (int y = y0; y < y1;) {
        if (listRows[y]) {
            y++;
            continue;
        }
        int e = y;
        while (e < y1 && !listRows[e]) e++;
        int blank = e - y, keep = std::min(blank, GAP);
        if (blank > keep) {
            p->rows.push_back({static_cast<float>(from), static_cast<float>(y + keep), up});
            up += blank - keep;
            from = e;
        }
        y = e;
    }
    if (from < y1) p->rows.push_back({static_cast<float>(from), static_cast<float>(y1), up});
    p->cut = up;
}

/** The game rendered something into the window (its character buffer or BG3), or a sprite is in it. */
bool HudView::hasContent(Panel* p) {
    int x0 = std::max(0, static_cast<int>(p->x)), y0 = std::max(0, static_cast<int>(p->y));
    int x1 = std::min(256, static_cast<int>(p->x + p->w)), y1 = std::min(384, static_cast<int>(p->y + p->h));
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++)
            if (winPx[y * 256 + x] != 0 || picPx[y * 256 + x] != 0) return true;
    for (const Spr* sp : allSprites)
        if ((*sp)[6] != 2 && p->contains((*sp)[0] + (*sp)[2] / 2, (*sp)[1] + (*sp)[3] / 2)) return true;
    return false;
}

/**
 * Windows drawn natively that touch on the DS (the field menu's six
 * buttons, the item menu's windows) become one group panel, laid out as
 * one window (their union, all their texts); their own places are kept
 * in it (expanded again after the layout). Not across the two screens.
 */
void HudView::groupTouching(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    int n = static_cast<int>(ps.size());
    std::vector<int> group(n);
    for (int i = 0; i < n; i++) group[i] = i;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            Panel *a = ps[i], *b = ps[j];
            if ((a->y < 192) != (b->y < 192)) continue;
            if (a->x <= b->x + b->w && b->x <= a->x + a->w && a->y <= b->y + b->h && b->y <= a->y + a->h) {
                int ga = group[i], gb = group[j];
                for (int k = 0; k < n; k++)
                    if (group[k] == gb) group[k] = ga;
            }
        }
    std::vector<Panel*> out;
    std::vector<RectF> outR;
    for (int i = 0; i < n; i++) {
        if (group[i] != i) {
            bool first = true;
            for (int k = 0; k < i; k++) first &= group[k] != group[i];
            if (!first) continue;
        }
        std::vector<Panel*> m;
        for (int k = 0; k < n; k++)
            if (group[k] == group[i]) m.push_back(ps[k]);
        if (m.size() == 1) {
            out.push_back(ps[i]);
            outR.push_back(rs[i]);
            continue;
        }
        Panel* g = newPanel();
        std::sort(m.begin(), m.end(), [](const Panel* a, const Panel* b) { return a->x < b->x; });
        // a column's icons moved right together (off its longest text), so they
        // stay a column; then each window wide enough for them
        for (Panel* a : m)
            for (Panel* b : m)
                if (std::fabs(a->x - b->x) < 1 && isButton(a)) a->iconDx = std::max(a->iconDx, b->iconDx);
        for (Panel* a : m) a->grow = iconOverhang(a);
        // the cursor's room on the left, the same in every window of the group
        // (it moves between them): as far as the DS draws it past a window's
        // left edge, the most seen for this group (its arrow bobs)
        float gx0 = 1e9f, gy0 = 1e9f;
        for (Panel* a : m) gx0 = std::min(gx0, a->x), gy0 = std::min(gy0, a->y);
        float& room = cursorRooms[static_cast<long>(gx0) * 1000 + static_cast<long>(gy0)];
        for (Panel* a : m)
            for (const Cur& cur : a->cursors)
                if (const Spr* sp = cursorSprite(a, cur)) room = std::max(room, std::min(24.0f, a->x + 3 - (*sp)[0]));
        for (Panel* a : m) a->padL = room;
        // those right of a widened one move over by as much (a column of
        // buttons stays a column)
        for (size_t a = 0; a < m.size(); a++)
            for (size_t b = 0; b < a; b++)
                if (m[b]->x + m[b]->w <= m[a]->x + 1)
                    m[a]->shift = std::max(m[a]->shift, m[b]->shift + m[b]->padL + m[b]->grow);
        // those under a compacted list move up with it
        for (Panel* a : m)
            for (Panel* b : m)
                if (b->y + b->h <= a->y + 1) a->up = std::max(a->up, b->cut);
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (Panel* p : m) {
            x0 = std::min(x0, p->x), y0 = std::min(y0, p->y);
            x1 = std::max(x1, p->x + p->shift + p->padL + p->w + p->grow), y1 = std::max(y1, p->y - p->up + p->shownH());
            g->texts.insert(g->texts.end(), p->texts.begin(), p->texts.end());
            g->labels.insert(g->labels.end(), p->labels.begin(), p->labels.end());
        }
        g->x = x0, g->y = y0, g->w = x1 - x0, g->h = y1 - y0;
        g->members = m;
        out.push_back(g);
        outR.push_back(dsMenuRect(g));
    }
    ps = out;
    rs = outR;
}

/**
 * A window drawn natively as the game lays it out, at a whole number of view
 * pixels a DS pixel: the HD panel, the game's rendering of its contents
 * (its window character buffer: texts, numbers, gauges) and the sprites in
 * it (the cursor as the game animates it, pictures, icons) where the game
 * puts them; not the yes/no's pictures (`skip`, drawn in their own box).
 */
void HudView::pictureMenu(Canvas& c, Panel* p, const RectF& r, const std::vector<const Spr*>* skip) {
    float k = dsPixel();
    drawPanel(c, r);
    // (the contents right of the cursor's room)
    float l = r.left + p->padL * k, t = r.top;
    // the pictures (icons) under the texts, those in the right half moved off them
    int mid = static_cast<int>(p->x + p->w / 2);
    // (all of it at once, or a compacted list's rows)
    std::vector<std::array<float, 3>> rows = p->rows;
    if (rows.empty()) rows.push_back({p->y, p->y + p->h, 0});
    for (const auto& q : rows) {
        const int y0 = static_cast<int>(q[0]), y1 = static_cast<int>(q[1]);
        const float t0 = r.top + (q[0] - q[2] - p->y) * k, t1 = t0 + (q[1] - q[0]) * k;
        src.set(static_cast<int>(p->x), y0, mid, y1);
        box.set(l, t0, l + (mid - p->x) * k, t1);
        c.drawBitmap(*picBmp, &src, box, &pixels);
        src.set(mid, y0, static_cast<int>(p->x + p->w), y1);
        box.set(l + (mid - p->x + p->iconDx) * k, t0, l + (p->w + p->iconDx) * k, t1);
        c.drawBitmap(*picBmp, &src, box, &pixels);
        src.set(static_cast<int>(p->x), y0, static_cast<int>(p->x + p->w), y1);
        box.set(l, t0, l + p->w * k, t1);
        c.drawBitmap(*winBmp, &src, box, &pixels);
    }
    for (int prio = 3; prio >= 0; prio--)  // back to front: priority, then the later sprites
        for (int i = static_cast<int>(allSprites.size()) - 1; i >= 0; i--) {
            const Spr& sp = *allSprites[i];
            if (sp[7] != prio || sp[6] == 2 || !p->contains(sp[0] + sp[2] / 2, sp[1] + sp[3] / 2)) continue;  // (not shades)
            bool skipped = false;
            if (skip != nullptr)
                for (const Spr* q : *skip) skipped |= q == &sp;
            float dx = p->iconDx > 0 && !isCursor(p, &sp) ? p->iconDx : 0;  // (an icon: off the text)
            float up = 0;  // (a compacted list: with the row it is on)
            for (const auto& q : p->rows)
                if (sp[1] + sp[3] / 2 >= q[0]) up = q[2];
            if (!skipped) drawSprite(c, &sp, l + (sp[0] + sp[2] + dx - p->x) * k, t + (sp[1] + sp[3] / 2.0f - up - p->y) * k, k);
        }
}

/**
 * The casino's games and the slime races: the view shows both DS screens' pictures side by
 * side, the upper at the left (gx3d::render_two: each half the view wide, from a twentieth
 * of its height down). Each window over its own screen's picture, where the DS has it; the
 * windows are a little smaller than the pictures (whole view pixels a DS pixel), so those
 * touching stay together, and each such group is centred where it was.
 */
void HudView::layoutScreens(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), k = dsPixel();
    float vw = w, vh = w * 9 / 16;
    if (vh > h) vh = h, vw = h * 16 / 9;
    float scale = vw / 512, ox = (w - vw) / 2, oy = (h - vh) / 2 + vh / 20;
    std::vector<int> group(ps.size());
    for (size_t i = 0; i < ps.size(); i++) group[i] = static_cast<int>(i);
    for (size_t i = 0; i < ps.size(); i++)
        for (size_t j = 0; j < i; j++) {
            const Panel &a = *ps[i], &b = *ps[j];
            if ((a.y < 192) != (b.y < 192)) continue;
            if (a.x > b.x + b.w + 1 || b.x > a.x + a.w + 1 || a.y > b.y + b.h + 1 || b.y > a.y + a.h + 1) continue;
            int from = group[i], to = group[j];
            for (int& g : group) if (g == from) g = to;
        }
    for (size_t i = 0; i < ps.size(); i++) {
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (size_t j = 0; j < ps.size(); j++) {
            if (group[j] != group[i]) continue;
            const Panel& p = *ps[j];
            x0 = std::min(x0, p.x), y0 = std::min(y0, p.y), x1 = std::max(x1, p.x + p.w), y1 = std::max(y1, p.y + p.h);
        }
        const Panel& p = *ps[i];
        bool lower = p.y >= 192;
        float cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
        float l = std::floor(ox + (lower ? vw / 2 : 0) + cx * scale - (cx - x0) * k) + (p.x - x0) * k;
        float t = std::floor(oy + (cy - (lower ? 192 : 0)) * scale - (cy - y0) * k) + (p.y - y0) * k;
        rs[i].set(l, t, l + p.w * k, t + p.h * k);
    }
}

/**
 * The Big Book of Beasts: the game writes in black ink straight onto its page (the lower
 * screen), with no windows, so none is drawn (issue 11). The whole screen's texts and the
 * cursor at their places on the page, at a whole number of view pixels a DS pixel (the
 * view is seldom a whole number of DS screens high: then a little smaller, about the middle).
 */
void HudView::drawBook(Canvas& c) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    float k = std::max(1.0f, std::floor(h / 192.0f));
    if (k * 192 < h * 0.7f) k = h / 192.0f;  // (a very small view: 1.9 would fall to 1)
    float l = std::floor((w - 256 * k) / 2), t = std::floor((h - 192 * k) / 2);
    src.set(0, 192, 256, 384);
    box.set(l, t, l + 256 * k, t + 192 * k);
    c.drawBitmap(*winBmp, &src, box, &pixels);
    for (int i = static_cast<int>(allSprites.size()) - 1; i >= 0; i--) {
        const Spr& sp = *allSprites[i];
        if (sp[6] != 0 || sp[1] < 192) continue;  // (not shades, nor what the 3D draws itself)
        drawSprite(c, &sp, l + (sp[0] + sp[2]) * k, t + (sp[1] - 192 + sp[3] / 2.0f) * k, k);
    }
}

/** A menu text in the message font's characters (plain()), a space after a label's colon ("1: AA"). */
std::wstring HudView::menuText(const std::wstring& t) {
    // the game's icon characters (the gold coin, HP, MP, Lv., arrows) stay: its font has them
    std::wstring b;
    size_t from = 0;
    for (size_t i = 0; i <= t.size(); i++) {
        wchar_t ch = i < t.size() ? t[i] : 0;
        if (i == t.size() || (ch >= 0x2460 && ch <= 0x24FF && ch != 0x24A8)) {
            b += plain(t.substr(from, i - from));
            if (i < t.size()) b += ch;
            from = i + 1;
        }
    }
    // replaceAll(":(?=[A-Za-z])", ": ")
    std::wstring out;
    for (size_t i = 0; i < b.size(); i++) {
        out += b[i];
        if (b[i] == L':' && i + 1 < b.size() &&
            ((b[i + 1] >= L'A' && b[i + 1] <= L'Z') || (b[i + 1] >= L'a' && b[i + 1] <= L'z')))
            out += L' ';
    }
    return out;
}

void HudView::addCluster(std::vector<float>& list, float v, float tol) {
    for (float u : list)
        if (std::fabs(u - v) <= tol) return;
    list.push_back(v);
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
int HudView::cluster(const std::vector<float>& list, float v, float tol) {
    for (size_t k = 0; k < list.size(); k++)
        if (std::fabs(list[k] - v) <= tol) return static_cast<int>(k);
    return 0;
}
#endif

Bitmap* HudView::portrait(const std::wstring& key) {
    auto it = portraits.find(key);
    if (it != portraits.end()) return it->second.get();
    auto miss = portraitMiss.find(key);
    if (miss != portraitMiss.end() && frame - miss->second < 30) return nullptr;  // (made on the game thread: asked again later)
    std::vector<uint32_t> d;
    int w = 0, h = 0;
    if (!native_portrait(w_to_utf8(key), d, w, h) || w <= 0 || h <= 0 || d.size() < static_cast<size_t>(w) * h) {
        portraitMiss[key] = frame;
        return nullptr;
    }
    if (portraits.size() > 64) portraits.clear();  // (monsters' keys are per battle)
    return (portraits[key] = Bitmap::createBitmap(d.data(), 0, w, w, h)).get();
}

/**
 * The walking party in a row along the bottom of the battlefield, between the
 * command window (left) and the party cards (right): each member's back view
 * marching in place; the one acting steps forward; a fallen one lies grey.
 */
void HudView::drawBattleParty(Canvas& c) {
    int n = static_cast<int>(partyRows.size());
    if (n == 0) return;
    // (testing: DQV_PARTY_TEST=4 shows the first members again up to a party of that many)
    static const int s_fill = test_env("DQV_PARTY_TEST") ? atoi(test_env("DQV_PARTY_TEST")) : 0;
    for (int k = 0; n < s_fill && n < 4; k++, n++) partyRows.push_back(partyRows[k]);
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    // a 32-pixel frame, on screen: as big as the monsters (the party stands nearer the
    // camera), a whole number of screen pixels a game pixel
    float size = std::max(32.0f, jround(h * 0.26f / 32) * 32.0f);
    float slot = size * 0.8f, cx = w * 0.55f, ground = h * 0.99f;
    // the arrangement in use: side by side at the bottom right, each member
    // turned up and to the left (turns.cpp, party_back)
    const bool side = battle_party_side;
    // (the furthest first: on the line the last member stands highest)
    for (int kk = 0; kk < n; kk++) {
        const int k = side ? n - 1 - kk : kk;
        const Row& f = *partyRows[k];
        Bitmap* strip = portrait(side ? L"s" + f[1].substr(1) : f[1]);
        if (strip == nullptr) continue;
        int fh = strip->getHeight(), frames = std::max(1, strip->getWidth() / fh);
        bool down = f[2] == L"0", acting = f[3] == L"1";
        int task = f.size() > 4 ? static_cast<int>(num(f[4])) : -1;
        bool hit = f.size() > 6 && f[6] == L"1";
        auto li = partyLift.find(f[1]);
        // the member choosing a command (the name beside the command window; the
        // cards' order is the rows'): half a step forward, the game's cursor over it
        const bool choosing = side && hasCardMark && k < 4 && trim(utf8_to_w(partyNames[k])) == cardMark;
        float goal = acting ? h * 0.05f : choosing ? h * 0.03f : 0;
        float lift = li == partyLift.end() ? goal : li->second + (goal - li->second) * 0.25f;
        partyLift[f[1]] = lift;
        // the strike: while its action's execute step runs (the game's swing, spell
        // or item effect), a lunge toward the enemies and back
        float lunge = 0, grow = 1;
        if (acting && task == 2) {
            auto s0 = strikeStart.find(f[1]);
            long long t0 = s0 == strikeStart.end() ? (strikeStart[f[1]] = frame) : s0->second;
            float t = (frame - t0) / static_cast<float>(STRIKE_FRAMES);
            if (t < 1) {
                float s = static_cast<float>(std::sin(3.14159265358979 * t));
                lunge = h * 0.07f * s;
                grow = 1 + 0.12f * s;
            }
        } else {
            strikeStart.erase(f[1]);
        }
        // taking a hit: a shake and a red flash
        float shake = 0;
        bool flash = false;
        if (hit) {
            auto h0 = hitStart.find(f[1]);
            long long t0 = h0 == hitStart.end() ? (hitStart[f[1]] = frame) : h0->second;
            long long t = frame - t0;
            if (t < 18) {
                shake = static_cast<float>(std::sin(t * 1.9)) * h * 0.012f * (1 - t / 18.0f);
                flash = (t / 3) % 2 == 0;
            }
        } else {
            hitStart.erase(f[1]);
        }
        // march in place: stand, step, stand, other step (three frames: 1 0 1 2)
        int fi = 0;
        static const int kMarch[4] = {1, 0, 1, 2};
        if (!down && frames >= 3) fi = kMarch[static_cast<int>((frame / 9) % 4)];
        else if (!down && frames == 2) fi = static_cast<int>((frame / 12) % 2);
        spriteSrc.set(fi * fh, 0, fi * fh + fh, fh);
        float x = cx + (k - (n - 1) / 2.0f) * slot + shake;
        float bottom = ground - lift - lunge;
        float floor = ground;
        if (side) {
            // along a line from the bottom's middle up to the right edge (the owner's
            // sketch, 2026-11-12): the first member lowest and nearest the middle, the
            // group about the line's middle; three or four stand closer. A step forward
            // goes up and a little left.
            const float step = size * (n <= 2 ? 0.80f : n == 3 ? 0.72f : 0.66f), along = k - (n - 1) / 2.0f;
            x = w * 0.5f + h * 0.44f + along * step - (lift + lunge) * 0.5f + shake;
            floor = h * 0.815f - along * step * 0.47f;
            bottom = floor - lift - lunge;
        }
        // a shadow on the ground
        fill.setColor(0x55000000);
        c.drawOval(x - size * 0.3f, floor - size * 0.07f, x + size * 0.3f, floor + size * 0.01f, fill);
        if (down) {  // lying on its side
            c.save();
            c.rotate(-90, x, floor - size * 0.25f);
            spriteDst.set(x - size / 2, floor - size * 0.75f, x + size / 2, floor + size * 0.25f);
            c.drawBitmap(*strip, &spriteSrc, spriteDst, &fallen);
            c.restore();
        } else {
            // (further up the line is further away: each a little smaller than the one before)
            float s = size * grow * (side ? 1.0f - 0.06f * k : 1.0f);
            spriteDst.set(x - s / 2, bottom - s, x + s / 2, bottom);
            c.drawBitmap(*strip, &spriteSrc, spriteDst, flash ? &hurt : &portraitSharp);
            if (choosing) {
                // the cursor turned to point down, its tip just over the head (the
                // game's own sprite as it spins; the chevron when there is none)
                float px = x, py = bottom - s * 0.98f;
                c.save();
                c.rotate(90, px, py);
                if (cardCursor != nullptr) {
                    drawSprite(c, cardCursor, px, py, size * 0.34f / (*cardCursor)[3]);
                } else {
                    float a = size * 0.09f, bob = (frame / 10) % 2 == 0 ? 0 : a * 0.5f;
                    drawChevron(c, px - bob, py, a);
                }
                c.restore();
            }
        }
    }
}

/**
 * "Battle Speed [L] Fast [R]" at the bottom left of a battle (L and R change it);
 * not while a menu's window reaches there (the items' and the spells').
 */
void HudView::drawBattleSpeed(Canvas& c, const std::vector<RectF>& menus) {
    float h = static_cast<float>(getHeight()), k = std::max(1.0f, dsPixel() - 1);
    int s = std::max(1, std::min(4, static_cast<int>(battle_speed)));
    float cell = gameFont.cellH * k, pad = 5 * k, gap = 7 * k, keyW = 13 * k;
    std::wstring title = L"Battle speed", value = BATTLE_SPEEDS[s - 1];
    float valueW = 0;
    for (const wchar_t* v : BATTLE_SPEEDS) valueW = std::max(valueW, gameFont.width(v, k));
    float total = gameFont.width(title, k) + gap + keyW + gap + valueW + gap + keyW;
    float x = 6 * dsPixel(), y = h * 0.985f - cell - pad * 2;
    box.set(x, y, x + total + pad * 4, y + cell + pad * 2);
    for (const RectF& m : menus)
        if (RectF::intersects(m, box)) return;
    drawPanel(c, box);
    x += pad * 2;
    y += pad;
    gameFont.setColor(Color::rgb(242, 240, 236));
    gameFont.draw(c, title, x, y, k);
    x += gameFont.width(title, k) + gap;
    x = drawKeyCap(c, L"L", x, y, keyW, cell, k, s > 1) + gap;
    gameFont.setColor(s > 1 ? 0xfff8d048 : Color::rgb(242, 240, 236));
    gameFont.drawCentred(c, value, x + valueW / 2, y, k);
    x += valueW + gap;
    drawKeyCap(c, L"R", x, y, keyW, cell, k, s < 4);
}

/** A small button cap with its letter; dim when pressing it does nothing. Returns its right edge. */
float HudView::drawKeyCap(Canvas& c, const std::wstring& key, float x, float y, float w, float h, float k, bool on) {
    RectF r(x, y, x + w, y + h);
    uint32_t col = on ? Color::rgb(242, 240, 236) : Color::argb(110, 242, 240, 236);
    line.setStyle(Paint::STROKE);
    line.setStrokeWidth(k);
    line.setColor(col);
    c.drawRoundRect(r, 3 * k, 3 * k, line);
    gameFont.setColor(col);
    gameFont.drawCentred(c, key, r.centerX(), y, k);
    return r.right;
}

/**
 * The round's turn order along the top edge, right of the party's windows: a
 * framed box per actor still to act, in order, with its face (party
 * members blue, monsters red with their letter); the one acting first,
 * larger, in gold. Boxes slide left as actors finish or fall.
 */
void HudView::drawTurns(Canvas& c) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    if (turnRows.empty()) {  // (the next round fades in, its boxes where they belong)
        turnAlpha = 0;
        turnX.clear();
        return;
    }
    turnAlpha = std::min(1.0f, turnAlpha + 0.15f);
    int n = static_cast<int>(turnRows.size());
    // right of the party's windows, along the top edge
    float left = std::max(w * 0.025f, stripRight + h * 0.012f), right = w * 0.985f;
    float box = h * 0.085f, gap = box * 0.14f, big = 1.2f;
    float need = n * (box + gap) + box * (big - 1);
    if (need > right - left) {
        float k = (right - left) / need;
        box *= k;
        gap *= k;
    }
    float top = h * 0.025f;
    std::map<std::wstring, int> seen;
    std::set<std::wstring> ids;
    float x = left;
    bool haveActing = false;  // (drawn last: over its neighbours while they slide)
    RectF actingBox;
    Bitmap* actingFace = nullptr;
    std::wstring actingLetter;
    bool actingMonster = false;
    for (RowP fp : turnRows) {
        const Row& f = *fp;
        const std::wstring& key = f[1];
        bool monster = f[2] == L"m", acting = f[4] == L"1";
        const std::wstring& letter = f[3];
        std::wstring id = key + letter;
        auto si = seen.find(id);
        int dup = si != seen.end() ? si->second + 1 : 0;
        seen[id] = dup;
        id += L"#" + std::to_wstring(dup);
        ids.insert(id);
        float s = acting ? box * big : box;
        auto ti = turnX.find(id);
        float bx = ti == turnX.end() ? x : ti->second + (x - ti->second) * 0.25f;
        if (std::fabs(bx - x) < 0.5f) bx = x;
        turnX[id] = bx;
        RectF r(bx, top, bx + s, top + s);
        if (acting) {
            haveActing = true;
            actingBox = r;
            actingFace = portrait(key);
            actingLetter = letter;
            actingMonster = monster;
        } else {
            drawTurnBox(c, r, portrait(key), monster, false, letter);
        }
        x += s + gap;
    }
    if (haveActing) drawTurnBox(c, actingBox, actingFace, actingMonster, true, actingLetter);
    for (auto it = turnX.begin(); it != turnX.end();) it = ids.count(it->first) ? std::next(it) : turnX.erase(it);
}

void HudView::drawTurnBox(Canvas& c, const RectF& r, Bitmap* face, bool monster, bool acting, const std::wstring& letter) {
    float h = static_cast<float>(getHeight()), s = r.width();
    int a = jround(255 * turnAlpha);
    float rad = s * 0.12f;
    // the box: dark glass, a little lighter at the top
    uint32_t top = monster ? Color::argb(a * 225 / 255, 46, 18, 20) : Color::argb(a * 225 / 255, 16, 26, 48);
    uint32_t bottom = monster ? Color::argb(a * 225 / 255, 20, 8, 10) : Color::argb(a * 225 / 255, 8, 12, 24);
    fill.setShader(LinearGradient(0, r.top, 0, r.bottom, top, bottom));
    fill.setStyle(Paint::FILL);
    c.drawRoundRect(r, rad, rad, fill);
    fill.setShader(nullptr);
    // the face, crisp at a whole multiple of its pixels when it is small
    if (face != nullptr) {
        float inner = s * 0.86f;
        float k = inner / std::max(face->getWidth(), face->getHeight());
        Paint& p = k >= 2 ? portraitSharp : portraitSmooth;
        if (k >= 2) k = std::floor(k);
        float fw = face->getWidth() * k, fh = face->getHeight() * k;
        p.setAlpha(a);
        c.save();
        c.clipRect(r.left + s * 0.05f, r.top + s * 0.05f, r.right - s * 0.05f, r.bottom - s * 0.05f);
        c.drawBitmap(*face, nullptr,
                     RectF(r.centerX() - fw / 2, r.centerY() - fh / 2, r.centerX() + fw / 2, r.centerY() + fh / 2), &p);
        c.restore();
    }
    // the frame: black outline, then the side's colour (gold for the one acting)
    line.setColor(Color::argb(a * 230 / 255, 6, 6, 8));
    line.setStrokeWidth(h * 0.006f);
    c.drawRoundRect(r, rad, rad, line);
    uint32_t col = acting ? Color::argb(a, 240, 200, 90) : monster ? Color::argb(a, 214, 92, 84) : Color::argb(a, 118, 164, 232);
    line.setColor(col);
    line.setStrokeWidth(h * (acting ? 0.0045f : 0.003f));
    c.drawRoundRect(r, rad, rad, line);
    if (acting) {  // a soft glow around it
        line.setColor(Color::argb(a * 70 / 255, 240, 200, 90));
        line.setStrokeWidth(h * 0.012f);
        c.drawRoundRect(r, rad, rad, line);
    }
    // a monster's letter in its group (A, B...), bottom right
    if (!letter.empty()) {
        float bs = s * 0.34f;
        RectF b(r.right - bs - s * 0.04f, r.bottom - bs - s * 0.04f, r.right - s * 0.04f, r.bottom - s * 0.04f);
        fill.setColor(Color::argb(a * 220 / 255, 120, 30, 30));
        c.drawRoundRect(b, bs * 0.25f, bs * 0.25f, fill);
        line.setColor(Color::argb(a, 240, 220, 210));
        line.setStrokeWidth(h * 0.0018f);
        c.drawRoundRect(b, bs * 0.25f, bs * 0.25f, line);
        float tk = std::max(1.0f, std::floor(bs / gameFont.cellH));
        gameFont.setColor(Color::argb(a, 250, 246, 240));
        gameFont.drawCentred(c, letter, b.centerX(), b.centerY() - gameFont.cellH * tk / 2, tk);
    }
}

// Superseded 2026-12-28 by the party's windows (panel.cpp). Out of the build, kept for reference.
#if 0
/**
 * The party as cards like the remakes: name, level in small type, a green
 * HP bar and a blue MP bar with their numbers. Field menu: bottom left;
 * battle: right.
 */
void HudView::drawPartyCards(Canvas& c, const std::vector<RectF>& menus) {
    std::vector<int32_t> d = native_party(partyNames);
    int n = !d.empty() ? std::min(static_cast<int>(d[0]), 4) : 0;
    if (static_cast<int>(d.size()) < 1 + 6 * n) n = 0;
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    float cw = w * 0.23f, ch = h * 0.15f, gapY = h * 0.012f;
    if (battle) {
        // 60% of the field size, a stack in the top right corner
        cw *= 0.6f;
        ch *= 0.6f;
        gapY *= 0.6f;
    }
    float left = battle ? w * 0.985f - cw : w * 0.04f;
    float bottom = battle ? h * 0.025f + n * (ch + gapY) : h * 0.95f;
    if (!battle) {
        // the field: smaller, a stack at the right ending above the gold window
        // (or where it would be), clear of the message box
        cw = w * 0.17f;
        ch = h * 0.105f;
        left = w * 0.96f - cw;
        bottom = std::min(goldTop, messageTop) - gapY;
        // a wide window (the item list) reaches in under them: the stack starts below it,
        // if it fits there
        float tall = n * (ch + gapY) - gapY, top = bottom - tall;
        for (const RectF& m : menus)
            if (m.right > left && m.top < top + tall && m.bottom > top) top = m.bottom + gapY;
        bool fits = top + tall <= std::min(messageTop - gapY, h * 0.95f);
        for (const RectF& m : menus) fits = fits && (m.right <= left || m.top >= top + tall || m.bottom <= top);
        if (fits) bottom = top + tall;
    }
    for (int i = 0; i < n; i++) {
        // (6 a member: level, HP, max HP, MP, max MP, EXP to the next level)
        int lv = d[1 + 6 * i], hp = d[2 + 6 * i], hpMax = d[3 + 6 * i], mp = d[4 + 6 * i], mpMax = d[5 + 6 * i];
        float top = bottom - (n - i) * (ch + gapY) + gapY;
        RectF r(left, top, left + cw, top + ch);
        drawPanel(c, r);
        float pad = ch * 0.10f, size = ch * 0.27f;
        std::wstring name = trim(utf8_to_w(partyNames[i]));
        text.setTextSize(size);
        text.setColor(Color::rgb(242, 240, 236));
        c.drawText(name, r.left + pad * 1.4f, r.top + pad + size * 0.85f, text);
        float nameW = text.measureText(name);
        text.setTextSize(size * 0.62f);
        text.setColor(Color::rgb(200, 196, 186));
        c.drawText(L"Lv. " + std::to_wstring(lv), r.left + pad * 1.4f + nameW + size * 0.4f, r.top + pad + size * 0.85f, text);
        drawBar(c, r, pad, r.top + ch * 0.64f, L"HP", hp, hpMax, Color::rgb(96, 210, 96), Color::rgb(40, 120, 40));
        drawBar(c, r, pad, r.top + ch * 0.90f, L"MP", mp, mpMax, Color::rgb(90, 180, 240), Color::rgb(30, 90, 150));
        if (battle && hasCardMark && cardMark == name) drawCardCursor(c, r);
    }
    text.setColor(Color::rgb(242, 240, 236));
}

/**
 * The game's cursor (its sprite as the game animates it: frame and bob) left of a
 * card, pointing at it; the remakes' chevron, bobbing, when there is no sprite.
 */
void HudView::drawCardCursor(Canvas& c, const RectF& r) {
    float y = r.centerY();
    if (cardCursor != nullptr) {
        float scale = r.height() * 0.45f / (*cardCursor)[3];
        drawSprite(c, cardCursor, r.left - r.height() * 0.05f + cardCursorDx * scale, y, scale);
    } else {
        float a = r.height() * 0.13f, bob = (frame / 10) % 2 == 0 ? 0 : a * 0.5f;
        drawChevron(c, r.left - a * 0.4f - bob, y, a);
    }
}

/** A labelled bar with its value above its right end, at baseline y in card r. */
void HudView::drawBar(Canvas& c, const RectF& r, float pad, float y, const std::wstring& label, int v, int max,
                      uint32_t col, uint32_t dark) {
    float size = r.height() * 0.19f;
    text.setTextSize(size);
    text.setColor(col);
    float lx = r.left + pad * 1.4f;
    c.drawText(label, lx, y, text);
    std::wstring val = std::to_wstring(v);
    text.setColor(Color::rgb(242, 240, 236));
    c.drawText(val, r.right - pad * 1.4f - text.measureText(val), y - size * 0.5f, text);
    float bx = lx + size * 1.9f, bw = r.right - pad * 1.4f - bx, bh = size * 0.40f, by = y - bh;
    fill.setShader(nullptr);
    fill.setColor(Color::argb(200, 10, 10, 10));
    c.drawRect(bx, by, bx + bw, by + bh, fill);
    float frac = max > 0 ? std::max(0.0f, std::min(1.0f, v / static_cast<float>(max))) : 0.0f;
    fill.setShader(LinearGradient(0, by, 0, by + bh, col, dark));
    c.drawRect(bx, by, bx + bw * frac, by + bh, fill);
    fill.setShader(nullptr);
}
#endif

/**
 * DS menus in the field: the DS's lower screen's windows in a column at the
 * top left (the command menu first: cascade()), the upper screen's as one
 * group keeping the DS's arrangement, right of that column; gold stays
 * bottom right (dsMenuRect).
 */
void HudView::layoutDs(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), gap = h * 0.012f, k = dsPixel();
    std::vector<bool> placed = cascade(ps, rs);
    float right = 0;
    for (size_t i = 0; i < ps.size(); i++)
        if (placed[i]) right = std::max(right, rs[i].right);
    float minX = 1e9f, minY = 1e9f, maxX = -1e9f;
    for (size_t i = 0; i < ps.size(); i++) {
        Panel* p = ps[i];
        if (placed[i] || isGold(p)) continue;
        minX = std::min(minX, p->x), minY = std::min(minY, p->y), maxX = std::max(maxX, p->x + p->w);
    }
    if (minX > 1e8f) return;
    float ox = right > 0 ? right + gap * 2 : menuLeft(), oy = menuTop();
    if (ox + (maxX - minX) * k > w * 0.97f) ox = std::max(w * 0.03f, w * 0.97f - (maxX - minX) * k);
    for (size_t i = 0; i < ps.size(); i++) {
        Panel* p = ps[i];
        if (placed[i] || isGold(p)) continue;
        rs[i].set(ox + (p->x - minX) * k, oy + (p->y - minY) * k, ox + (p->x - minX + p->w) * k,
                  oy + (p->y - minY + p->h) * k);
    }
}

/**
 * The message box (drawn over the DS's windows) covers the bottom of the
 * view: a window that would reach under it or its speaker's tab moves up
 * to end above them, a column of windows moving with it.
 */
void HudView::keepAboveMessage(std::vector<Panel*>& ps, std::vector<RectF>& rs) {
    float gap = getHeight() * 0.012f, limit = messageTop - gap;
    for (size_t k = 0; k < ps.size(); k++) {
        RectF& r = rs[k];
        if (isGold(ps[k]) || r.bottom <= limit) continue;
        float dy = r.bottom - limit;
        r.offset(0, -std::max(0.0f, std::min(dy, r.top - (stripBottom > 0 ? menuTop() : getHeight() * 0.03f))));
    }
}

/**
 * How far (DS pixels) a window's icons reach past its right edge, with room
 * for the frame: the DS draws the field menu's (Talk's bubble, Magic's wand)
 * over its buttons' edges; here the window is that much wider.
 */
float HudView::iconOverhang(const Panel* p) {
    float over = 0;
    for (const Spr* sp : p->sprites) over = std::max(over, (*sp)[0] + (*sp)[2] + p->iconDx + 4 - (p->x + p->w));
    if (p->iconDx > 0)  // (the pictures moved right: as far as their right end went)
        for (int x = static_cast<int>(p->x + p->w) - 1; x >= static_cast<int>(p->x + p->w / 2); x--)
            if (pictureColumn(p, x)) {
                over = std::max(over, x + 1 + p->iconDx + 3 - (p->x + p->w));
                break;
            }
    return over;
}

/** Whether column x (DS pixels) of a window holds a picture's pixel (BG3: an icon). */
bool HudView::pictureColumn(const Panel* p, int x) {
    if (x < 0 || x >= 256) return false;
    int y0 = std::max(0, static_cast<int>(p->y)), y1 = std::min(384, static_cast<int>(p->y + p->h));
    for (int y = y0; y < y1; y++)
        if (picPx[y * 256 + x] != 0) return true;
    return false;
}

/** Where (DS pixels) the game's text in a window ends on the right: its last drawn column. */
float HudView::textRight(const Panel* p) {
    int x0 = std::max(0, static_cast<int>(p->x)), x1 = std::min(256, static_cast<int>(p->x + p->w));
    int y0 = std::max(0, static_cast<int>(p->y)), y1 = std::min(384, static_cast<int>(p->y + p->h));
    for (int x = x1 - 1; x >= x0; x--)
        for (int y = y0; y < y1; y++)
            if (winPx[y * 256 + x] != 0) return static_cast<float>(x + 1);
    return p->x;
}

/**
 * How far (DS pixels) a window's icons must move right to keep clear of its
 * text ("Attributes" runs into its heart on the DS), with a gap of 3.
 */
float HudView::iconRoom(Panel* p) {
    if (!isButton(p)) return 0;
    // the icons: in the right half, pictures (BG3) or sprites other than the cursor
    float left = 1e9f;
    for (int x = static_cast<int>(p->x + p->w / 2); x < static_cast<int>(p->x + p->w); x++)
        if (pictureColumn(p, x)) {
            left = static_cast<float>(x);
            break;
        }
    for (const Spr* sp : p->sprites)
        if ((*sp)[0] + (*sp)[2] / 2 > p->x + p->w / 2 && !isCursor(p, sp)) left = std::min(left, (*sp)[0]);
    if (left > 1e8f) return 0;
    return std::max(0.0f, textRight(p) + 3 - left);
}

/**
 * A command button: one line, a label and its icon ("Attributes" and the heart). Only
 * there may the icon move off the label. A taller window's pictures (the party's figures,
 * a portrait, the items' icons) stay where the game puts them, in one piece (issues 6, 9).
 */
bool HudView::isButton(const Panel* p) { return p->h <= 32; }

#if 0
// Parked 2026-12-26: isButton does it. This knew a row of figures by its texts being
// numbers alone; a dead, poisoned or cursed member's mark is a text too (issue 9).
/**
 * A window that is a row of figures (the party and the bag, to pick one: its only
 * texts are their numbers): one picture across it, never moved nor cut (issue 6: the
 * bag, third in the row, lies over the window's middle and came apart).
 */
bool HudView::isFigureRow(const Panel* p) {
    for (RowP f : p->texts)
        if ((*f)[4].size() != 1 || (*f)[4][0] < 0xFF10 || (*f)[4][0] > 0xFF19) return false;
    return !p->texts.empty();
}
#endif

/** Whether a sprite in a window is its cursor (the arrow the game points with), not an icon. */
bool HudView::isCursor(Panel* p, const Spr* sp) {
    for (const Cur& cur : p->cursors)
        if (cursorSprite(p, cur) == sp) return true;
    return false;
}

/**
 * A menu at its place (layout(): the command menu top left, ...) at a
 * whole number of view pixels a DS pixel, so the DS's pixels stay sharp.
 */
RectF HudView::dsMenuRect(Panel* p) {
    float h = static_cast<float>(getHeight()), k = dsPixel(), w0 = static_cast<float>(getWidth());
    RectF r = layout(p);
    r.right = r.left + (p->padL + p->w + p->grow) * k;
    r.bottom = r.top + p->shownH() * k;
    if (battle && p->y >= 192 && p->shownH() > 70) {
        // a list with its command's tab: as low as it goes, under the monsters
        r.offsetTo(w0 * 0.012f, h * 0.985f - r.height());
        return r;
    }
    if (!battle && isGold(p)) r.offset(getWidth() * 0.96f - r.right, h * 0.73f - r.bottom);
    if (r.right > getWidth() * 0.97f) r.offset(getWidth() * 0.97f - r.right, 0);
    if (r.bottom > h * 0.97f) r.offset(0, h * 0.97f - r.bottom);
    return r;
}

RectF HudView::ds(float x, float y, float w, float h) {
    float s = dsScale(), l = dsLeft();
    return RectF(l + x * s, y * s, l + (x + w) * s, (y + h) * s);
}

/**
 * The game's text in plain letters: its symbol characters for labels
 * (circled numbers: G, HP, MP, Lv.; parenthesised m: the colon) and
 * full-width digits and letters, without zero-width marks.
 */
std::wstring HudView::plain(const std::wstring& t) {
    std::wstring b;
    b.reserve(t.size());
    for (wchar_t ch : t) {
        if (ch >= 0xFF01 && ch <= 0xFF5E) b += static_cast<wchar_t>(ch - 0xFF01 + L'!');
        else if (ch == 0x2460 + 10) b += L"G";
        else if (ch == 0x2460 + 11) b += L"HP";
        else if (ch == 0x2460 + 12) b += L"MP";
        else if (ch == 0x2460 + 13) b += L"Lv.";
        else if (ch == 0x24A8) b += L":";
        else if (ch == 0x2460 + 15) b += L"E ";    // equipped
        else if (ch == 0x24AC) b += L"▲";     // up arrow (sort/switch)
        else if (ch == 0x24BE) b += L"▼";     // down arrow (battle: action -> target)
        else if (ch == 0x24A9) b += L"×";     // group count (Burr baby x2)
        else if (ch == L';') b += b.empty() || b.back() == L' ' ? L"" : L" ";  // the game's optional line break
        else if (ch == L'$') continue;            // (the same with a hyphen)
        else if (ch == 0xFEFF || ch == 0x200B) continue;
        else if (ch == 0x3000) b += L' ';
        else b += ch;
    }
    return b;
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-3): nothing calls it (the text drawn where
// the DS drew it, before the HD menus). Out of the build, kept for reference.
#if 0
/** A menu text where the game drew it (x, y: top left of its 12-pixel line). */
void HudView::drawDsText(Canvas& c, float x, float y, int rgb, std::wstring t) {
    t = plain(t);
    float s = dsScale();
    text.setTextSize(11.5f * s);
    text.setColor(Color::rgb((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255));
    c.drawText(t, dsLeft() + x * s, (y + 10.5f) * s, text);
    text.setColor(Color::rgb(242, 240, 236));
}
#endif

// Parked 2026-11-05 (docs/REVIEW.md HUD-1): part of the old HD text-panel menus,
// replaced by the menus in the DS's shape (dsMenuRect, nativeMenu, pictureMenu) in
// 30686e4b; DS_MENUS was true from then on. Out of the build, kept for reference.
#if 0
/** HD pixels a DS pixel for an icon: as for the rest, but no taller than a row. */
float HudView::iconScale(const Spr* sp, float px, float line) { return std::min(px, line * 0.95f / (*sp)[3]); }
#endif

/**
 * The sprite centred on a cursor's point (the arrow the DS shows there), or null.
 * When the cursor moves the game sets the new place a frame or two before it
 * moves the arrow: then the arrow still in the cursor's column or row is taken, so the
 * window keeps its layout (else it narrowed and its texts shifted for a moment).
 */
const Spr* HudView::cursorSprite(Panel* p, const Cur& cur) {
    for (const Spr* spp : p->sprites) {
        const Spr& sp = *spp;
        if (sp[6] == 0 && std::fabs(sp[0] + sp[2] / 2 - cur[0]) <= 4 && std::fabs(sp[1] + sp[3] / 2 - cur[1]) <= 4) {
            arrowW = sp[2];
            arrowH = sp[3];
            return spp;
        }
    }
    for (const Spr* spp : p->sprites) {
        const Spr& sp = *spp;
        if (sp[6] == 0 && sp[2] == arrowW && sp[3] == arrowH && !partOfPicture(p, spp) &&
            (std::fabs(sp[0] + sp[2] / 2 - cur[0]) <= 4 || std::fabs(sp[1] + sp[3] / 2 - cur[1]) <= 4))
            return spp;
    }
    return nullptr;
}

/**
 * A sprite that touches another of a different size edge to edge: a piece of
 * a bigger picture (the battle window's portrait), not a menu icon or the cursor.
 */
bool HudView::partOfPicture(Panel*, const Spr* spp) {
    const Spr& sp = *spp;
    if (sp[6] != 0) return false;  // menu icons drawn with the 3D engine
    for (const Spr* opp : allSprites) {
        const Spr& o = *opp;
        // pieces of one picture differ in size; a column of icons is all one size
        if (opp == spp || o[6] != 0 || (o[2] == sp[2] && o[3] == sp[3])) continue;
        bool xTouch = o[0] == sp[0] + sp[2] || sp[0] == o[0] + o[2];
        bool yTouch = o[1] == sp[1] + sp[3] || sp[1] == o[1] + o[3];
        bool xOver = o[0] < sp[0] + sp[2] && sp[0] < o[0] + o[2];
        bool yOver = o[1] < sp[1] + sp[3] && sp[1] < o[1] + o[3];
        if ((xTouch && yOver) || (yTouch && xOver)) return true;
    }
    return false;
}

/** A sprite from the sheet, its right edge at x, centred on y, scale HD pixels a DS pixel. */
void HudView::drawSprite(Canvas& c, const Spr* spp, float x, float y, float scale) {
    const Spr& sp = *spp;
    src.set(static_cast<int>(sp[4]), static_cast<int>(sp[5]), static_cast<int>(sp[4] + sp[2]), static_cast<int>(sp[5] + sp[3]));
    float w = sp[2] * scale, h = sp[3] * scale;
    box.set(jround(x - w), jround(y - h / 2), jround(x - w) + w, jround(y - h / 2) + h);
    c.drawBitmap(*atlas, &src, box, &pixels);
}

/** The remakes' cursor: a double chevron pointing right, its tip at (x, y). */
void HudView::drawChevron(Canvas& c, float x, float y, float a) {
    fill.setShader(nullptr);
    for (int k = 0; k < 2; k++) {
        float ox = x - (1 - k) * a * 0.95f;
        arrow.reset();
        arrow.moveTo(ox - a * 1.0f, y - a);
        arrow.lineTo(ox, y);
        arrow.lineTo(ox - a * 1.0f, y + a);
        arrow.lineTo(ox - a * 0.55f, y);
        arrow.close();
        fill.setColor(k == 0 ? Color::rgb(196, 150, 50) : Color::rgb(250, 230, 150));
        c.drawPath(arrow, fill);
    }
}

/** A dark see-through panel with a light border, the remakes' window. */
void HudView::drawPanel(Canvas& c, const RectF& r) {
    float h = static_cast<float>(getHeight());
    // (one background for every window, dark enough on bright ground; 2026-12-28)
    fill.setShader(nullptr);
    fill.setColor(PANEL_FILL);
    float rad = h * 0.006f;
    c.drawRoundRect(r, rad, rad, fill);
    line.setColor(Color::argb(230, 10, 10, 10));
    line.setStrokeWidth(h * 0.006f);
    c.drawRoundRect(r, rad, rad, line);
    line.setColor(Color::rgb(214, 214, 210));
    line.setStrokeWidth(h * 0.0028f);
    c.drawRoundRect(r, rad, rad, line);
}

/**
 * The game's yes/no as it draws it: its two words are pictures (a 32x16
 * sprite and an 8x16 one right of it each, 24 px apart), the cursor
 * drawn into the selected one. Their sprites (yes first), or null (empty).
 */
std::vector<const Spr*> HudView::yesNoPictures() {
    std::vector<const Spr*> rows;
    for (const Spr* spp : allSprites) {
        const Spr& sp = *spp;
        if (sp[6] != 0 || sp[2] != 32 || sp[3] != 16) continue;
        for (const Spr* tpp : allSprites) {
            const Spr& tail = *tpp;
            if (tail[6] == 0 && tail[2] == 8 && tail[3] == 16 && tail[0] == sp[0] + 32 && tail[1] == sp[1]) {
                rows.push_back(spp);
                rows.push_back(tpp);
                break;
            }
        }
    }
    for (size_t i = 0; i + 3 < rows.size(); i += 2)
        for (size_t j = i + 2; j + 1 < rows.size(); j += 2)
            if ((*rows[i])[0] == (*rows[j])[0] && std::fabs((*rows[j])[1] - (*rows[i])[1] - 24) <= 2) {
                // the game's cursor: a 16x16 sprite at the selected word's left
                const Spr* arrowSp = nullptr;
                for (const Spr* spp : allSprites) {
                    const Spr& sp = *spp;
                    if (sp[6] == 0 && sp[2] == 16 && sp[3] == 16 && sp[0] < (*rows[i])[0] && sp[0] > (*rows[i])[0] - 24 &&
                        sp[1] > (*rows[i])[1] - 8 && sp[1] < (*rows[j])[1] + 8)
                        arrowSp = spp;
                }
                std::vector<const Spr*> out = {rows[i], rows[i + 1], rows[j], rows[j + 1]};
                if (arrowSp != nullptr) out.push_back(arrowSp);
                return out;
            }
    return std::vector<const Spr*>();
}

/** The yes/no choice (the DS draws its words as pictures): above the message box's right end. */
void HudView::drawYesNo(Canvas& c, bool no) {
    std::vector<const Spr*> pics = yesNoPictures();
    if (!pics.empty()) {  // the game's own pictures and cursor, whole DS pixels, in the HD box
        float h = static_cast<float>(getHeight()), w = static_cast<float>(getWidth()), k = std::max(1.0f, std::floor(h / 360.0f));
        float padX = h * 0.018f, padY = h * 0.014f;
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (const Spr* spp : pics) {
            const Spr& sp = *spp;
            x0 = std::min(x0, sp[0]), y0 = std::min(y0, sp[1]);
            x1 = std::max(x1, sp[0] + sp[2]), y1 = std::max(y1, sp[1] + sp[3]);
        }
        box.set(0, 0, padX * 2 + (x1 - x0) * k, padY * 2 + (y1 - y0) * k);
        box.offsetTo(w * 0.865f - box.width(), std::min(h * 0.735f, messageTop - h * 0.010f) - box.height());
        drawPanel(c, box);
        float bl = box.left, bt = box.top;
        for (const Spr* spp : pics)  // drawSprite: x is the sprite's right edge, y its middle
            drawSprite(c, spp, bl + padX + ((*spp)[0] + (*spp)[2] - x0) * k, bt + padY + ((*spp)[1] - y0 + (*spp)[3] / 2.0f) * k, k);
        return;
    }
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight()), size = h * 0.040f, line = size * 1.32f;
    float padX = h * 0.025f, padY = h * 0.018f, chev = size * 0.75f;
    text.setTextSize(size);
    float tw = std::max(text.measureText(L"Yes"), text.measureText(L"No"));
    box.set(0, 0, padX * 2 + chev + tw, padY * 2 + line * 2);
    box.offsetTo(w * 0.865f - box.width(), std::min(h * 0.735f, messageTop - h * 0.010f) - box.height());
    drawPanel(c, box);
    // (no cursor here: only the game's own pixel cursor is shown, and its pictures
    // were not found; the choice bright, the other dimmed)
    float x = box.left + padX + chev, top = box.top + padY;
    text.setColor(no ? Color::rgb(140, 140, 150) : Color::rgb(242, 240, 236));
    c.drawText(L"Yes", x, top + size * 0.95f, text);
    text.setColor(no ? Color::rgb(242, 240, 236) : Color::rgb(140, 140, 150));
    c.drawText(L"No", x, top + line + size * 0.95f, text);
    text.setColor(Color::rgb(242, 240, 236));
}

/** The unnamed speakers named by their sprite (data/CHR/hNNN), found by talking to them. */
static const struct {
    int chara;
    const wchar_t* label;
} BUILTIN_SPEAKERS[] = {
    {25, L"Guard"},
    {28, L"Priest"},
    {29, L"Nun"},
};

/**
 * A label for an unnamed speaker by its sprite: the built-in ones, then
 * files/speakers.txt ("index=Label" lines, re-read when it changes);
 * else "Villager". With files/speakers_debug.txt the sprite's number is
 * added (to find the ones to name).
 */
std::wstring HudView::speakerLabel(int chara) {
    // the files looked at once a second at most (the label is drawn each frame)
    std::string dir = native_files_dir();
    std::string f = dir + "/speakers.txt";
    long long now = uptime_ms();
    if (now - speakerCheckedAt >= 1000 || !haveSpeakerLabels) {
        speakerCheckedAt = now;
        speakerFileTime = file_time(f);
        speakerDebug = file_exists(dir + "/speakers_debug.txt");
    }
    long long t = speakerFileTime;
    if (!haveSpeakerLabels || t != speakerLabelsTime) {
        haveSpeakerLabels = true;
        speakerLabels.clear();
        for (const auto& kv : BUILTIN_SPEAKERS) speakerLabels[kv.chara] = kv.label;
        if (t != 0) {
            if (FILE* r = std::fopen(f.c_str(), "rb")) {
                char buf[512];
                while (std::fgets(buf, sizeof(buf), r)) {
                    std::wstring l = utf8_to_w(buf);
                    while (!l.empty() && (l.back() == L'\n' || l.back() == L'\r')) l.pop_back();
                    size_t eq = l.find(L'=');
                    if (eq == std::wstring::npos || eq == 0 || starts_with(trim(l), L"#")) continue;
                    int index;
                    if (parse_int(trim(l.substr(0, eq)), index)) speakerLabels[index] = trim(l.substr(eq + 1));
                    // (else not a line of the table)
                }
                std::fclose(r);
            }  // (else the built-in ones)
        }
        speakerLabelsTime = t;
    }
    auto it = speakerLabels.find(chara);
    std::wstring label = it != speakerLabels.end() ? it->second : L"Villager";
    if (speakerDebug) label += L" #" + std::to_wstring(chara);
    return label;
}

/**
 * The speaker of a page ("Bianca: ..."; the game writes the unnamed ones
 * "*: ..."): its name, or null (false). The name has no sentence marks.
 */
bool HudView::speaker(const std::wstring& page, std::wstring& out) {
    size_t i = page.find(L": ");
    if (i == std::wstring::npos || i == 0 || i > 24) return false;
    std::wstring name = page.substr(0, i);
    for (wchar_t ch : name) {
        // sentence marks, digits, the game's quote and icon characters (the delete
        // question: "Delete '2: AA Lv.2 ...?"): not a name
        if (std::wstring(L".!?,\"'()").find(ch) != std::wstring::npos || (ch >= L'0' && ch <= L'9') ||
            (ch >= 0xFF10 && ch <= 0xFF19) || (ch >= 0x2460 && ch <= 0x24FF))
            return false;
    }
    // a sentence before a colon ("AA learns a new spell: Heal!"): not a name
    // (name.split(" ").length > 3: Java's split drops the trailing empty fields)
    std::vector<std::wstring> words = split_all(name, L' ');
    while (words.size() > 1 && words.back().empty()) words.pop_back();
    if (words.size() > 3) return false;
    out = name;
    return true;
}

/** message, waiting for a key, characters printed, page: wide and low, flowed anew. */
void HudView::drawMessage(Canvas& c, RowP fp) {
    const Row& f = *fp;
    float w = static_cast<float>(getWidth()), h = static_cast<float>(getHeight());
    std::wstring all = f.size() > 3 ? f[3] : L"";
    bool centred = f.size() > 4 && f[4] == L"1";  // ("Then morning came...")
    // battles keep the game's lines (one per event, the level up's attributes
    // on two, as on the DS); dialogue reflows to the wide box
    if (!battle) std::replace(all.begin(), all.end(), LINE_BREAK, L' ');
    int printed;
    if (f.size() <= 2 || !parse_int(f[2], printed)) printed = static_cast<int>(all.size());
    // the game's full-width digits and spaces (the save question's time): as the rest of the
    // text, and no gap left by its padding
    for (wchar_t& ch : all) {
        if (ch >= 0xFF01 && ch <= 0xFF5E) ch = static_cast<wchar_t>(ch - 0xFF01 + L'!');
        else if (ch == 0x3000) ch = L' ';
    }
    if (!battle && !centred)
        for (size_t i = 1; i + 1 < all.size();) {
            if (all[i] == L' ' && all[i - 1] == L' ') {
                all.erase(i, 1);
                if (printed > static_cast<int>(i)) printed--;
            } else {
                i++;
            }
        }
    // the speaker: on a tab over the box like the HD-2D remakes (the unnamed "*": none)
    std::wstring name;
    bool hasName = speaker(all, name);
    if (hasName) {
        int cut = static_cast<int>(name.size()) + 2;
        all = all.substr(cut);
        printed = std::max(0, printed - cut);
        // the unnamed: by the sprite of the town character talked to (speakers.txt), else "Villager"
        if (name == L"*") {
            if (talkChara >= 0) name = speakerLabel(talkChara);
            else hasName = false;
        }
    }
    int target = std::min(static_cast<int>(all.size()), printed);

    // battles: at the top under the turn order (the party stands along the bottom),
    // and the party's windows
    if (battle) {
        // (between two messages the game's box is empty for a moment: kept that long, not longer)
        if (!trim(all).empty()) messageSeen = frame;
        else if (frame - messageSeen > 10) return;
        // right of the party's windows, under the turn order
        box.set(std::max(w * 0.135f, stripRight + h * 0.012f), h * 0.13f, w * 0.865f, h * 0.31f);
    }
    else box.set(w * 0.135f, h * 0.745f, w * 0.865f, h * 0.955f);
    float k = std::max(1.0f, std::floor(h / 360.0f)) + message_text_size, line = gameFont.cellH * k * 1.25f;
    float left = box.left + w * 0.035f, maxW = box.width() - w * 0.07f;
    // the whole page's lines (the typed part keeps its words where they end up)
    lineStarts.clear();
    lineEnds.clear();
    int len = static_cast<int>(all.size());
    for (int start = 0; start < len;) {
        // as many words as fit, up to the line's end
        size_t br = all.find(LINE_BREAK, start);
        int stop = br == std::wstring::npos ? len : static_cast<int>(br);
        int end = start;
        while (end < stop && gameFont.width(all, start, end + 1, k) <= maxW) end++;
        if (end < stop) {
            size_t sp = all.rfind(L' ', end);
            if (sp != std::wstring::npos && static_cast<int>(sp) > start) end = static_cast<int>(sp);
        }
        if (end == start) end = std::min(len, start + 1);
        lineStarts.push_back(start);
        lineEnds.push_back(end);
        start = end;
        if (start < len && all[start] == LINE_BREAK) start++;
        while (start < len && all[start] == L' ') start++;
    }
    // larger text: the box grows to hold the page (at least the normal box), upwards, in a
    // battle (where it is at the top) downwards
    int n = std::max(static_cast<int>(lineEnds.size()), 1);
    float need = h * 0.045f + (n - 1) * line + gameFont.cellH * k + h * 0.02f;
    if (need > box.height()) {
        if (battle) box.bottom = std::min(h * 0.75f, box.top + need);
        else box.top = std::max(stripBottom > 0 ? menuTop() : h * 0.30f, box.bottom - need);
    }
    drawPanel(c, box);
    messageTop = box.top;
    gameFont.setColor(Color::WHITE);
    if (hasName) {
        float tw = gameFont.width(name, 0, static_cast<int>(name.size()), k), pad = h * 0.018f;
        // above the box, at its left (as the HD-2D remakes)
        float tabH = gameFont.cellH * k + pad * 2;
        RectF tab(box.left + w * 0.02f, box.top - h * 0.008f - tabH, box.left + w * 0.02f + tw + pad * 2.5f,
                  box.top - h * 0.008f);
        drawPanel(c, tab);
        messageTop = tab.top;
        gameFont.draw(c, name, 0, static_cast<int>(name.size()), tab.left + pad * 1.25f,
                      tab.centerY() - gameFont.cellH * k / 2, k);
    }
    float y = box.top + h * 0.045f;
    for (size_t i = 0; i < lineEnds.size() && y + gameFont.cellH * k < box.bottom - h * 0.01f; i++) {
        int start = lineStarts[i], end = std::min(lineEnds[i], target);
        if (start >= target) break;
        float x = centred ? box.centerX() - gameFont.width(all, start, lineEnds[i], k) / 2 : left;
        gameFont.draw(c, all, start, end, x, y, k);
        y += line;
    }
    bool arrowOn = f.size() > 1 && f[1] == L"1" && target >= len;
    if (arrowOn && (uptime_ms() / 400) % 2 == 0) {
        float ax = box.centerX(), ay = box.bottom - h * 0.03f, s = h * 0.012f;
        arrow.reset();
        arrow.moveTo(ax - s, ay - s * 0.6f);
        arrow.lineTo(ax + s, ay - s * 0.6f);
        arrow.lineTo(ax, ay + s * 0.8f);
        arrow.close();
        fill.setShader(nullptr);
        fill.setColor(Color::rgb(242, 240, 236));
        c.drawPath(arrow, fill);
    }
#if 0  // Parked 2026-11-05 (docs/REVIEW.md HUD-3): the message in the HD typeface when the
       // game's font is not in memory yet; GameFont falls back to a serif typeface itself
       // (game_font.cpp), so the text above always runs. Out of the build, kept for reference.
    std::wstring visible = all.substr(0, std::max(0, target));
    float size = h * 0.040f;
    text.setTextSize(size);
    float y = box.top + h * 0.065f;
    int start = 0, vlen = static_cast<int>(visible.size());
    while (start < vlen && y < box.bottom - size * 0.3f) {
        size_t br = visible.find(LINE_BREAK, start);
        int stop = br == std::wstring::npos ? vlen : static_cast<int>(br);
        int n = text.breakText(visible, start, stop, true, maxW, nullptr);
        int end = start + n;
        if (end < stop) {  // break at a space
            size_t sp = visible.rfind(L' ', end);
            if (sp != std::wstring::npos && static_cast<int>(sp) > start) end = static_cast<int>(sp);
        }
        c.drawText(visible, start, end, left, y, text);
        start = end;
        if (start < vlen && visible[start] == LINE_BREAK) start++;
        while (start < vlen && visible[start] == L' ') start++;
        y += size * 1.5f;
    }
    bool arrowOn = f.size() > 1 && f[1] == L"1" && target >= len;
    if (arrowOn && (uptime_ms() / 400) % 2 == 0) {
        float ax = box.centerX(), ay = box.bottom - h * 0.03f, s = h * 0.012f;
        arrow.reset();
        arrow.moveTo(ax - s, ay - s * 0.6f);
        arrow.lineTo(ax + s, ay - s * 0.6f);
        arrow.lineTo(ax, ay + s * 0.8f);
        arrow.close();
        fill.setShader(nullptr);
        fill.setColor(Color::rgb(242, 240, 236));
        c.drawPath(arrow, fill);
    }
#endif
}

// ------------------------------------------------------------ the presenter's
namespace {
HudView& view() {
    static HudView s_view;
    return s_view;
}
Canvas& canvas() {
    static Canvas s_canvas;
    return s_canvas;
}
}  // namespace

void draw(int w, int h) {
    Canvas& c = canvas();
    c.record(w, h);  // (drawn in finish(), where it differs from the last frame)
    view().setSize(c.getWidth(), c.getHeight());
    view().onDraw(c);
    c.finish();
}

std::vector<Rect>& dirty() { return canvas().dirty(); }
bool blank() { return canvas().blank(); }

const uint32_t* pixels() { return canvas().getWidth() ? canvas().pixels() : nullptr; }
int width() { return canvas().getWidth(); }
int height() { return canvas().getHeight(); }

bool take_restart() {
    bool r = view().restartWanted;
    view().restartWanted = false;
    return r;
}

}  // namespace pchud
