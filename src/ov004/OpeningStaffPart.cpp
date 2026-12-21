// Dragon Quest V: the opening's staff credits (overlay 4); DQV's own
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/Pad.hpp"
#include "main/status/GameStatus.hpp"
#ifdef DQ5_MOD
#include "nitro/g3.hpp"
// the SDK's orthographic projection (0x020760b4; setupOrtho2D calls it)
#endif

THUMB OpeningStaffPart::OpeningStaffPart()
{
}

THUMB OpeningStaffPart::~OpeningStaffPart()
{
}

THUMB OpeningStaffPart* OpeningStaffPart::getSingleton()
{
    static OpeningStaffPart s_instance;
    return &s_instance;
}

THUMB void OpeningStaffPart::initialize()
{
    dss::Fix32 scale;
    scale.value = 0x320;
    DSSAObject::setDefaultScale(scale);
    DSSAObject::setPriority(1);
    if (unkfunc_dqv_020464e8() == 1) {
        char path[128];
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/staff.tex.lz");
        textureData_.setup(path, 0, 1);
        texture_ = (TextureObject*)textureData_.getAddr();
        texture_->setupVram(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/staff_u.dssa");
        upperData_.setup(path, 0, 0);
        upper_.setup(upperData_.getAddr());
        upper_.setTexture(texture_);
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/staff_d.dssa");
        lowerData_.setup(path, 0, 0);
        lower_.setup(lowerData_.getAddr());
        lower_.setTexture(texture_);
    } else {
        char area[3];
        char lang[3];
        if (unkfunc_dqv_020464e8() == 2) {
            dss::sprintf_s(area, sizeof(area), "na");
        }
        if (unkfunc_dqv_020464e8() == 3) {
            dss::sprintf_s(area, sizeof(area), "eu");
        }
        if (status::g_Game.language == English) {
            dss::sprintf_s(lang, sizeof(lang), "en");
        }
        if (status::g_Game.language == French) {
            dss::sprintf_s(lang, sizeof(lang), "fr");
        }
        if (status::g_Game.language == German) {
            dss::sprintf_s(lang, sizeof(lang), "de");
        }
        if (status::g_Game.language == Italian) {
            dss::sprintf_s(lang, sizeof(lang), "it");
        }
        if (status::g_Game.language == Spanish) {
            dss::sprintf_s(lang, sizeof(lang), "es");
        }
        // America: German and Italian have no credits of their own
        if (unkfunc_dqv_020464e8() == 2 && status::g_Game.language == German) {
            dss::sprintf_s(lang, sizeof(lang), "en");
        }
        if (unkfunc_dqv_020464e8() == 2 && status::g_Game.language == Italian) {
            dss::sprintf_s(lang, sizeof(lang), "en");
        }
        char path[128];
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/staff_%s_%s.tex.lz", area, lang, area, lang);
        textureData_.setup(path, 0, 1);
        texture_ = (TextureObject*)textureData_.getAddr();
        texture_->setupVram(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/staff_%s_%s_u.dssa", area, lang, area, lang);
        upperData_.setup(path, 0, 0);
        upper_.setup(upperData_.getAddr());
        upper_.setTexture(texture_);
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/staff_%s_%s_d.dssa", area, lang, area, lang);
        lowerData_.setup(path, 0, 0);
        lower_.setup(lowerData_.getAddr());
        lower_.setTexture(texture_);
    }
    Sound::unkfunc_0205594c(0xf);
}

THUMB void OpeningStaffPart::terminate()
{
    Sound::unkfunc_02055998(0xf);
    texture_->freeVram();
    textureData_.cleanup();
    upper_.cleanup();
    upperData_.cleanup();
    lower_.cleanup();
    lowerData_.cleanup();
    Sound::unkfunc_02055998(0);
}

THUMB void OpeningStaffPart::execute()
{
    switch (state_) {
    case STATE_WAIT:
        if (frame_ == 30) {
            setState(STATE_CREDITS);
        }
        break;
    case STATE_CREDITS:
        if (dss::g_Pad.edge() && !(dss::g_Pad.edge() & 4)) {
            setState(STATE_NEXT);
        } else if (upper_.unkfunc_dqv_02053914()) {
            setState(STATE_NEXT);
        }
        break;
    case STATE_NEXT:
        data_0209d6cc.startTitle();
        unkfunc_dqv_02043afc()->count_ = 0;
        setState(STATE_END);
        break;
    }
    if (upper_.isEnd() && !upper_.unkfunc_dqv_02053914()) {
        upper_.pause(1);
        upper_.setCurrentFrame(upper_.dssaData_.frame_ - 1);
        lower_.pause(1);
        lower_.setCurrentFrame(lower_.dssaData_.frame_ - 1);
    }
    frame_++;
}

THUMB void OpeningStaffPart::draw()
{
#ifdef DQ5_MOD
    // one picture: staff_u 256 pixels up (the upper screen), staff_d in place
    dss::Fix32Vector3 upperPos(0, 0x18 - 0x100, 0);
    upper_.setPosition(upperPos);
    upper_.draw();
    dss::Fix32Vector3 lowerPos(0, 0x18, 0);
    lower_.setPosition(lowerPos);
    lower_.draw();
    if (getDisplayFrame() & 1) {
        lower_.execute();
        upper_.execute();
    }
    return;
#endif
    // lower screen frames: staff_d (and staff_u runs on); upper: staff_u
    if (getDisplayFrame() & 1) {
        dss::Fix32Vector3 pos(0, 0x18, 0);
        lower_.setPosition(pos);
        lower_.draw();
        lower_.execute();
        upper_.execute();
    } else {
        dss::Fix32Vector3 pos(0, 0x18, 0);
        upper_.setPosition(pos);
        upper_.draw();
    }
}

THUMB void OpeningStaffPart::setState(int state)
{
    state_ = state;
    frame_ = 0;
}

#ifdef DQ5_MOD
// The screen space of the upper screen (y -256..-64), the gap and the lower
// screen (0..192), 448 tall, as wide as 16:9 (centred on the DS's 256)
THUMB void ModScreenDSSA::setupDraw()
{
    DSSAScreenObject::setupDraw();
    const fx32 top = -256 * FX32_ONE, bottom = 192 * FX32_ONE;
    const fx32 half = (448 * 16 / 9) * FX32_ONE / 2;
    G3i_OrthoW_(top, bottom, 128 * FX32_ONE - half, 128 * FX32_ONE + half, -1024 * FX32_ONE, 1024 * FX32_ONE, FX32_ONE,
              TRUE, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
}
#endif
