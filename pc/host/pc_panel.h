// PC host: the Thor's bottom panel as a corner overlay (panel.cpp)
#pragma once
#include "pc_host.h"

#include <cstdint>
#include <string>

namespace pcpanel {
void toggle();  // the Panel key: full, compact, off (kept in settings.ini)
// once a frame: what the game reports (a few times a second); whether it shows
// (hidden: the title, full-screen pictures)
void frame(bool any_menu, bool battle, bool hidden);
// where the party's windows end in a view h pixels tall (0: not shown): the HUD's
// windows start below them, the battle's turn order right of them
float strip_bottom(int h);
float strip_right(int h);
void mark(const std::wstring& name);  // battle: the member choosing or targeted (empty: none)
bool visible();
// the picture over the 16:9 view (w x h: the view's size), premultiplied ARGB
void draw(int w, int h, bool any_menu, bool talking);
const uint32_t* pixels();
int generation();  // changes with each new picture (draw() leaves an unchanged one as it is)
int width();
int height();
bool click(float x, float y);  // view pixels: a card chooses that member
}  // namespace pcpanel
