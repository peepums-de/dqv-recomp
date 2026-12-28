// PC host: a small Android-Canvas-like drawing API over GDI+, for the HD
// window layer ported from the Thor app (HudView.java and its helpers).
// It draws into a 32-bit premultiplied ARGB picture of the view's size
// (0xAARRGGBB words, rows top-down, stride width * 4), which the presenter
// lays over the game's view. Colours are Android's colour ints (0xAARRGGBB,
// not premultiplied). Text is UTF-16 (std::wstring), as Java's strings.
//
// What maps to what: Paint (colour, alpha, style, stroke width, text size,
// typeface, anti-aliasing, bitmap filtering, a LinearGradient shader, a
// shadow layer, Lighting/saturation colour filters), RectF/Rect, Path,
// Canvas (rects, rounded rects, ovals, lines, paths, text, bitmaps,
// save/restore, clipRect, rotate). Typefaces: SANS = Segoe UI (Android's
// Typeface.DEFAULT), SERIF = Cambria (Typeface.SERIF), MONOSPACE = Consolas.
#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace pchud {

namespace Color {
constexpr uint32_t BLACK = 0xff000000u, WHITE = 0xffffffffu;  // (no TRANSPARENT: a windows.h macro)
constexpr uint32_t argb(int a, int r, int g, int b) {
    return static_cast<uint32_t>(a & 255) << 24 | static_cast<uint32_t>(r & 255) << 16 |
           static_cast<uint32_t>(g & 255) << 8 | static_cast<uint32_t>(b & 255);
}
constexpr uint32_t rgb(int r, int g, int b) { return argb(255, r, g, b); }
constexpr int alpha(uint32_t c) { return static_cast<int>(c >> 24); }
constexpr int red(uint32_t c) { return static_cast<int>(c >> 16 & 255); }
constexpr int green(uint32_t c) { return static_cast<int>(c >> 8 & 255); }
constexpr int blue(uint32_t c) { return static_cast<int>(c & 255); }
}  // namespace Color

struct RectF {
    float left = 0, top = 0, right = 0, bottom = 0;
    RectF() {}
    RectF(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {}
    void set(float l, float t, float r, float b) { left = l, top = t, right = r, bottom = b; }
    void set(const RectF& o) { *this = o; }
    float width() const { return right - left; }
    float height() const { return bottom - top; }
    float centerX() const { return (left + right) * 0.5f; }
    float centerY() const { return (top + bottom) * 0.5f; }
    void offset(float dx, float dy) { left += dx, right += dx, top += dy, bottom += dy; }
    void offsetTo(float x, float y) { right += x - left, bottom += y - top, left = x, top = y; }
    static bool intersects(const RectF& a, const RectF& b) {
        return a.left < b.right && b.left < a.right && a.top < b.bottom && b.top < a.bottom;
    }
};

struct Rect {
    int left = 0, top = 0, right = 0, bottom = 0;
    void set(int l, int t, int r, int b) { left = l, top = t, right = r, bottom = b; }
    int width() const { return right - left; }
    int height() const { return bottom - top; }
};

// A path of straight lines (what HudView's arrows and chevrons use)
class Path {
public:
    void reset() { pts_.clear(), figs_.clear(); }
    void moveTo(float x, float y);
    void lineTo(float x, float y);
    void close();
    // (for the canvas) points, and where each figure starts (negative: closed)
    const std::vector<float>& points() const { return pts_; }
    const std::vector<int>& figures() const { return figs_; }

private:
    std::vector<float> pts_;  // x, y pairs
    std::vector<int> figs_;   // a figure's first point index; ~index when closed
};

// Shader.TileMode.CLAMP gradient between two points
struct LinearGradient {
    float x0, y0, x1, y1;
    uint32_t c0, c1;
    LinearGradient(float ax, float ay, float bx, float by, uint32_t ca, uint32_t cb)
        : x0(ax), y0(ay), x1(bx), y1(by), c0(ca), c1(cb) {}
};

// LightingColorFilter (rgb * mul / 255 + add) or a ColorMatrix of a saturation
struct ColorFilter {
    enum Kind { NONE, LIGHTING, SATURATION } kind = NONE;
    uint32_t mul = 0xffffff, add = 0;
    float sat = 1;
    static ColorFilter none() { return ColorFilter(); }
    static ColorFilter lighting(uint32_t m, uint32_t a) {
        ColorFilter f;
        f.kind = LIGHTING, f.mul = m, f.add = a;
        return f;
    }
    static ColorFilter saturation(float s) {
        ColorFilter f;
        f.kind = SATURATION, f.sat = s;
        return f;
    }
};

class Paint {
public:
    enum Style { FILL, STROKE, FILL_AND_STROKE };
    enum Flags { ANTI_ALIAS_FLAG = 1, FILTER_BITMAP_FLAG = 2 };
    enum Typeface { SANS, SERIF, MONOSPACE };  // Typeface.DEFAULT, SERIF, MONOSPACE

    explicit Paint(int flags = 0) : flags_(flags) {}

    void setColor(uint32_t c) { color_ = c; }
    uint32_t getColor() const { return color_; }
    void setAlpha(int a) { color_ = (color_ & 0xffffff) | static_cast<uint32_t>(a < 0 ? 0 : a > 255 ? 255 : a) << 24; }
    int getAlpha() const { return Color::alpha(color_); }
    void setStyle(Style s) { style_ = s; }
    Style getStyle() const { return style_; }
    void setStrokeWidth(float w) { stroke_ = w; }
    float getStrokeWidth() const { return stroke_; }
    void setTextSize(float s) { text_size_ = s; }
    float getTextSize() const { return text_size_; }
    void setTypeface(Typeface t, bool bold = false) { face_ = t, bold_ = bold; }
    Typeface getTypeface() const { return face_; }
    bool isBold() const { return bold_; }
    bool isAntiAlias() const { return flags_ & ANTI_ALIAS_FLAG; }
    void setFilterBitmap(bool on) { flags_ = on ? flags_ | FILTER_BITMAP_FLAG : flags_ & ~FILTER_BITMAP_FLAG; }
    bool isFilterBitmap() const { return flags_ & FILTER_BITMAP_FLAG; }
    // the shader's colours are modulated by the paint's alpha, as on Android
    void setShader(const LinearGradient& g) { shader_.reset(new LinearGradient(g)); }
    void setShader(std::nullptr_t) { shader_.reset(); }
    const LinearGradient* getShader() const { return shader_.get(); }
    void setShadowLayer(float radius, float dx, float dy, uint32_t color) {
        shadow_r_ = radius, shadow_dx_ = dx, shadow_dy_ = dy, shadow_color_ = color;
    }
    bool hasShadow() const { return shadow_color_ >> 24 != 0; }
    float shadowRadius() const { return shadow_r_; }
    float shadowDx() const { return shadow_dx_; }
    float shadowDy() const { return shadow_dy_; }
    uint32_t shadowColor() const { return shadow_color_; }
    void setColorFilter(const ColorFilter& f) { filter_ = f; }
    const ColorFilter& getColorFilter() const { return filter_; }

    // text metrics (the typeface at the text size): advance widths, as Android's
    float measureText(const std::wstring& s) const { return measureText(s, 0, static_cast<int>(s.size())); }
    float measureText(const std::wstring& s, int from, int to) const;
    // how many characters of s[from, to) fit in maxWidth (forwards only); measured: their width
    int breakText(const std::wstring& s, int from, int to, bool forwards, float maxWidth, float* measured) const;
    int breakText(const std::wstring& s, bool forwards, float maxWidth, float* measured) const {
        return breakText(s, 0, static_cast<int>(s.size()), forwards, maxWidth, measured);
    }
    float ascent() const;  // the baseline's distance below the text's top (positive)

    Paint(const Paint& o) { *this = o; }
    Paint& operator=(const Paint& o) {
        flags_ = o.flags_, color_ = o.color_, style_ = o.style_, stroke_ = o.stroke_, text_size_ = o.text_size_;
        face_ = o.face_, bold_ = o.bold_, filter_ = o.filter_;
        shadow_r_ = o.shadow_r_, shadow_dx_ = o.shadow_dx_, shadow_dy_ = o.shadow_dy_, shadow_color_ = o.shadow_color_;
        shader_.reset(o.shader_ ? new LinearGradient(*o.shader_) : nullptr);
        return *this;
    }

private:
    int flags_;
    uint32_t color_ = Color::BLACK;
    Style style_ = FILL;
    float stroke_ = 0;
    float text_size_ = 12;
    Typeface face_ = SANS;
    bool bold_ = false;
    std::unique_ptr<LinearGradient> shader_;
    float shadow_r_ = 0, shadow_dx_ = 0, shadow_dy_ = 0;
    uint32_t shadow_color_ = 0;
    ColorFilter filter_;
};

// ARGB_8888 pixels (Android colour ints, not premultiplied)
class Bitmap {
public:
    Bitmap(int w, int h);
    ~Bitmap();
    static std::unique_ptr<Bitmap> createBitmap(int w, int h) { return std::unique_ptr<Bitmap>(new Bitmap(w, h)); }
    // Bitmap.createBitmap(colors, offset, stride, w, h, ARGB_8888)
    static std::unique_ptr<Bitmap> createBitmap(const uint32_t* colors, int offset, int stride, int w, int h);
    int getWidth() const { return w_; }
    int getHeight() const { return h_; }
    // setPixels(pixels, offset, stride, x, y, w, h)
    void setPixels(const uint32_t* src, int offset, int stride, int x, int y, int w, int h);
    void* gdi() const;  // (canvas.cpp: its GDI+ image)
    struct Image;       // the pixels and their GDI+ image (canvas.cpp)

private:
    friend class Canvas;
    int w_, h_;
    std::vector<uint32_t> raw_;  // what setPixels was last given for the whole bitmap (the same again: nothing to do)
    std::shared_ptr<Image> im_;  // (shared with a recorded frame's commands: they outlive the bitmap)
    Bitmap(const Bitmap&) = delete;
    Bitmap& operator=(const Bitmap&) = delete;
};

class Canvas {
public:
    enum ClipOp { OP_INTERSECT, OP_DIFFERENCE };  // Region.Op (DIFFERENCE is a windows.h macro)
    Canvas();
    ~Canvas();
    void resize(int w, int h);  // a new picture (cleared)
    int getWidth() const { return w_; }
    int getHeight() const { return h_; }
    void clear();  // all transparent

    // A picture drawn again only where it changed (the HUD: GDI+ draws on the
    // CPU, and most frames repeat the one before). record() starts a frame:
    // the drawing calls are kept, not drawn. finish() compares them with the
    // last frame's, clears and draws the parts that differ, and adds those
    // parts to dirty(), which the presenter uploads and empties.
    void record(int w, int h);
    void finish();
    std::vector<Rect>& dirty() { return dirty_; }
    bool blank() const { return blank_; }  // nothing drawn in the last recorded frame
    // The picture: premultiplied ARGB words, w x h, rows top-down
    const uint32_t* pixels();

    void drawRect(float l, float t, float r, float b, const Paint& p);
    void drawRect(const RectF& r, const Paint& p) { drawRect(r.left, r.top, r.right, r.bottom, p); }
    void drawRoundRect(const RectF& r, float rx, float ry, const Paint& p);
    void drawOval(float l, float t, float r, float b, const Paint& p);
    void drawPath(const Path& path, const Paint& p);
    // text with its baseline's left at (x, y)
    void drawText(const std::wstring& s, float x, float y, const Paint& p) {
        drawText(s, 0, static_cast<int>(s.size()), x, y, p);
    }
    void drawText(const std::wstring& s, int from, int to, float x, float y, const Paint& p);
    // src: a part of the bitmap (null: all of it), scaled into dst; paint: alpha,
    // bitmap filtering, colour filter (null: none, unfiltered)
    void drawBitmap(const Bitmap& b, const Rect* src, const RectF& dst, const Paint* p);

    int save();
    void restore();
    void clipRect(float l, float t, float r, float b, ClipOp op = OP_INTERSECT);
    void clipRect(const RectF& r, ClipOp op = OP_INTERSECT) { clipRect(r.left, r.top, r.right, r.bottom, op); }
    void rotate(float degrees, float px, float py);

private:
    static void text_at(void* graphics, const wchar_t* s, int n, float x, float y, const Paint& p);
    struct Impl;
    struct Cmd;
    Cmd* add(int op, const Paint* p, float l, float t, float r, float b, float margin);
    void replay(const Rect& r, const std::vector<Rect>& bounds);
    void draw_image(Bitmap::Image& im, const Rect* src, const RectF& dst, const Paint* p);
    Impl* d_ = nullptr;
    int w_ = 0, h_ = 0;
    std::vector<Rect> dirty_;
    bool blank_ = false;
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;
};

}  // namespace pchud
