// PC host: the Android-Canvas-like API of canvas.h over GDI+ (gdiplus.dll).
// Coordinates are pixel corners as on Android (PixelOffsetModeHalf: a pixel's
// centre is at +0.5); sharp bitmaps use nearest-neighbour scaling.
#define NOMINMAX
#include <windows.h>

#include <algorithm>
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

#include <cmath>
#include <cstring>
#include <map>

#include "canvas.h"

namespace pchud {
namespace {

namespace G = Gdiplus;

void startup() {
    static bool s_done;
    if (s_done) return;
    s_done = true;
    static ULONG_PTR s_token;
    G::GdiplusStartupInput in;
    G::GdiplusStartup(&s_token, &in, nullptr);
}

// The typefaces: Segoe UI for Android's DEFAULT, Cambria for SERIF, Consolas
// for MONOSPACE (each falling back to GDI+'s generic one)
G::FontFamily* family(int face) {
    static G::FontFamily* s_fam[3];
    if (!s_fam[face]) {
        startup();
        static const wchar_t* const kNames[3] = {L"Segoe UI", L"Cambria", L"Consolas"};
        G::FontFamily* f = new G::FontFamily(kNames[face]);
        if (f->GetLastStatus() != G::Ok || !f->IsAvailable()) {
            delete f;
            f = face == 0   ? G::FontFamily::GenericSansSerif()->Clone()
                : face == 1 ? G::FontFamily::GenericSerif()->Clone()
                            : G::FontFamily::GenericMonospace()->Clone();
        }
        s_fam[face] = f;
    }
    return s_fam[face];
}

int style_of(const Paint& p) { return p.isBold() ? G::FontStyleBold : G::FontStyleRegular; }

G::Font* font(const Paint& p) {
    static std::map<long long, G::Font*> s_fonts;
    float size = std::max(1.0f, p.getTextSize());
    long long key = static_cast<long long>(std::lround(size * 8)) * 8 + p.getTypeface() * 2 + (p.isBold() ? 1 : 0);
    auto it = s_fonts.find(key);
    if (it != s_fonts.end()) return it->second;
    if (s_fonts.size() > 96) {  // (sizes follow the view's size: a resize makes new ones)
        for (auto& f : s_fonts) delete f.second;
        s_fonts.clear();
    }
    G::Font* f = new G::Font(family(p.getTypeface()), size, style_of(p), G::UnitPixel);
    s_fonts[key] = f;
    return f;
}

const G::StringFormat* format() {
    static G::StringFormat* s_fmt;
    if (!s_fmt) {
        startup();
        s_fmt = G::StringFormat::GenericTypographic()->Clone();
        s_fmt->SetFormatFlags(s_fmt->GetFormatFlags() | G::StringFormatFlagsMeasureTrailingSpaces |
                              G::StringFormatFlagsNoWrap | G::StringFormatFlagsNoClip);
    }
    return s_fmt;
}

G::Graphics* measurer() {
    static G::Bitmap* s_bmp;
    static G::Graphics* s_g;
    if (!s_g) {
        startup();
        s_bmp = new G::Bitmap(4, 4, PixelFormat32bppPARGB);
        s_g = new G::Graphics(s_bmp);
        s_g->SetTextRenderingHint(G::TextRenderingHintAntiAlias);
        s_g->SetPageUnit(G::UnitPixel);
    }
    return s_g;
}

float measure(const Paint& p, const wchar_t* s, int n) {
    if (n <= 0) return 0;
    G::RectF bounds;
    measurer()->MeasureString(s, n, font(p), G::PointF(0, 0), format(), &bounds);
    return bounds.Width;
}

uint32_t with_alpha(uint32_t c, int a) {  // c's alpha scaled by a / 255
    return (c & 0xffffff) | static_cast<uint32_t>(Color::alpha(c) * a / 255) << 24;
}

// The paint's brush: its colour, or its shader modulated by its alpha
std::unique_ptr<G::Brush> brush(const Paint& p) {
    if (const LinearGradient* s = p.getShader()) {
        uint32_t c0 = with_alpha(s->c0, p.getAlpha()), c1 = with_alpha(s->c1, p.getAlpha());
        if (s->x0 == s->x1 && s->y0 == s->y1) return std::unique_ptr<G::Brush>(new G::SolidBrush(G::Color(c1)));
        G::LinearGradientBrush* b =
            new G::LinearGradientBrush(G::PointF(s->x0, s->y0), G::PointF(s->x1, s->y1), G::Color(c0), G::Color(c1));
        b->SetWrapMode(G::WrapModeTileFlipXY);  // (mirrored past the ends: as CLAMP at the edges)
        return std::unique_ptr<G::Brush>(b);
    }
    return std::unique_ptr<G::Brush>(new G::SolidBrush(G::Color(p.getColor())));
}

std::unique_ptr<G::Pen> pen(const Paint& p, G::Brush* b) {
    float w = p.getStrokeWidth();
    return std::unique_ptr<G::Pen>(new G::Pen(b, w > 0 ? w : 1.0f));
}

}  // namespace

// ------------------------------------------------------------------ Path
void Path::moveTo(float x, float y) {
    figs_.push_back(static_cast<int>(pts_.size() / 2));
    pts_.push_back(x), pts_.push_back(y);
}

void Path::lineTo(float x, float y) {
    if (figs_.empty()) figs_.push_back(0), pts_.push_back(0), pts_.push_back(0);  // (Android: from 0,0)
    pts_.push_back(x), pts_.push_back(y);
}

void Path::close() {
    if (!figs_.empty() && figs_.back() >= 0) figs_.back() = ~figs_.back();
}

// ----------------------------------------------------------------- Paint
float Paint::measureText(const std::wstring& s, int from, int to) const {
    from = std::max(0, from), to = std::min(static_cast<int>(s.size()), to);
    return measure(*this, s.data() + from, to - from);
}

int Paint::breakText(const std::wstring& s, int from, int to, bool, float maxWidth, float* measured) const {
    from = std::max(0, from), to = std::min(static_cast<int>(s.size()), to);
    // the widths grow with the length: the longest prefix that fits
    int lo = 0, hi = to - from;
    float w_lo = 0;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        float w = measure(*this, s.data() + from, mid);
        if (w <= maxWidth) lo = mid, w_lo = w;
        else hi = mid - 1;
    }
    if (measured) *measured = w_lo;
    return lo;
}

float Paint::ascent() const {
    static float s_ratio[3][2];  // (the family's metrics: slow to ask each time)
    float& ratio = s_ratio[face_][bold_ ? 1 : 0];
    if (ratio == 0) {
        G::FontFamily* f = family(face_);
        int st = bold_ ? G::FontStyleBold : G::FontStyleRegular;
        UINT16 em = f->GetEmHeight(st);
        ratio = em ? static_cast<float>(f->GetCellAscent(st)) / em : 0.8f;
    }
    return std::max(1.0f, text_size_) * ratio;
}

// ---------------------------------------------------------------- Bitmap
Bitmap::Bitmap(int w, int h) : w_(std::max(0, w)), h_(std::max(0, h)), pm_(static_cast<size_t>(w_) * h_, 0) {}

Bitmap::~Bitmap() { delete static_cast<G::Bitmap*>(gdi_); }

std::unique_ptr<Bitmap> Bitmap::createBitmap(const uint32_t* colors, int offset, int stride, int w, int h) {
    std::unique_ptr<Bitmap> b(new Bitmap(w, h));
    b->setPixels(colors, offset, stride, 0, 0, w, h);
    return b;
}

void Bitmap::setPixels(const uint32_t* src, int offset, int stride, int x, int y, int w, int h) {
    for (int j = 0; j < h; j++) {
        if (y + j < 0 || y + j >= h_) continue;
        const uint32_t* s = src + offset + static_cast<size_t>(j) * stride;
        uint32_t* d = pm_.data() + static_cast<size_t>(y + j) * w_;
        for (int i = 0; i < w; i++) {
            if (x + i < 0 || x + i >= w_) continue;
            uint32_t c = s[i], a = c >> 24;
            d[x + i] = a == 255 ? c
                       : a == 0 ? 0
                                : a << 24 | (((c >> 16 & 255) * a + 127) / 255) << 16 |
                                      (((c >> 8 & 255) * a + 127) / 255) << 8 | ((c & 255) * a + 127) / 255;
        }
    }
    dirty_ = true;
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-3): part of the Android Canvas API nothing here
// calls. Out of the build, kept for reference.
#if 0
uint32_t Bitmap::getPixel(int x, int y) const {
    if (x < 0 || y < 0 || x >= w_ || y >= h_) return 0;
    uint32_t c = pm_[static_cast<size_t>(y) * w_ + x], a = c >> 24;
    if (a == 0 || a == 255) return c;
    return a << 24 | std::min(255u, (c >> 16 & 255) * 255 / a) << 16 | std::min(255u, (c >> 8 & 255) * 255 / a) << 8 |
           std::min(255u, (c & 255) * 255 / a);
}
#endif

void* Bitmap::gdi() const {
    if (dirty_ || !gdi_) {
        startup();
        delete static_cast<G::Bitmap*>(gdi_);
        gdi_ = w_ && h_ ? new G::Bitmap(w_, h_, w_ * 4, PixelFormat32bppPARGB,
                                        reinterpret_cast<BYTE*>(const_cast<uint32_t*>(pm_.data())))
                        : nullptr;
        dirty_ = false;
    }
    return gdi_;
}

// ---------------------------------------------------------------- Canvas
struct Canvas::Impl {
    std::vector<uint32_t> buf;
    G::Bitmap* bmp = nullptr;
    G::Graphics* g = nullptr;
    std::vector<G::GraphicsState> saved;
    void free() {
        delete g;
        delete bmp;
        g = nullptr, bmp = nullptr;
        saved.clear();
    }
    void smooth(const Paint& p) {
        g->SetSmoothingMode(p.isAntiAlias() ? G::SmoothingModeAntiAlias8x8 : G::SmoothingModeNone);
    }
    // fill and/or stroke a shape as the paint's style says
    template <class Fill, class Stroke> void shape(const Paint& p, Fill fill, Stroke stroke) {
        if (!g) return;
        smooth(p);
        std::unique_ptr<G::Brush> b = brush(p);
        if (p.getStyle() != Paint::STROKE) fill(b.get());
        if (p.getStyle() != Paint::FILL) {
            std::unique_ptr<G::Pen> pn = pen(p, b.get());
            stroke(pn.get());
        }
    }
};

Canvas::Canvas() : d_(new Impl) { startup(); }

Canvas::~Canvas() {
    d_->free();
    delete d_;
}

void Canvas::resize(int w, int h) {
    w = std::max(1, w), h = std::max(1, h);
    if (w == w_ && h == h_ && d_->g) {
        clear();
        return;
    }
    d_->free();
    w_ = w, h_ = h;
    d_->buf.assign(static_cast<size_t>(w) * h, 0);
    d_->bmp = new G::Bitmap(w, h, w * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(d_->buf.data()));
    d_->g = new G::Graphics(d_->bmp);
    d_->g->SetPageUnit(G::UnitPixel);
    d_->g->SetPixelOffsetMode(G::PixelOffsetModeHalf);
    d_->g->SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    d_->g->SetCompositingMode(G::CompositingModeSourceOver);
    d_->g->SetCompositingQuality(G::CompositingQualityHighSpeed);
}

void Canvas::clear() {
    if (!d_->g) return;
    d_->g->Flush(G::FlushIntentionSync);
    std::fill(d_->buf.begin(), d_->buf.end(), 0u);
}

const uint32_t* Canvas::pixels() {
    if (!d_->g) return nullptr;
    d_->g->Flush(G::FlushIntentionSync);
    return d_->buf.data();
}

void Canvas::drawRect(float l, float t, float r, float b, const Paint& p) {
    if (r <= l || b <= t) return;
    G::RectF rc(l, t, r - l, b - t);
    G::Graphics* g = d_->g;
    d_->shape(p, [&](G::Brush* br) { g->FillRectangle(br, rc); }, [&](G::Pen* pn) { g->DrawRectangle(pn, rc); });
}

void Canvas::drawRoundRect(const RectF& r, float rx, float ry, const Paint& p) {
    float w = r.width(), h = r.height();
    if (w <= 0 || h <= 0) return;
    rx = std::min(rx, w / 2), ry = std::min(ry, h / 2);
    G::GraphicsPath gp(G::FillModeWinding);
    if (rx <= 0 || ry <= 0) {
        gp.AddRectangle(G::RectF(r.left, r.top, w, h));
    } else {
        float dx = rx * 2, dy = ry * 2;
        gp.AddArc(r.left, r.top, dx, dy, 180, 90);
        gp.AddArc(r.right - dx, r.top, dx, dy, 270, 90);
        gp.AddArc(r.right - dx, r.bottom - dy, dx, dy, 0, 90);
        gp.AddArc(r.left, r.bottom - dy, dx, dy, 90, 90);
        gp.CloseFigure();
    }
    G::Graphics* g = d_->g;
    d_->shape(p, [&](G::Brush* br) { g->FillPath(br, &gp); }, [&](G::Pen* pn) { g->DrawPath(pn, &gp); });
}

void Canvas::drawOval(float l, float t, float r, float b, const Paint& p) {
    if (r <= l || b <= t) return;
    G::RectF rc(l, t, r - l, b - t);
    G::Graphics* g = d_->g;
    d_->shape(p, [&](G::Brush* br) { g->FillEllipse(br, rc); }, [&](G::Pen* pn) { g->DrawEllipse(pn, rc); });
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-3): part of the Android Canvas API nothing here
// calls. Out of the build, kept for reference.
#if 0
void Canvas::drawLine(float x0, float y0, float x1, float y1, const Paint& p) {
    if (!d_->g) return;
    d_->smooth(p);
    std::unique_ptr<G::Brush> b = brush(p);
    std::unique_ptr<G::Pen> pn = pen(p, b.get());
    d_->g->DrawLine(pn.get(), x0, y0, x1, y1);
}
#endif

void Canvas::drawPath(const Path& path, const Paint& p) {
    const std::vector<float>& pts = path.points();
    const std::vector<int>& figs = path.figures();
    if (figs.empty()) return;
    G::GraphicsPath gp(G::FillModeWinding);  // (Android's default fill type)
    int npts = static_cast<int>(pts.size() / 2);
    for (size_t f = 0; f < figs.size(); f++) {
        bool closed = figs[f] < 0;
        int from = closed ? ~figs[f] : figs[f];
        int to = f + 1 < figs.size() ? (figs[f + 1] < 0 ? ~figs[f + 1] : figs[f + 1]) : npts;
        if (to - from < 2) continue;
        std::vector<G::PointF> v;
        for (int i = from; i < to; i++) v.push_back(G::PointF(pts[2 * i], pts[2 * i + 1]));
        gp.StartFigure();
        gp.AddLines(v.data(), static_cast<INT>(v.size()));
        if (closed) gp.CloseFigure();
    }
    G::Graphics* g = d_->g;
    d_->shape(p, [&](G::Brush* br) { g->FillPath(br, &gp); }, [&](G::Pen* pn) { g->DrawPath(pn, &gp); });
}

void Canvas::drawText(const std::wstring& s, int from, int to, float x, float y, const Paint& p) {
    G::Graphics* g = d_->g;
    from = std::max(0, from), to = std::min(static_cast<int>(s.size()), to);
    if (!g || to <= from) return;
    G::Matrix m;
    g->GetTransform(&m);
    if (p.getShader() || !m.IsIdentity()) {  // (a gradient or a rotation: drawn as it is)
        text_at(g, s.data() + from, to - from, x, y, p);
        return;
    }
    // Text is drawn once into a picture of its own, then copied: GDI+'s text (and its
    // outlines, the shadow's copies) costs a lot each frame, and the HUD's texts stay.
    // Placed to a quarter pixel.
    float qx = std::floor(x * 4 + 0.5f) / 4, qy = std::floor(y * 4 + 0.5f) / 4;
    float top = qy - p.ascent();
    int x0 = static_cast<int>(std::floor(qx)), y0 = static_cast<int>(std::floor(top));
    float fx = qx - x0, fy = top - y0;
    std::wstring key;
    {
        const uint32_t v[] = {static_cast<uint32_t>(fx * 4) | static_cast<uint32_t>(fy * 4 + 0.5f) << 4 |
                                  static_cast<uint32_t>(p.getStyle()) << 8 | p.getTypeface() << 10 | (p.isBold() ? 1u : 0u) << 12,
                              p.getColor()};
        const float fl[] = {p.getTextSize(), p.getStrokeWidth(), p.shadowRadius(), p.shadowDx(), p.shadowDy()};
        key.append(reinterpret_cast<const wchar_t*>(v), sizeof(v) / sizeof(wchar_t));
        key.append(reinterpret_cast<const wchar_t*>(fl), sizeof(fl) / sizeof(wchar_t));
        key += static_cast<wchar_t>(p.hasShadow() ? p.shadowColor() >> 16 : 0);
        key += static_cast<wchar_t>(p.hasShadow() ? p.shadowColor() & 0xffff : 0);
        key.append(s, from, to - from);
    }
    struct Run {
        G::Bitmap* bmp;
        int dx, dy;  // its top left from (x0, y0)
    };
    static std::map<std::wstring, Run> s_runs;
    auto it = s_runs.find(key);
    if (it == s_runs.end()) {
        if (s_runs.size() > 600) {  // (the texts of a while: made again as needed)
            for (auto& r : s_runs) delete r.second.bmp;
            s_runs.clear();
        }
        float size = std::max(1.0f, p.getTextSize());
        int pad = static_cast<int>(std::ceil(p.getStrokeWidth() / 2 + size * 0.3f + 2 +
                                             (p.hasShadow() ? std::fabs(p.shadowDx()) + std::fabs(p.shadowDy()) + p.shadowRadius() : 0)));
        int w = static_cast<int>(std::ceil(measure(p, s.data() + from, to - from))) + 2 * pad + 1;
        int h = static_cast<int>(std::ceil(size * 1.45f)) + 2 * pad + 1;
        Run r{new G::Bitmap(std::max(1, w), std::max(1, h), PixelFormat32bppPARGB), -pad, -pad};
        G::Graphics rg(r.bmp);
        rg.SetPageUnit(G::UnitPixel);
        rg.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        rg.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
        rg.Clear(G::Color(0, 0, 0, 0));
        text_at(&rg, s.data() + from, to - from, pad + fx, pad + fy + p.ascent(), p);
        it = s_runs.emplace(key, r).first;
    }
    g->SetInterpolationMode(G::InterpolationModeNearestNeighbor);
    G::Bitmap* b = it->second.bmp;
    g->DrawImage(b, G::Rect(x0 + it->second.dx, y0 + it->second.dy, b->GetWidth(), b->GetHeight()), 0, 0,
                 b->GetWidth(), b->GetHeight(), G::UnitPixel);
}

// Text with its baseline's left at (x, y), the shadow layer under it
void Canvas::text_at(void* graphics, const wchar_t* str, int n, float x, float y, const Paint& p) {
    G::Graphics* g = static_cast<G::Graphics*>(graphics);
    G::Font* f = font(p);
    G::PointF at(x, y - p.ascent());
    G::FontFamily* fam = family(p.getTypeface());
    bool outline = p.getStyle() != Paint::FILL;
    std::unique_ptr<G::GraphicsPath> gp;
    if (outline) {  // the text's outline (a stroke style)
        gp.reset(new G::GraphicsPath(G::FillModeWinding));
        gp->AddString(str, n, fam, style_of(p), std::max(1.0f, p.getTextSize()), at, format());
    }
    g->SetSmoothingMode(G::SmoothingModeAntiAlias8x8);
    auto draw = [&](float dx, float dy, G::Brush* b) {
        if (!outline) {
            g->DrawString(str, n, f, G::PointF(at.X + dx, at.Y + dy), format(), b);
            return;
        }
        G::Matrix m;
        m.Translate(dx, dy);
        G::GraphicsPath* q = gp->Clone();
        q->Transform(&m);
        float w = p.getStrokeWidth();
        G::Pen pn(b, w > 0 ? w : 1.0f);
        pn.SetLineJoin(G::LineJoinRound);
        if (p.getStyle() == Paint::FILL_AND_STROKE) g->FillPath(b, q);
        g->DrawPath(&pn, q);
        delete q;
    };
    if (p.hasShadow()) {
        // the shadow layer, its blur as five soft copies around its offset
        uint32_t sc = with_alpha(p.shadowColor(), p.getAlpha());
        int a = Color::alpha(sc) * 3 / 10;
        G::SolidBrush sb(G::Color((sc & 0xffffff) | static_cast<uint32_t>(a) << 24));
        float r = p.shadowRadius() * 0.5f;
        static const float kOff[5][2] = {{0, 0}, {-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
        for (const auto& o : kOff) draw(p.shadowDx() + o[0] * r, p.shadowDy() + o[1] * r, &sb);
    }
    std::unique_ptr<G::Brush> b = brush(p);
    draw(0, 0, b.get());
}

void Canvas::drawBitmap(const Bitmap& bmp, const Rect* src, const RectF& dst, const Paint* p) {
    G::Graphics* g = d_->g;
    G::Bitmap* img = static_cast<G::Bitmap*>(bmp.gdi());
    if (!g || !img || dst.width() <= 0 || dst.height() <= 0) return;
    float sx = 0, sy = 0, sw = static_cast<float>(bmp.getWidth()), sh = static_cast<float>(bmp.getHeight());
    if (src) sx = static_cast<float>(src->left), sy = static_cast<float>(src->top), sw = static_cast<float>(src->width()),
             sh = static_cast<float>(src->height());
    if (sw <= 0 || sh <= 0) return;
    G::ImageAttributes ia;
    ia.SetWrapMode(G::WrapModeTileFlipXY);  // (no blending with nothing at the edges)
    G::ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 0, 1}}};
    bool identity = true;
    if (p) {
        const ColorFilter& f = p->getColorFilter();
        if (f.kind == ColorFilter::LIGHTING) {  // rgb * mul / 255 + add
            cm.m[0][0] = Color::red(f.mul) / 255.0f, cm.m[1][1] = Color::green(f.mul) / 255.0f;
            cm.m[2][2] = Color::blue(f.mul) / 255.0f;
            cm.m[4][0] = Color::red(f.add) / 255.0f, cm.m[4][1] = Color::green(f.add) / 255.0f;
            cm.m[4][2] = Color::blue(f.add) / 255.0f;
            identity = false;
        } else if (f.kind == ColorFilter::SATURATION) {  // Android's ColorMatrix.setSaturation
            const float lr = 0.213f, lg = 0.715f, lb = 0.072f, s = f.sat;
            const float a[3][3] = {{lr + (1 - lr) * s, lg - lg * s, lb - lb * s},
                                   {lr - lr * s, lg + (1 - lg) * s, lb - lb * s},
                                   {lr - lr * s, lg - lg * s, lb + (1 - lb) * s}};
            for (int out = 0; out < 3; out++)
                for (int in = 0; in < 3; in++) cm.m[in][out] = a[out][in];
            identity = false;
        }
        if (p->getAlpha() != 255) cm.m[3][3] = p->getAlpha() / 255.0f, identity = false;
    }
    if (!identity) ia.SetColorMatrix(&cm);
    bool filter = p && p->isFilterBitmap();
    g->SetInterpolationMode(!filter                                        ? G::InterpolationModeNearestNeighbor
                            : dst.width() < sw * 0.75f || dst.height() < sh * 0.75f ? G::InterpolationModeHighQualityBilinear
                                                                                  : G::InterpolationModeBilinear);
    g->DrawImage(img, G::RectF(dst.left, dst.top, dst.width(), dst.height()), sx, sy, sw, sh, G::UnitPixel, &ia);
}

int Canvas::save() {
    if (!d_->g) return 0;
    d_->saved.push_back(d_->g->Save());
    return static_cast<int>(d_->saved.size());
}

void Canvas::restore() {
    if (!d_->g || d_->saved.empty()) return;
    d_->g->Restore(d_->saved.back());
    d_->saved.pop_back();
}

void Canvas::clipRect(float l, float t, float r, float b, ClipOp op) {
    if (!d_->g) return;
    d_->g->SetClip(G::RectF(l, t, std::max(0.0f, r - l), std::max(0.0f, b - t)),
                   op == OP_INTERSECT ? G::CombineModeIntersect : G::CombineModeExclude);
}

void Canvas::rotate(float degrees, float px, float py) {
    if (!d_->g) return;
    d_->g->TranslateTransform(px, py);
    d_->g->RotateTransform(degrees);
    d_->g->TranslateTransform(-px, -py);
}

// Parked 2026-11-05 (docs/REVIEW.md HUD-3): part of the Android Canvas API nothing here
// calls. Out of the build, kept for reference.
#if 0
void Canvas::translate(float dx, float dy) {
    if (d_->g) d_->g->TranslateTransform(dx, dy);
}
#endif

}  // namespace pchud
