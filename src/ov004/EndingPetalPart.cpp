// Dragon Quest V: the ending's credits (overlay 4); DQV's own. The credits pictures
// (endroll%02d.tex.lz, a region's own set, dummy.tex.lz past the last) scroll up
// one pixel a frame through three sprites in turn, each loaded when its picture
// reaches the bottom; petals (hanabira_1-3.dssa) start at the heights
// dq5ds_endhanabira.dat gives; the ending 5 fades the last picture and stops, the
// others hand over to DqvGameStart when the last picture is 0x120 high.
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/RenderObject.hpp"

THUMB EndingPetalPart::EndingPetalPart()
{
}

THUMB EndingPetalPart::~EndingPetalPart()
{
}

THUMB EndingPetalPart* EndingPetalPart::getSingleton()
{
    static EndingPetalPart s_instance;
    return &s_instance;
}

THUMB void EndingPetalPart::initialize()
{
    EndHanabiraData::load();
    if (unkfunc_dqv_020464e8() == 1) {
        first_[0] = 0;
        last_[0] = 3;
        first_[1] = 4;
        last_[1] = 8;
        first_[2] = 9;
        last_[2] = 0xc;
        first_[3] = 0xd;
        last_[3] = 0x11;
        first_[4] = 0x12;
        last_[4] = 0x17;
        first_[5] = 0x18;
        last_[5] = 0x3d;
    } else if (unkfunc_dqv_020464e8() == 2) {
        first_[0] = 0;
        last_[0] = 3;
        first_[1] = 4;
        last_[1] = 7;
        first_[2] = 8;
        last_[2] = 0xe;
        first_[3] = 0xf;
        last_[3] = 0x13;
        first_[4] = 0x14;
        last_[4] = 0x19;
        first_[5] = 0x1a;
        last_[5] = 0x3d;
    } else {
        first_[0] = 0;
        last_[0] = 3;
        first_[1] = 4;
        last_[1] = 7;
        first_[2] = 8;
        last_[2] = 0xd;
        first_[3] = 0xe;
        last_[3] = 0x11;
        first_[4] = 0x12;
        last_[4] = 0x17;
        first_[5] = 0x18;
        last_[5] = 0x3d;
    }
    ending_ = unkfunc_dqv_02043afc()->unk04_;
    if (ending_ != 5) {
        count_ = last_[ending_] - first_[ending_] + 3;
    } else {
        count_ = last_[ending_] - first_[ending_] + 1;
    }
    for (int i = 0; i < count_; i++) {
        y_[i] = 0x180 + i * 0xc0;
    }
    for (int i = 0; i < 3; i++) {
        offset_[i] = i * 0xc0;
        sprites_[i].enable_ = 0;
    }
    state_ = 0;
    counter_ = 0;
    done_ = 0;
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/ending/animation/hanabira.tex");
    petalTextureData_.setup(path, 0, 0);
    petalTexture_ = (TextureObject*)petalTextureData_.getAddr();
    petalTexture_->setupVram(0);
    for (int i = 0; i < 3; i++) {
        dss::sprintf_s(path, sizeof(path), "data/ending/animation/hanabira_%d.dssa", i + 1);
        petalData_[i].setup(path, 0, 0);
        petals_[i].setup(petalData_[i].getAddr());
        petals_[i].setTexture(petalTexture_);
        petals_[i].pause(true);
    }
}

THUMB void EndingPetalPart::terminate()
{
    for (int i = 0; i < 3; i++) {
        if (textureData_[i].getAddr()) {
            textures_[i]->freeVram();
            textureData_[i].cleanup();
        }
    }
    petalTexture_->freeVram();
    petalTextureData_.cleanup();
    for (int i = 0; i < 3; i++) {
        petalData_[i].cleanup();
    }
}

THUMB void EndingPetalPart::execute()
{
    char path[128];
    switch (state_) {
    case 0:
        if (counter_ == 30) {
            setState(1);
            counter_ = 0;
        }
        counter_++;
        break;
    case 1:
        for (int i = 0; i < count_; i++) {
            if (y_[i] == 0x180) {
                int slot = i % 3;
                if (i + first_[ending_] <= last_[ending_]) {
                    if (unkfunc_dqv_020464e8() == 1) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/jp/endroll%02d.tex.lz", i + first_[ending_]);
                    } else if (unkfunc_dqv_020464e8() == 2) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/na/endroll%02d.tex.lz", i + first_[ending_]);
                    } else {
                        dss::sprintf_s(path, sizeof(path), "data/ending/eu/endroll%02d.tex.lz", i + first_[ending_]);
                    }
                } else {
                    if (unkfunc_dqv_020464e8() == 1) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/jp/dummy.tex.lz");
                    } else if (unkfunc_dqv_020464e8() == 2) {
                        dss::sprintf_s(path, sizeof(path), "data/ending/na/dummy.tex.lz");
                    } else {
                        dss::sprintf_s(path, sizeof(path), "data/ending/eu/dummy.tex.lz");
                    }
                }
                if (sprites_[slot].enable_) {
                    // the sprite has a texture: its pixels and palette replaced
                    LZDataObject data;
                    data.setup(path, 0, 1);
                    TextureObject* texture = (TextureObject*)data.getAddr();
                    dss::memcpy((void*)textures_[slot]->getTexData(), (char*)texture + texture->getTexData(), 0x6000);
                    dss::memcpy((void*)textures_[slot]->getPlttData(), (char*)texture + texture->getPlttData(), 0x20);
                    textures_[slot]->transferToVram(0);
                    data.cleanup();
                } else {
                    textureData_[slot].setup(path, 0, 1);
                    textures_[slot] = (TextureObject*)textureData_[slot].getAddr();
                    sprites_[slot].texture_ = textures_[slot];
                    sprites_[slot].enable_ = 1;
                    textures_[slot]->setupVram(0);
                }
                sprites_[slot].screens_ = 3;
                sprites_[slot].setUV(0, 0, 0x100, 0xc0);
                sprites_[slot].setSize(0x100, 0xc0);
            }
            y_[i]--;
        }
        for (int i = 0; i < count_; i++) {
            if (i + first_[ending_] <= last_[ending_]) {
                if (y_[i] == EndHanabiraData::get(i + first_[ending_])->y + 0xc0) {
                    petals_[EndHanabiraData::get(i + first_[ending_])->getPetal() - 1].start(0);
                }
            }
        }
        if (y_[count_ - 1] <= 0xc0 && ending_ == 5) {
            sprites_[(count_ - 3) % 3].setAlpha(0);
            if (unkfunc_dqv_020464e8() == 1) {
                setState(3);
                done_ = 0;
            } else {
                setState(4);
                done_ = 1;
            }
            counter_ = 0;
            return;
        }
        if (y_[count_ - 1] <= 0x120 && done_ == 0 && ending_ != 5) {
            DqvSaveInfo* info = unkfunc_dqv_02043afc();
            data_020a10f8.setExtraLinkTown(unkfunc_dqv_02043afc()->unk08_, &info->unk0c_, 0);
            done_ = 1;
        }
        counter_++;
        break;
    case 3:
        if (counter_ > 0xc0) {
            setState(4);
            done_ = 1;
            return;
        }
        counter_++;
        break;
    case 2: {
        DqvSaveInfo* info = unkfunc_dqv_02043afc();
        data_020a10f8.setExtraLinkTown(unkfunc_dqv_02043afc()->unk08_, &info->unk0c_, 0);
        done_ = 1;
        break;
    }
    }
}

THUMB void EndingPetalPart::draw()
{
    setupOrtho2DBackground();
    if (state_ != 3 && state_ != 4) {
        for (int i = 0; i < 3; i++) {
            if (getDisplayFrame() & 1) {
                sprites_[i].setPosition2D(0, 0xbf - (counter_ - i * 0xc0) % 0x240);
                if (sprites_[i].enable_) {
                    sprites_[i].draw();
                }
            } else {
                sprites_[i].setPosition2D(0, 0x17f - (counter_ - i * 0xc0) % 0x240);
                if (sprites_[i].enable_) {
                    sprites_[i].draw();
                }
            }
        }
    } else if (getDisplayFrame() & 1) {
        sprites_[(count_ - 1) % 3].draw();
    } else {
        sprites_[(count_ - 2) % 3].setPosition2D(0, -counter_);
        sprites_[(count_ - 2) % 3].draw();
    }
    for (int i = 0; i < 3; i++) {
        if (getDisplayFrame() & 1) {
            petals_[i].draw();
            petals_[i].execute();
        }
        if (petals_[i].isEnd()) {
            petals_[i].pause(true);
        }
    }
}

THUMB void EndingPetalPart::setState(int state)
{
    state_ = state;
}

THUMB int EndingPetalPart::isEnd()
{
    if (done_ == 1) {
        return 1;
    }
    return 0;
}
