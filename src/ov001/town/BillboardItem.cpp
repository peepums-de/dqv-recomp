// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/riseup/BillboardItem.cpp, changed to DQV's
// DQV also sets the alpha (0x1F) and copies the icon's pixels as they are
// (DQIV cleared colour 0x9E).
#pragma ipa file
#include "main/dss/DssVectorDefault.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/cmn/CommonEffectData.hpp"
#include "main/menu/MenuIconDisplay.hpp"
#include "nitro/os.hpp"

static dss::Vector2<dss::Fix16> s_vertexLeftBottom(-0.48f, -0.0f);
static dss::Vector2<dss::Fix16> s_vertexRightBottom(0.48f, -0.0f);
static dss::Vector2<dss::Fix16> s_vertexRightTop(0.48f, 0.96f);
static dss::Vector2<dss::Fix16> s_vertexLeftTop(-0.48f, 0.96f);
static dss::Vector2<dss::Fix32> s_texCoordLeftTop(0, 0);
static dss::Vector2<dss::Fix32> s_texCoordRightTop(32, 0);
static dss::Vector2<dss::Fix32> s_texCoordRightBottom(32, 32);
static dss::Vector2<dss::Fix32> s_texCoordLeftBottom(0, 32);
static BillboardVertex s_vertex(s_vertexLeftBottom, s_vertexRightBottom, s_vertexRightTop, s_vertexLeftTop);
static BillboardTexCoord s_texCoord(s_texCoordLeftBottom, s_texCoordRightBottom, s_texCoordRightTop, s_texCoordLeftTop);
static const dss::Fix32 s_scale(1.0f);

THUMB BillboardItem::BillboardItem()
{
}

THUMB BillboardItem::~BillboardItem()
{
}

THUMB void BillboardItem::setup(const char* name)
{
    data_.setup(name, 0, 0);
    OS_Wait();
    unkfunc_02058680(&s_vertex, &s_texCoord, data_.getAddr());
    setScale(s_scale);
    setPolygonID(0x1f);
    setAlpha(0x1f);
}

THUMB void BillboardItem::setVertex(const BillboardVertex* vertex)
{
    Billboard::setVertex(vertex);
}

THUMB void BillboardItem::setTexCoord(const BillboardTexCoord* texCoord)
{
    Billboard::setTexCoord(texCoord);
}

THUMB void BillboardItem::setup(const char* name, int icon)
{
    // the icon: 8 x 4 tiles of 8 x 4 texels, then a 0x200-byte palette. These five
    // consts fold into the code and the link drops their .rodata, but they take part in
    // the sort that orders the file's .bss and .data (docs/DECOMP.md Part 2: the dead
    // const ints of the town command file; here five give DQV's layout)
    const int iconH = 4;
    const int iconW = 8;
    const int tileH = 4;
    const int tileW = 8;
    const int paletteSize = 0x200;
    unsigned char buf[0x400];
    data_.setup(name, 0, 0);
    OS_Wait();
    unkfunc_02058680(&s_vertex, &s_texCoord, data_.getAddr());
    texture_ = data_.getAddr();
    ((TextureObject*)texture_)->setupVram(0);
    ((TextureObject*)texture_)->allocVram();
    Billboard::setVertex(&s_vertex);
    Billboard::setTexCoord(&s_texCoord);
    setAlpha(0x1f);
    RenderObject::texture_ = texture_;
    setScale(s_scale);
    unsigned char* dst = (unsigned char*)((TextureObject*)texture_)->getTexData();
    void* src = getMenuIconData(0xf0000000, icon);
    switch (*(unsigned int*)src & 0xf0) {
    case 0x10:
        MI_UncompressLZ8(src, buf);
        break;
    case 0x20:
        MI_UncompressHuffman(src, buf);
        break;
    case 0x30:
        MI_UncompressRL8(src, buf);
        break;
    }
    for (int y = 0; y < iconH; y++) {
        for (int x = 0; x < iconW; x++) {
            for (int ty = 0; ty < tileH; ty++) {
                for (int tx = 0; tx < tileW; tx++) {
                    *dst++ = buf[y * 0x100 + ty * 0x40 + x * 8 + tx];
                }
            }
        }
    }
    void* palette = getMenuIconData(0xf0000000, 9999);
    dss::memcpy((void*)((TextureObject*)texture_)->getPlttData(), palette, paletteSize);
    ((TextureObject*)texture_)->transferToVram(1);
}

THUMB void BillboardItem::draw()
{
    Billboard::draw();
}

THUMB void BillboardItem::cleanup()
{
    removeRender();
    unkfunc_020586c4();
    data_.cleanup();
}
