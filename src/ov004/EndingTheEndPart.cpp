// Dragon Quest V: the ending's "The End" (overlay 4); DQV's own
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/RenderObject.hpp"

THUMB EndingTheEndPart::EndingTheEndPart()
{
}

THUMB EndingTheEndPart::~EndingTheEndPart()
{
}

THUMB EndingTheEndPart* EndingTheEndPart::getSingleton()
{
    static EndingTheEndPart s_instance;
    return &s_instance;
}

THUMB void EndingTheEndPart::initialize()
{
    dss::Fix32 scale;
    scale.value = 0x320;
    DSSAObject::setDefaultScale(scale);
    DSSAObject::setPriority(1);
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/ending/the_end/pen.tex");
    textureData_.setup(path, 0, 0);
    texture_ = (TextureObject*)textureData_.getAddr();
    texture_->setupVram(1);
    dss::sprintf_s(path, sizeof(path), "data/ending/the_end/pen.dssa");
    penData_.setup(path, 0, 0);
    pen_.setup(penData_.getAddr());
    pen_.setTexture(texture_);
    pen_.pause(true);
    dss::Fix32Vector3 pos(0.0f, 18.0f, 0.0f);
    pen_.setPosition(pos);
    the_[0].loadFile("data/ending/the_end/the_u.tex", 0);
    the_[1].loadFile("data/ending/the_end/the_d.tex", 0);
    end_[0].loadFile("data/ending/the_end/end_u.tex", 0);
    end_[1].loadFile("data/ending/the_end/end_d.tex", 0);
    paletteData_.setup("data/ending/the_end/end.pam", 0, 0);
    palette_.anim_.setup(paletteData_.getAddr());
    wait_ = 0;
    frame_ = 0;
    dss::memcpy(colors_, palette_.anim_.getColor(0), palette_.anim_.getColorCount() * 2);
    for (int i = 0; i < 2; i++) {
        the_[i].setAlpha(31);
        int polygonID = 60 - i;
        the_[i].setPolygonID(polygonID);
        the_[i].setMainScreen();
        the_[i].setSize(64, 64);
        the_[i].setTexCoords(0, 0, 64, 64);
        the_[i].setPosition(64, 64);
        end_[i].setAlpha(31);
        end_[i].setPolygonID(polygonID);
        end_[i].setMainScreen();
        end_[i].setSize(64, 64);
        end_[i].setTexCoords(0, 0, 64, 64);
        end_[i].setPosition(128, 64);
    }
    playing_ = 1;
    pen_.start(0);
}

THUMB void EndingTheEndPart::terminate()
{
    the_[0].unload();
    the_[1].unload();
    end_[0].unload();
    end_[1].unload();
    paletteData_.cleanup();
    palette_.unkfunc_0205b648();
    texture_->freeVram();
    textureData_.cleanup();
    pen_.cleanup();
    penData_.cleanup();
}

THUMB void EndingTheEndPart::execute()
{
    update();
}

THUMB void EndingTheEndPart::draw()
{
    setupOrtho2D();
    for (int i = 0; i < 2; i++) {
        the_[i].draw();
        end_[i].draw();
    }
    if (getDisplayFrame() & 1) {
        if (!pen_.isEnd()) {
            pen_.draw();
        }
    }
}

// the palette's next frame once its wait is over; the letters' pixels whose
// colour is still 0 are cleared and the textures sent to VRAM again
THUMB void EndingTheEndPart::update()
{
    if (playing_ == 0) {
        return;
    }
    pen_.execute();
    wait_++;
    if (wait_ >= palette_.anim_.getWait(frame_)) {
        wait_ = 0;
        frame_++;
        if (frame_ >= palette_.anim_.getFrameCount()) {
            playing_ = 0;
            return;
        }
        dss::memcpy(colors_, palette_.anim_.getColor(frame_), palette_.anim_.getColorCount() * 2);
    }
    unsigned char* pixels = (unsigned char*)the_[0].getTextureData();
    for (int x = 0; x < 64; x++) {
        for (int y = 0; y < 64; y++) {
            if (colors_[pixels[x + y * 64]] == 0) {
                pixels[x + y * 64] = 0;
            }
        }
    }
    pixels = (unsigned char*)end_[0].getTextureData();
    for (int x = 0; x < 64; x++) {
        for (int y = 0; y < 64; y++) {
            if (colors_[pixels[x + y * 64]] == 0) {
                pixels[x + y * 64] = 0;
            }
        }
    }
    the_[0].freeVram();
    the_[0].allocVram();
    the_[0].transferToVram();
    end_[0].freeVram();
    end_[0].allocVram();
    end_[0].transferToVram();
}

THUMB int EndingTheEndPart::isEnd()
{
    return playing_ == 0;
}
