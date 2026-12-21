// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldData.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005). DQV loads the map and its textures
// from files (four maps: field, fairyA, fairyB, evil), keeps up to 128 symbols
// of 34 textures (on the main map only the textures s_fieldSymbolTexture marks),
// and draws five more sprites: the night's rulemoon, the volcano's smoke, the
// ygn01 picture, the ship and the sky castle. Each tile has its own texture
// corners (CWorldMap::getUV) and the symbols wrap around the world's edge
// (wrapPosition).
//
// What is drawn (the port's wide view):
// - setFieldCamera: an orthographic projection of the DS screen's 256x192
//   pixels from position_ (the view's top-left corner), widened by offset_ on
//   every side (0 unless FieldStage::setOffset changes it).
// - drawBlock: the tiles from baseBlock_ - 4 to baseBlock_ + 20 across and
//   baseBlock_ - 4 to baseBlock_ + 16 down (25 x 21 tiles of 16 pixels:
//   64 pixels left of and above the view to 144 right of and 80 below it).
// - drawSymbol: a symbol is drawn only when its left edge is within
//   [view left - 64 - offset_, view left + 256 + offset_) and its top edge
//   within [view top - 64 - offset_, view top + 192 + offset_): the DS
//   screen's size, which is why symbols vanish at the sides of a wider view.
#pragma ipa file
#include "ov001/fld/FieldData.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "nitro/g3.hpp"

// the symbol textures the main map (map 0) loads; the others load them all
// (35 entries: one more than there are textures)
static int s_fieldSymbolTexture[35] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0,
    1, 0, 1,
};
static unsigned char s_symbolBuffer[0x9370];
static unsigned char s_mapBuffer[0x29078];
// the cameras' up and target vectors (named here: their order in .rodata
// comes out as DQV's from these definitions, see docs/DECOMP.md)
static const VecFx32 s_playerCameraUp = { 0, FX32_ONE, 0 };
static const VecFx32 s_fieldCameraUp = { 0, FX32_ONE, 0 };
static const VecFx32 s_fieldCameraTarget = { 0, 0, -FX32_ONE };
static const VecFx32 s_playerCameraTarget = { 0, 0, -FX32_ONE };

THUMB fld::FieldData::FieldData()
{
}

THUMB fld::FieldData::~FieldData()
{
}

THUMB void fld::FieldData::setup(int map, int ch)
{
    frame_ = 0;
    setupBlock(map);
    setupSymbol(map);
    setKanban();
    pattern8Frame_ = 0;
    pattern24Frame_ = 0;
    position_.vx.value = 0;
    position_.vy.value = 0;
    if (ch != 0 && ch <= getChangeNum()) {
        m_cell_map.worldChange(ch - 1);
    }
    offset_ = 0;
    searchLeft_ = -14;
    searchRight_ = 14;
    searchTop_ = -12;
    searchBottom_ = 6;
    kazanOfsX_ = 16;
    kazanOfsY_ = 5;
}

THUMB void fld::FieldData::setupBlock(int map)
{
    char path8[0x80];
    char path24[0x80];
    dataObject_.setup(s_mapBuffer);
    switch (map) {
    case 0:
        dataObject_.read("data/field/bin/field.bin", 1);
        blockTextureData_.setup("data/field/field.tex", 1, 0);
        break;
    case 1:
        dataObject_.read("data/field/bin/fairyA.bin", 1);
        blockTextureData_.setup("data/field/fairyA.tex", 1, 0);
        break;
    case 2:
        dataObject_.read("data/field/bin/fairyB.bin", 1);
        blockTextureData_.setup("data/field/fairyB.tex", 1, 0);
        break;
    case 3:
        dataObject_.read("data/field/bin/evil.bin", 1);
        blockTextureData_.setup("data/field/evil.tex", 1, 0);
        break;
    }
    m_cell_map.setup(dataObject_.getAddr());
    m_world_symbol.setup_symbol(m_cell_map.m_symbol_chunk);
    void* texture = blockTextureData_.getAddr();
    ((TextureObject*)texture)->setupVram(1);
    dss::memcpy(&blockTexture_, texture, sizeof(TextureObject));
    pBlockTexture_ = &blockTexture_;
    dss::memcpy(blockPaletteOrg_, (void*)pBlockTexture_->getPlttData(), pBlockTexture_->getPlttSize());
    if (map != 2) {
        blockTextureData_.cleanup();
    }
    switch (map) {
    case 0:
        dss::sprintf_s(path8, sizeof(path8), "data/field/texture/field8.pack", 1);
        dss::sprintf_s(path24, sizeof(path24), "data/field/texture/field24.pack", 1);
        break;
    case 1:
        dss::sprintf_s(path8, sizeof(path8), "data/field/texture/fairyA8.pack", 1);
        dss::sprintf_s(path24, sizeof(path24), "data/field/texture/fairyA24.pack", 1);
        break;
    case 2:
        dss::sprintf_s(path8, sizeof(path8), "data/field/texture/fairyB8.pack", 1);
        dss::sprintf_s(path24, sizeof(path24), "data/field/texture/fairyB24.pack", 1);
        break;
    case 3:
        dss::sprintf_s(path8, sizeof(path8), "data/field/texture/evil8.pack", 1);
        dss::sprintf_s(path24, sizeof(path24), "data/field/texture/evil24.pack", 1);
        break;
    }
    pattern8Data_.setup(path8, 0, 0);
    pattern24Data_.setup(path24, 0, 0);
    pattern8TexBlock_ = g_VramTransfer.allocTexVram(getArchiveFileSize(pattern8Data_.getAddr(), 0));
    pattern24TexBlock_ = g_VramTransfer.allocTexVram(getArchiveFileSize(pattern24Data_.getAddr(), 0));
    nextAnimation8();
    nextAnimation24();
}

THUMB void fld::FieldData::setupSymbol(int map)
{
    char path[0x80];
    symbolData_.setup(s_symbolBuffer);
    dss::sprintf_s(path, sizeof(path), "data/field/symbol/symbol.pack", 1);
    symbolData_.read(path, 0);
    for (int i = 0; i < SYMBOL_TEXTURE_NUM; i++) {
        if (map == 0 && s_fieldSymbolTexture[i] == 0) {
            symbolTexture_[i] = NULL;
        } else {
            symbolTexture_[i] = (TextureObject*)getArchiveFile(symbolData_.getAddr(), i);
            symbolTexture_[i]->setupVram(1);
        }
    }
    for (int i = 0; i < SYMBOL_NUM_MAX; i++) {
        if (i < m_world_symbol.m_symbol_num) {
            WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
            m_symbol[i].texture_ = symbolTexture_[data->id];
            m_symbol[i].setSize(data->w, data->h);
            m_symbol[i].setUV(0, 0, data->w, data->h);
            m_symbol[i].screens_ = 1;
            m_symbol[i].depth_ = 1;
            if (symbolTexture_[data->id] == NULL) {
                m_symbol[i].setAlpha(0);
            }
        } else {
            m_symbol[i].setPosition2D(0x100, 0xc0);
            m_symbol[i].setSize(8, 8);
            m_symbol[i].setUV(0, 0, 8, 8);
            m_symbol[i].screens_ = 1;
            m_symbol[i].texture_ = symbolTexture_[0];
            m_symbol[i].depth_ = 1;
        }
    }
    if (map == 0) {
        rulemoon_.loadFile("data/field/symbol/rulemoon.tex", 1);
        rulemoon_.setMainScreen();
        rulemoon_.setDepth(2);
        rulemoon_.setPolygonID(0x29);
        fune_.loadFile("data/field/symbol/fune.tex", 1);
        fune_.setMainScreen();
        fune_.setDepth(1);
        kazan_.loadFile("data/field/symbol/kazankm1.tex", 1);
        kazan_.setMainScreen();
        kazan_.setDepth(1);
        ygn_.loadFile("data/field/symbol/ygn01.tex", 1);
        ygn_.setMainScreen();
        ygn_.setDepth(1);
        tenkujo_.loadFile("data/chr/tenkujo.tex", 1);
        tenkujo_.setMainScreen();
        tenkujo_.setDepth(1);
        for (int i = 0; i < KAZAN_SMOKE_NUM; i++) {
            kazanFrame_[i] = i * 8;
        }
        for (int i = 0; i < SYMBOL_NUM_MAX; i++) {
            if (m_world_symbol.m_symbol_data[i].uid == 0x66) {
                m_symbol[i].setAlpha(16);
            }
        }
    }
}

THUMB void fld::FieldData::unkfunc_dqv_0212e7ac()
{
    ((TextureObject*)blockTextureData_.getAddr())->transferToVram(0);
    nextAnimation8();
    nextAnimation24();
    for (int i = 0; i < SYMBOL_TEXTURE_NUM; i++) {
        if (symbolTexture_[i] != NULL) {
            symbolTexture_[i]->transferToVram(0);
        }
    }
}

THUMB void fld::FieldData::cleanup(int map)
{
    g_VramTransfer.freeTexVram(pattern8TexBlock_);
    g_VramTransfer.freeTexVram(pattern24TexBlock_);
    pattern8Data_.cleanup();
    pattern24Data_.cleanup();
    for (int i = 0; i < SYMBOL_TEXTURE_NUM; i++) {
        if (map != 0 || s_fieldSymbolTexture[i] != 0) {
            symbolTexture_[i]->freeVram();
        }
    }
    symbolData_.cleanup();
    blockTexture_.freeVram();
    if (map == 2) {
        blockTextureData_.cleanup();
    }
    dataObject_.cleanup();
    if (rulemoon_.isLoaded()) {
        rulemoon_.unload();
    }
    if (kazan_.isLoaded()) {
        kazan_.unload();
    }
    if (ygn_.isLoaded()) {
        ygn_.unload();
    }
    if (fune_.isLoaded()) {
        fune_.unload();
    }
    if (tenkujo_.isLoaded()) {
        tenkujo_.unload();
    }
}

THUMB void fld::FieldData::setPlayerCamera()
{
    G3_Viewport(0, 0, 255, 191);
    int x = position_.vx.value / FX32_ONE;
    int y = position_.vy.value / FX32_ONE;
    G3i_OrthoW_(y << 12, (y << 12) + (192 << 12), x << 12, (x << 12) + (256 << 12), -(1024 << 12), 1024 << 12, 1024 << 12, 1, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
    VecFx32 camPos = { 0, 0, 0 };
    VecFx32 camUp = s_playerCameraUp;
    VecFx32 target = s_playerCameraTarget;
    G3i_LookAt_(&camPos, &camUp, &target, 1, NULL);
    G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
    G3_MaterialColorSpecEmi(0x4210, 0, 0);
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
}

THUMB void fld::FieldData::setFieldCamera()
{
    G3_Viewport(0, 0, 255, 191);
    int offset = offset_;
    int left = -offset;
    int top = -offset;
    int right = offset + 256;
    int bottom = offset + 192;
    int x = position_.vx.value / FX32_ONE;
    int y = position_.vy.value / FX32_ONE;
    G3i_OrthoW_((y + top) << 12, (y + bottom) << 12, (x + left) << 12, (x + right) << 12, -(1024 << 12), 1024 << 12, 1024 << 12, 1, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
    VecFx32 camPos = { 0, 0, 0 };
    VecFx32 camUp = s_fieldCameraUp;
    VecFx32 target = s_fieldCameraTarget;
    G3i_LookAt_(&camPos, &camUp, &target, 1, NULL);
    G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
    G3_MaterialColorSpecEmi(0x4210, 0, 0);
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
}

// the ground: 25 x 21 tiles from 4 tiles left of and above the view's corner
THUMB void fld::FieldData::drawBlock()
{
    unsigned short Edgex = m_cell_map.m_size[2] * m_cell_map.m_size[0];
    unsigned short Edgey = m_cell_map.m_size[3] * m_cell_map.m_size[1];
    int x;
    int y;
    int nx;
    int px;
    int address;
    CNK_UV* uv;
    CNK_TEX* data;
    int ny;
    int num;
    unsigned short no;
    G3_PushMtx();
    pBlockTexture_->setTexImageParam();
    pBlockTexture_->setTexPlttBase();
    x = baseBlock_.vx - 4;
    y = baseBlock_.vy - 4;
    address = 0;
    do {
        do {
            px = x << 4;
            nx = x;
            ny = y;
            if (x >= Edgex) {
                nx = x - Edgex;
            } else if (x < 0) {
                nx = x + Edgex;
            }
            if (y >= Edgey) {
                ny -= Edgey;
            } else if (y < 0) {
                ny += Edgey;
            }
            num = m_cell_map.getWorldNo(nx, ny);
            data = &m_cell_map.m_tex[num];
            uv = m_cell_map.getUV(nx, ny);
            if (data->aflag == 0) {
                address = pBlockTexture_->getTexAddr();
                no = data->no;
            } else {
                if (data->aflag == 8) {
                    address = g_VramTransfer.getTexVramAddr(pattern8TexBlock_);
                } else if (data->aflag == 24) {
                    address = g_VramTransfer.getTexVramAddr(pattern24TexBlock_);
                }
                no = data->ano;
            }
            G3_TexImageParam((GXTexFmt)pBlockTexture_->texFormat_, GX_TEXGEN_TEXCOORD, (GXTexSizeS)pBlockTexture_->sizeS_, (GXTexSizeT)pBlockTexture_->sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, address);
            G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
            draw2DField(px, y << 4, (no & 0xf) * 16, (no / 16) * 16, uv);
            x++;
        } while (x - baseBlock_.vx <= 20);
        y++;
        x = baseBlock_.vx - 4;
    } while (y - baseBlock_.vy <= 16);
    G3_PopMtx(1);
}

THUMB void fld::FieldData::draw2DField(int x, int y, int u, int v, CNK_UV* uv)
{
    G3_Identity();
    G3_Translate(ofsBlock_.vx.value + ((short)x << 12), ofsBlock_.vy.value + ((short)y << 12), -(1024 << 12));
    G3_Scale(16 << 12, 16 << 12, FX32_ONE);
    G3_Begin(1);
    G3_TexCoord((u + uv->u0) << 12, (v + uv->v0) << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord((u + uv->u1) << 12, (v + uv->v1) << 12);
    G3_Vtx(0, 0x1000, 0);
    G3_TexCoord((u + uv->u2) << 12, (v + uv->v2) << 12);
    G3_Vtx(0x1000, 0x1000, 0);
    G3_TexCoord((u + uv->u3) << 12, (v + uv->v3) << 12);
    G3_Vtx(0x1000, 0, 0);
    G3_End();
}

THUMB void fld::FieldData::drawRulemoon()
{
    if (rulemoon_.isLoaded() && data_020d4478.getTimeZone() == 4 && !data_020d432c.check(0xc7) && data_020d432c.check(0xc6)) {
        rulemoon_.draw();
    }
}

THUMB void fld::FieldData::setRulemoon(dss::Fix32 x, dss::Fix32 y)
{
    if (rulemoon_.isLoaded() && data_020d4478.getTimeZone() == 4 && !data_020d432c.check(0xc7) && data_020d432c.check(0xc6)) {
        if (pause_ == 0) {
            unsigned int frame = frame_;
            unsigned char alpha;
            if (frame % 248 < 124) {
                alpha = frame % 124 / 4;
            } else {
                alpha = 31 - frame % 124 / 4;
            }
            rulemoon_.setAlpha(alpha);
            rulemoon_.setPosition(x, y);
        }
    }
}

THUMB void fld::FieldData::drawKazan(dss::Fix32 x, dss::Fix32 y)
{
    if (kazan_.isLoaded() && pause_ == 0) {
        int i;
        int shake2;
        int shake = dssrand::rand(1);
        if (((frame_ + 1) & 3) == 0) {
            for (int i = 0; i < KAZAN_SMOKE_NUM; i++) {
                kazanFrame_[i] += 2;
                kazanFrame_[i] %= 24;
            }
        }
        int* frame = kazanFrame_;
        for (i = 0; i < KAZAN_SMOKE_NUM; i++) {
            int rest = 24 - *frame;
            int grow = *frame * 20 / 24;
            kazan_.setDepth(rest * 4 / 24);
            shake2 = shake * 2;
            int size = shake2;
            size += grow;
            size += 12;
            kazan_.setSize(size, size);
            kazan_.setPosition(x.value / FX32_ONE + kazanOfsX_ - (shake2 + grow + 12) / 2 - shake,
                               y.value / FX32_ONE + kazanOfsY_ - *frame - shake);
            kazan_.setAlpha((unsigned char)(rest * 31 / 24));
            kazan_.setPolygonID(i + 0x28);
            kazan_.draw();
            frame++;
        }
    }
}

THUMB void fld::FieldData::drawYgn(dss::Fix32 x, dss::Fix32 y)
{
    ygn_.setPosition(x + 0xc000, y + 0x2000);
    ygn_.draw();
}

THUMB void fld::FieldData::drawFune(dss::Fix32 x, dss::Fix32 y)
{
    if (fune_.isLoaded()) {
        fune_.setPosition(x, y);
        fune_.draw();
    }
}

THUMB void fld::FieldData::drawTenkujo()
{
    if (!data_020d4718.unkfunc_dqv_0203268c(3) && tenkujo_.isLoaded()) {
        tenkujo_.setPosition(0xdca, 0x706);
        tenkujo_.setAlpha(16);
        tenkujo_.draw();
    }
}

// the symbols: culled to the DS screen's 256x192 (widened by offset_), with a
// 64-pixel margin left and above for their width
THUMB void fld::FieldData::drawSymbol()
{
    drawTenkujo();
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        int x = data->x - data->w / 2;
        int y = data->y - data->h;
        wrapPosition(&x, &y);
        int margin = offset_ + 0x40;
        if (x >= position_.vx.value / FX32_ONE - margin && x < offset_ + (position_.vx.value / FX32_ONE + 0x100)) {
            if (y >= position_.vy.value / FX32_ONE - margin && y < offset_ + (position_.vy.value / FX32_ONE + 0xc0)) {
                dss::Fix32 fx;
                dss::Fix32 fy;
                fx.value = ofsBlock_.vx.value + (x << 12);
                fy.value = ofsBlock_.vy.value + (y << 12);
                if (data->uid == 0x62) {
                    setRulemoon(fx, fy);
                    continue;
                }
                if (data->uid == 0x68) {
                    drawKazan(fx, fy);
                }
                if (data->uid == 0x3d) {
                    drawYgn(fx, fy);
                }
                if (data->uid == 0x67) {
                    drawFune(fx, fy);
                }
                if (data->uid == 0x1e) {
                    if (!data_020d432c.check(0xde)) {
                        fx.value -= 5 << 12;
                        m_symbol[i].setPosition2D(fx, fy);
                        m_symbol[i].setSize(data->w * 3 / 2 + 1, data->h);
                        m_symbol[i].draw();
                    }
                } else if (data->uid == 0x1f) {
                    if (data_020d432c.check(0xde)) {
                        fx.value -= 5 << 12;
                        m_symbol[i].setPosition2D(fx, fy);
                        m_symbol[i].setSize(data->w * 3 / 2 + 1, data->h);
                        m_symbol[i].draw();
                    }
                } else {
                    m_symbol[i].setPosition2D(fx, fy);
                    m_symbol[i].draw();
                }
            }
        }
    }
}

THUMB void fld::FieldData::nextAnimation8()
{
    void* data = getArchiveFile(pattern8Data_.getAddr(), pattern8Frame_);
    if (data != NULL) {
        g_VramTransfer.transferToVram(0, data, g_VramTransfer.getTexVramAddr(pattern8TexBlock_), g_VramTransfer.getTexVramSize(pattern8TexBlock_), 0);
    }
    pattern8Frame_++;
    if (pattern8Frame_ >= ANIM_PATTERN8) {
        pattern8Frame_ = 0;
    }
}

THUMB void fld::FieldData::nextAnimation24()
{
    void* data = getArchiveFile(pattern24Data_.getAddr(), pattern24Frame_);
    if (data != NULL) {
        g_VramTransfer.transferToVram(0, data, g_VramTransfer.getTexVramAddr(pattern24TexBlock_), g_VramTransfer.getTexVramSize(pattern24TexBlock_), 0);
    }
    pattern24Frame_++;
    if (pattern24Frame_ >= ANIM_PATTERN24) {
        pattern24Frame_ = 0;
    }
}

// every other frame (the world map shows on the lower screen's frames)
THUMB void fld::FieldData::draw()
{
    if (getDisplayFrame() & 1) {
        setFieldCamera();
        drawSymbol();
        drawBlock();
        if (pause_ == 0) {
            if ((frame_ & 0xf) == 0) {
                nextAnimation8();
            }
            if (((frame_ + 1) & 0xf) == 0) {
                nextAnimation24();
            }
            frame_++;
        }
    }
}

THUMB void fld::FieldData::setPosition(dss::Fix32Vector3& pos)
{
    position_ = pos;
    baseBlock_.vx = position_.vx.value / 16 / FX32_ONE;
    baseBlock_.vy = position_.vy.value / 16 / FX32_ONE;
    ofsBlock_.vx.value = position_.vx.value % FX32_ONE;
    ofsBlock_.vy.value = position_.vy.value % FX32_ONE;
}

THUMB bool fld::FieldData::isEnable(int bx, int by)
{
    int attr = m_cell_map.getAttr(bx, by);
    if (attr == 8) {
        return false;
    }
    if (attr == 6) {
        return false;
    }
    if (attr == 9) {
        return false;
    }
    if (attr == 11) {
        return false;
    }
    if (attr == 13) {
        return false;
    }
    if (attr == 12) {
        return false;
    }
    if (attr == 7) {
        unsigned int num = m_cell_map.getWorldNo(bx, by);
        CNK_TEX* data = &m_cell_map.m_tex[num];
        if (data->aflag != 0) {
            num = data->ano;
        }
        switch (data_0209d6cc.getFieldType()) {
        case 3:
            return num < 0x24;
        case 1:
        case 2:
            return num < 0x23;
        }
        if (num < 3) {
            return false;
        }
        return num < 0x19;
    }
    for (int i = 0; i < kanbanCount_; i++) {
        if (bx == kanbanPos_[i].vx / 16 && by == (kanbanPos_[i].vy - 16) / 16) {
            return false;
        }
    }
    return true;
}

THUMB int fld::FieldData::getAttr(int bx, int by)
{
    int attr = m_cell_map.getAttr(bx, by);
    if (attr == 7) {
        unsigned int num = m_cell_map.getWorldNo(bx, by);
        CNK_TEX* data = &m_cell_map.m_tex[num];
        if (data->aflag != 0) {
            num = data->ano;
        }
        switch (data_0209d6cc.getFieldType()) {
        case 3:
            return (num < 0x24) ? 7 : 6;
        case 1:
        case 2:
            return (num < 0x23) ? 7 : 6;
        }
        if (num < 3) {
            return 9;
        }
        return (num < 0x19) ? 7 : 6;
    }
    return attr;
}

THUMB dss::Fix32Vector3 fld::FieldData::getSymbolPosition(int index)
{
    dss::Fix32Vector3 pos;
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        if (data->uid == (index & 0xfff)) {
            pos.vx.value = data->x << 12;
            pos.vy.value = data->y << 12;
            pos.vz.value = 0;
            return pos;
        }
    }
    return pos;
}

THUMB int fld::FieldData::unkfunc_dqv_0212f56c(dss::Fix32Vector3& pos, int marginX, int marginY)
{
    int px = pos.vx.value / FX32_ONE;
    int py = pos.vy.value / FX32_ONE;
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        int dx = px - data->x;
        if (dx >= searchLeft_ - marginX && dx <= searchRight_ + marginX) {
            int dy = py - data->y;
            if (dy >= searchTop_ - marginY && dy <= searchBottom_ + marginY) {
                if (data_020a10f8.checkEraseSymbolNo(data->uid) == 0) {
                    return data->uid;
                }
            }
        }
    }
    return -1;
}

THUMB int fld::FieldData::unkfunc_dqv_0212f628(dss::Fix32Vector3& pos, int id)
{
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        if (data->id == id) {
            int dx = pos.vx.value / FX32_ONE - data->x;
            if (dx >= searchLeft_ && dx <= searchRight_) {
                int dy = pos.vy.value / FX32_ONE - data->y;
                if (dy >= searchTop_ && dy <= searchBottom_) {
                    if (data_020a10f8.checkEraseSymbolNo(data->uid) == 0) {
                        return data->uid;
                    }
                }
            }
        }
    }
    return -1;
}

THUMB bool fld::FieldData::unkfunc_dqv_0212f6d8(int uid, dss::Fix32Vector3& pos)
{
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        if (data->uid == uid) {
            int dx = pos.vx.value / FX32_ONE - data->x;
            if (dx >= searchLeft_ && dx <= searchRight_) {
                int dy = pos.vy.value / FX32_ONE - data->y;
                if (dy >= searchTop_ && dy <= searchBottom_) {
                    if (data_020a10f8.checkEraseSymbolNo(data->uid) == 0) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

THUMB int fld::FieldData::getSearchSymbolAttach(dss::Fix32Vector3& pos, int* id)
{
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        int dx = pos.vx.value / FX32_ONE - data->x;
        if (dx >= searchLeft_ && dx <= searchRight_) {
            int dy = pos.vy.value / FX32_ONE - data->y;
            if (dy >= searchTop_ && dy <= searchBottom_) {
                if (data_020a10f8.checkEraseSymbolNo(data->uid) == 0) {
                    if (id != NULL) {
                        *id = data->id;
                    }
                    return data->uid;
                }
            }
        }
    }
    return -1;
}

THUMB bool fld::FieldData::unkfunc_dqv_0212f828(int bx, int by)
{
    for (int i = 0; i < m_world_symbol.m_symbol_num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        if (data->id == 0x21 && data->x / 16 == bx && (data->y - data->h) / 16 == by) {
            if (data_020a10f8.checkEraseSymbolNo(data->uid) == 0) {
                return true;
            }
        }
    }
    return false;
}

THUMB void fld::FieldData::setPaletteRate(int map, dss::Fix32Vector3& rate)
{
    dss::memcpy(blockPalette_, blockPaletteOrg_, pBlockTexture_->getPlttSize());
    setPaletteRgbRate(3, rate);
    applyPaletteRgbRate(blockPalette_, pBlockTexture_->getPlttSize(), rate);
    g_VramTransfer.transferToVram(1, blockPalette_, pBlockTexture_->getPlttAddr(), pBlockTexture_->getPlttSize(), 0);
    for (int i = 0; i < SYMBOL_TEXTURE_NUM; i++) {
        if (map != 0 || s_fieldSymbolTexture[i] != 0) {
            MI_CpuCopyU8((void*)symbolTexture_[i]->getPlttData(), symbolPalette_[i], symbolTexture_[i]->getPlttSize());
            setPaletteRgbRate(3, rate);
            applyPaletteRgbRate(symbolPalette_[i], symbolTexture_[i]->getPlttSize(), rate);
            g_VramTransfer.transferToVram(1, symbolPalette_[i], symbolTexture_[i]->getPlttAddr(), symbolTexture_[i]->getPlttSize(), 0);
        }
    }
}

THUMB int fld::FieldData::getChangeNum()
{
    return m_cell_map.m_change_num;
}

// a symbol near the world's edge is drawn on the side the view is on (the
// world is 0x1000 pixels each way)
THUMB void fld::FieldData::wrapPosition(int* x, int* y)
{
    dss::Fix32Vector3 fieldPos(position_);
    int offset = offset_ + 0x20;
    int px = *x;
    int py = *y;
    if (px < offset + 0x100) {
        if (fieldPos.vx.value / FX32_ONE > 0xf00 - offset) {
            px += 0x1000;
        }
    }
    if (px > 0xf00 - offset) {
        if (fieldPos.vx.value / FX32_ONE < offset + 0x100) {
            px -= 0x1000;
        }
    }
    if (py < offset + 0xc0) {
        if (fieldPos.vy.value / FX32_ONE > 0xf40 - offset) {
            py += 0x1000;
        }
    }
    if (py > 0xf40 - offset) {
        if (fieldPos.vy.value / FX32_ONE < offset + 0xc0) {
            py -= 0x1000;
        }
    }
    *x = px;
    *y = py;
}

THUMB void fld::FieldData::setKanban()
{
    kanbanCount_ = 0;
    int num = m_world_symbol.m_symbol_num;
    for (int i = 0; i < num; i++) {
        WorldSymbolData* data = &m_world_symbol.m_symbol_data[i];
        if (data->id == 9) {
            kanbanPos_[kanbanCount_].vx = data->x;
            kanbanPos_[kanbanCount_].vy = data->y;
            kanbanId_[kanbanCount_] = data->uid;
            kanbanCount_++;
        }
    }
}

THUMB int fld::FieldData::searchKanban(int x, int y, dss::Vector2<dss::Fix32>* pos)
{
    x = x / FX32_ONE / 16;
    y = y / FX32_ONE / 16;
    for (int i = 0; i < kanbanCount_; i++) {
        if (x == kanbanPos_[i].vx / 16 && y == (kanbanPos_[i].vy - 16) / 16) {
            if (pos != NULL) {
                pos->vx = (kanbanPos_[i].vx << 12) + 0x8000;
                pos->vy = ((kanbanPos_[i].vy - 16) << 12) + 0x8000;
            }
            return kanbanId_[i];
        }
    }
    return -1;
}

THUMB void fld::FieldData::setDispSymbol(int id, int disp)
{
    for (int i = 0; i < SYMBOL_NUM_MAX; i++) {
        int uid = m_world_symbol.m_symbol_data[i].uid;
        if (uid == id) {
            m_symbol[i].enable_ = disp;
        }
    }
}

#include "main/dss/DssVectorDefault.hpp"
