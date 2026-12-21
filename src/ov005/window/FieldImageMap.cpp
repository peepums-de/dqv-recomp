// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldImageMap.cpp, changed to DQV's
// (Thumb; in the world map overlay, ov005): a map per field type (3 of them), loaded in
// setup and shown at once; the parchment map is unloaded while the large map shows
#include "ov001/window/FieldImageMap.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/global/DqvGlobal.hpp"

// The modded build once left the parchment map of the upper screen out (the HD
// view shows the lower screen only). It is drawn again: the app's minimap on the
// world map is that picture (gx3d::render_upper), as on the DS. 1 leaves it out
// again: Y then goes straight to the large map, which the app shows while it is
// open (phases 5 to 8, read at 0x02169DF4), and closing it comes back to phase 2.
#define DQ5_NO_UPPER_MAP 0

THUMB FieldImageMap::FieldImageMap()
{
    alpha_ = 0;
    phase_ = 0;
}

THUMB FieldImageMap::~FieldImageMap()
{
}

THUMB void FieldImageMap::setup(Render* render)
{
    render_ = render;
    switch (data_0209d6cc.getFieldType()) {
    case 0:
        map_ = &globalMap_;
        break;
    case 1:
    case 2:
        map_ = &subWorldMapGW_;
        break;
    case 3:
        map_ = &subWorldMapYW_;
        break;
    }
    if (!DQ5_NO_UPPER_MAP) {
        map_->setup();
    }
    phase_ = 2;
}

THUMB void FieldImageMap::cleanup()
{
    if (!DQ5_NO_UPPER_MAP) {
        map_->cleanup();
    }
    render_ = NULL;
}

THUMB void FieldImageMap::execute()
{
    switch (phase_) {
    case 2:
        if (DQ5_NO_UPPER_MAP) {
            break;
        }
        alpha_ = 0x1f;
        map_->playerMapPosition();
        map_->setAlpha(alpha_);
        break;
    case 3:
        if (DQ5_NO_UPPER_MAP) {
            phase_ = 4;
            alpha_ = 0;
            break;
        }
        if (--alpha_ < 0) {
            map_->cleanup();
            phase_ = 4;
            alpha_ = 0;
        }
        map_->playerMapPosition();
        map_->setAlpha(alpha_);
        break;
    case 4:
        if (getDisplayFrame() & 1) {
            return;
        }
        phase_ = 5;
        largeMap_.open(render_);
        break;
    case 5:
        if (++alpha_ >= 0x1f) {
            phase_ = 7;
            alpha_ = 0x1f;
        }
        largeMap_.setAlpha(alpha_);
        break;
    case 6:
        break;
    case 7:
        alpha_ = 0x1f;
        largeMap_.setAlpha(alpha_);
        largeMap_.update();
        break;
    case 8:
        if (--alpha_ < 0) {
            largeMap_.close();
            phase_ = DQ5_NO_UPPER_MAP ? 2 : 0;
            alpha_ = 0;
        }
        largeMap_.setAlpha(alpha_);
        break;
    case 0:
        if (getDisplayFrame() & 1) {
            return;
        }
        map_->setup();
        phase_ = 1;
        break;
    case 1:
        if (++alpha_ >= 0x1f) {
            phase_ = 2;
            alpha_ = 0x1f;
        }
        map_->playerMapPosition();
        map_->setAlpha(alpha_);
        break;
    case 9:
        break;
    }
}

THUMB void FieldImageMap::draw()
{
    setupOrtho2DBackground();
    if (!DQ5_NO_UPPER_MAP) {
        map_->draw();
    }
}

THUMB void FieldImageMap::load()
{
    if (!DQ5_NO_UPPER_MAP) {
        map_->load();
    }
}

THUMB void FieldImageMap::startClose()
{
    phase_ = 8;
}

THUMB void FieldImageMap::startOpen()
{
    phase_ = 3;
}

THUMB void FieldImageMap::open()
{
    startOpen();
}

THUMB void FieldImageMap::close()
{
    startClose();
}

THUMB int FieldImageMap::isOpen()
{
    return phase_ == 7;
}

THUMB int FieldImageMap::isClose()
{
    return phase_ == 2;
}
