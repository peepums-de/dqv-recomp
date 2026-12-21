// PC host: the Thor's bottom panel as a corner overlay (panel.cpp)
#pragma once
#include "pc_host.h"

#include <cstdint>

namespace pcpanel {
void toggle();  // the Panel key: full, compact, off (kept in settings.ini)
// once a frame: what the game reports (a few times a second); whether it shows
void frame(bool any_menu, bool battle, bool title);
bool visible();
// the picture over the 16:9 view (w x h: the view's size), premultiplied ARGB
void draw(int w, int h, bool any_menu);
const uint32_t* pixels();
int generation();  // changes with each new picture (draw() leaves an unchanged one as it is)
int width();
int height();
bool click(float x, float y);  // view pixels: a card chooses that member
}  // namespace pcpanel
