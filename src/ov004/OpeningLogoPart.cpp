// Dragon Quest V: the opening's logo (overlay 4); DQV's own
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/status/GameStatus.hpp"
#include "main/dss/Display.hpp"

#ifdef DQ5_MOD
#include "nitro/g3.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"
#include "ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.hpp"

// The adventure log menu opens over the title (A or Start on it), the logo
// scene and its music going on (GameStartPart's menu without its part: no
// display change, fade or music of its own); B on it goes back to the title
#define STATE_MENU 6
#define STATE_MENU_DONE 7
static int s_menuOverlay;

// The logo 35% bigger, around the middle of its animation's screen, and
// that middle moved 128 pixels up: from the lower DS screen's centre to the
// centre of the whole picture (ModScreenDSSA's y -256..192)
#define LOGO_SCALE 0x1599      // 1.35
#define LOGO_SCALE_INV 0xbda   // 1 / 1.35
#define LOGO_RAISE 128

// "Recompiled" under the subtitle: a pixel font of its own (5 wide, 7 tall,
// 2 more rows for the p's descender), 2 units a pixel in the logo's space,
// a light-to-gold gradient and a dark shadow one pixel down and right; it
// fades in once the logo has landed (s_recompiledAlpha, 0-31)
struct ModGlyph {
    unsigned char rows[9];  // bit 4: leftmost column
    unsigned char left, width;
};
// (not const: the unit has no .rodata section in the overlay's layout)
static ModGlyph s_recompiledFont[10] = {
    {{0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11, 0x00, 0x00}, 0, 5},  // R
    {{0x00, 0x00, 0x0e, 0x11, 0x1f, 0x10, 0x0e, 0x00, 0x00}, 0, 5},  // e
    {{0x00, 0x00, 0x0e, 0x10, 0x10, 0x11, 0x0e, 0x00, 0x00}, 0, 5},  // c
    {{0x00, 0x00, 0x0e, 0x11, 0x11, 0x11, 0x0e, 0x00, 0x00}, 0, 5},  // o
    {{0x00, 0x00, 0x1a, 0x15, 0x15, 0x15, 0x15, 0x00, 0x00}, 0, 5},  // m
    {{0x00, 0x00, 0x1e, 0x11, 0x11, 0x11, 0x1e, 0x10, 0x10}, 0, 5},  // p
    {{0x04, 0x00, 0x0c, 0x04, 0x04, 0x04, 0x0e, 0x00, 0x00}, 1, 3},  // i
    {{0x0c, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0e, 0x00, 0x00}, 1, 3},  // l
    {{0x00, 0x00, 0x0e, 0x11, 0x1f, 0x10, 0x0e, 0x00, 0x00}, 0, 5},  // e
    {{0x01, 0x01, 0x0f, 0x11, 0x11, 0x11, 0x0f, 0x00, 0x00}, 0, 5},  // d
};
#define RECOMPILED_W 56
#define RECOMPILED_H 10
#define RECOMPILED_Y 58        // logo space, below the subtitle and the rings
static int s_recompiledAlpha;

// One run of pixels in row y, x0 to x1 (exclusive)
static void modQuad(int x0, int x1, int y, unsigned short color)
{
    G3_Color(color);
    G3_Vtx(x0 * 64, y * 64, 0);
    G3_Vtx(x1 * 64, y * 64, 0);
    G3_Vtx(x1 * 64, (y + 1) * 64, 0);
    G3_Vtx(x0 * 64, (y + 1) * 64, 0);
}

static void modDrawRecompiled(int alpha)
{
    // the word as a bitmap: 1 text, 2 shadow
    unsigned char bm[RECOMPILED_H][RECOMPILED_W];
    for (int y = 0; y < RECOMPILED_H; y++) {
        for (int x = 0; x < RECOMPILED_W; x++) {
            bm[y][x] = 0;
        }
    }
    int width = 0;
    for (int i = 0; i < 10; i++) {
        const ModGlyph& g = s_recompiledFont[i];
        for (int y = 0; y < 9; y++) {
            for (int x = 0; x < g.width; x++) {
                if ((g.rows[y] >> (4 - g.left - x)) & 1) {
                    bm[y][width + x] = 1;
                }
            }
        }
        width += g.width + 1;
    }
    width--;
    for (int y = RECOMPILED_H - 1; y > 0; y--) {
        for (int x = RECOMPILED_W - 1; x > 0; x--) {
            if (bm[y][x] == 0 && bm[y - 1][x - 1] == 1) {
                bm[y][x] = 2;
            }
        }
    }
    G3_PushMtx();
    G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_USE, 0);
    G3_PolygonAttr(0, 0, 0xc0, 1, alpha, 0);
    G3_Translate(-width * FX32_ONE, RECOMPILED_Y * FX32_ONE, 0);
    // a vertex unit: 64 pixels of the font (128 units of the logo's space)
    G3_Scale(128 * FX32_ONE, 128 * FX32_ONE, FX32_ONE);
    G3_Begin(1);
    for (int y = 0; y < RECOMPILED_H; y++) {
        int r = 31 - y * 5 / 8, g = 31 - y * 13 / 8, b = 26 - y * 19 / 8;
        unsigned short light = (unsigned short)(r | (g << 5) | (b << 10));
        for (int x = 0; x < RECOMPILED_W;) {
            int v = bm[y][x];
            if (v == 0) {
                x++;
                continue;
            }
            int x1 = x + 1;
            while (x1 < RECOMPILED_W && bm[y][x1] == v) {
                x1++;
            }
            modQuad(x, x1, y, v == 1 ? light : (unsigned short)(2 | (2 << 5) | (8 << 10)));
            x = x1;
        }
    }
    G3_End();
    G3_PopMtx(1);
    G3_Color(0x7fff);
}

THUMB void ModLogoDSSA::setupRoot()
{
    DSSAScreenObject::setupRoot();
    G3_Translate(0, -LOGO_RAISE * FX32_ONE, 0);
    G3_Scale(LOGO_SCALE, LOGO_SCALE, FX32_ONE);
    if (s_recompiledAlpha > 0) {
        modDrawRecompiled(s_recompiledAlpha);
    }
}

// The copyright lines (the texture's last rows) where the DS had them
THUMB void ModLogoDSSA::drawParts(DSSAParts* parts)
{
    BasicInfo& info = dssaData_.basicInfo_[parts->partsIndex_];
    if (info.area_[0] >= 232 && info.area_[2] >= 255) {
        G3_Scale(LOGO_SCALE_INV, LOGO_SCALE_INV, FX32_ONE);
        G3_Translate(0, LOGO_RAISE * FX32_ONE, 0);
    }
    DSSAObject::drawParts(parts);
}
#endif

THUMB OpeningLogoPart::OpeningLogoPart()
{
}

THUMB OpeningLogoPart::~OpeningLogoPart()
{
}

THUMB OpeningLogoPart* OpeningLogoPart::getSingleton()
{
    static OpeningLogoPart s_instance;
    return &s_instance;
}

THUMB void OpeningLogoPart::initialize()
{
    dss::Fix32 scale;
    scale.value = 0x320;
    DSSAObject::setDefaultScale(scale);
    DSSAObject::setPriority(1);
    if (unkfunc_dqv_020464e8() == 1) {
        char path[128];
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/logo.tex.lz");
        textureData_.setup(path, 0, 1);
        texture_ = (TextureObject*)textureData_.getAddr();
        texture_->setupVram(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/logo1.dssa");
        logoData_.setup(path, 0, 0);
        logo_.setup(logoData_.getAddr());
        logo_.setTexture(texture_);
        logo_.pause(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/logo3.dssa");
        logo3Data_.setup(path, 0, 0);
        logo3_.setup(logo3Data_.getAddr());
        logo3_.setTexture(texture_);
        logo3_.pause(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/jp/logo4.dssa");
        logo4Data_.setup(path, 0, 0);
        logo4_.setup(logo4Data_.getAddr());
        logo4_.setTexture(texture_);
        logo4_.pause(1);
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
        // America: German and Italian have no logo of their own
        if (unkfunc_dqv_020464e8() == 2 && status::g_Game.language == German) {
            dss::sprintf_s(lang, sizeof(lang), "en");
        }
        if (unkfunc_dqv_020464e8() == 2 && status::g_Game.language == Italian) {
            dss::sprintf_s(lang, sizeof(lang), "en");
        }
        char path[128];
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/logo_%s_%s.tex.lz", area, lang, area, lang);
        textureData_.setup(path, 0, 1);
        texture_ = (TextureObject*)textureData_.getAddr();
        texture_->setupVram(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/logo_%s_%s1.dssa", area, lang, area, lang);
        logoData_.setup(path, 0, 0);
        logo_.setup(logoData_.getAddr());
        logo_.setTexture(texture_);
        logo_.pause(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/logo_%s_%s3.dssa", area, lang, area, lang);
        logo3Data_.setup(path, 0, 0);
        logo3_.setup(logo3Data_.getAddr());
        logo3_.setTexture(texture_);
        logo3_.pause(1);
        dss::sprintf_s(path, sizeof(path), "data/opening/%s/%s/logo_%s_%s4.dssa", area, lang, area, lang);
        logo4Data_.setup(path, 0, 0);
        logo4_.setup(logo4Data_.getAddr());
        logo4_.setTexture(texture_);
        logo4_.pause(1);
    }
    Sound::unkfunc_0205594c(0xf);
    OpeningStage::getSingleton()->stage_.m_fld.SetCameraNo(1, 0);
    OpeningStage::getSingleton()->stage_.m_fld.SetCameraNo(2, 1);
}

THUMB void OpeningLogoPart::terminate()
{
#ifdef DQ5_MOD
    if (s_menuOverlay) {
        unloadOverlay((int)&OVERLAY_19_ID);
        s_menuOverlay = 0;
    }
#endif
    Sound::unkfunc_02055998(0xf);
    texture_->freeVram();
    textureData_.cleanup();
    logo_.cleanup();
    logoData_.cleanup();
    logo3_.cleanup();
    logo3Data_.cleanup();
    logo4_.cleanup();
    logo4Data_.cleanup();
    Sound::unkfunc_02055998(0);
}

THUMB void OpeningLogoPart::execute()
{
    switch (state_) {
    case STATE_WAIT:
        if (frame_ == 30) {
            setState(STATE_LOGO);
            Sound::unkfunc_02055980(0);
            logo_.start(0);
            cmn::CommonEffectLocation::getSingleton()->start(0x26, 0);
        }
        break;
    case STATE_LOGO:
        if (dss::g_Pad.edge() && !(dss::g_Pad.edge() & 4)) {
#ifdef DQ5_MOD
            if (unkfunc_dqv_02043afc()->count_ == 0) {
                if (!s_menuOverlay) {
                    loadOverlay((int)&OVERLAY_19_ID);
                    s_menuOverlay = 1;
                }
                loadMaterielMenuOverlay(14);
                MenuAPI::openMenu(&gMaterielMenu_LOAD);
                setState(STATE_MENU);
                break;
            }
#endif
            if (unkfunc_dqv_02043afc()->count_ == 0) {
                setState(STATE_START);
            } else {
                setState(STATE_CONTINUE);
            }
            Sound::unkfunc_02055998(0xf);
        } else if (Sound::isStreamPlaying() == 0) {
            if (unkfunc_dqv_02043afc()->count_ == 0) {
                setState(STATE_TITLE);
            } else {
                setState(STATE_CONTINUE);
            }
            Sound::unkfunc_02055998(0xf);
        }
        break;
#ifdef DQ5_MOD
    case STATE_MENU:
        // (the menu starts the chosen game itself, as under GameStartPart)
        if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            gMaterielMenu_LOAD.close();
            setState(STATE_MENU_DONE);
        } else if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            gMaterielMenu_LOAD.close();
            setState(STATE_LOGO);
        } else if (Sound::isStreamPlaying() == 0) {
            Sound::unkfunc_02055980(0);  // the title's music again
        }
        break;
#endif
    case STATE_TITLE:
        data_0209d6cc.startLogo();
        setState(STATE_END);
        break;
    case STATE_START:
        data_0209d6cc.startGame();
        setState(STATE_END);
        break;
    case STATE_CONTINUE: {
        data_020d4718.unkfunc_dqv_020326dc(1);
        DqvSaveInfo* info = unkfunc_dqv_02043afc();
        data_020a10f8.setExtraLinkTown(unkfunc_dqv_02043afc()->unk08_, &info->unk0c_, 0);
        setState(STATE_END);
        break;
    }
    }
    if (logo_.isEnd() && !logo_.unkfunc_dqv_02053914()) {
        logo_.pause(1);
        logo_.setCurrentFrame(logo_.dssaData_.frame_ - 1);
        OpeningStage::getSingleton()->stage_.eventAnim(1, 0);
    }
    frame_++;
}

THUMB void OpeningLogoPart::draw()
{
#ifdef DQ5_MOD
    // one picture for both screens: drawn every frame in the lower screen's
    // place (ModScreenDSSA shows the upper one above it); the animation runs
    // on the lower screen's frames as on the DS
    dss::Fix32Vector3 pos(0, 0, 0x400);
    logo_.setPosition(pos);
    if (!logo_.isEnd()) {
        s_recompiledAlpha = 0;
    } else if (s_recompiledAlpha < 31 && (getDisplayFrame() & 1)) {
        s_recompiledAlpha++;
    }
    logo_.draw();
    if (getDisplayFrame() & 1) {
        logo_.execute();
    }
    return;
#endif
    // lower screen frames: as placed; upper screen frames: 256 pixels up
    if (getDisplayFrame() & 1) {
        dss::Fix32Vector3 pos(0, 0, 0x400);
        logo_.setPosition(pos);
        logo_.draw();
        logo_.execute();
    } else {
        dss::Fix32Vector3 pos(0, 0x100, 0x400);
        logo_.setPosition(pos);
        logo_.draw();
    }
}

THUMB void OpeningLogoPart::setState(int state)
{
    state_ = state;
    frame_ = 0;
}
