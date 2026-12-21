// PC host: DqStyle.java (the Thor app) in C++, kept close to it so fixes can
// be mirrored. The game's window look, drawn in its own pixels: from the
// outside in, a light grey line, a white line and a dark grey line, with
// stepped corners, around a black (or see-through dark) fill; the gold
// pointer the game puts by the chosen command. Sizes are in DS pixels, k view
// pixels each. (The Thor's panel and battle pad use it; HudView does not.)
#pragma once
#include <string>

#include "canvas.h"

namespace pchud {
namespace DqStyle {
constexpr uint32_t GREY = 0xffbab2b2, WHITE = 0xfffbfbfb, DARK = 0xff414141;
constexpr uint32_t FILL = Color::BLACK, FILL_SEE = 0xd8101418;  // the command buttons let the scene show
constexpr uint32_t TEXT = 0xfff8f8f8, DIM = 0xff9a9aa0, GOLD = 0xfff8d048, RED = 0xfff86048, ORANGE = 0xfff8a830;
constexpr int FRAME = 3;  // the frame's width in DS pixels

/** A window over r (its size a whole number of DS pixels at k). */
void window(Canvas& c, const RectF& r, float k, uint32_t fill);
/** A dividing line across the window at DS row y (from the window's top), joined to the frame. */
void divider(Canvas& c, const RectF& r, float k, int y);
/** The gold pointer with its tip at (x, cy). */
void pointer(Canvas& c, float x, float cy, float k);
/** An HP gauge: dark trough, green/yellow/red by what is left. */
void gauge(Canvas& c, float x, float y, float w, float h, float frac);
/** The game's in-sentence names ("slime") as titles. */
std::wstring title(const std::wstring& s);
}  // namespace DqStyle
}  // namespace pchud
