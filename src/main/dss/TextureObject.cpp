// Dragon Quest V: from DQIV-DECOMP's src/main/dss/TextureObject.cpp, changed to DQV's
#include "main/dss/TextureObject.hpp"
#include "main/dss/VramManager.hpp"
#include "nitro/g3.hpp"

ARM TextureObject::TextureObject()
{
}

ARM TextureObject::~TextureObject()
{
}

static unsigned int alignSize(unsigned int value, unsigned int align);

ARM void TextureObject::setupVram(int flag)
{
    if (flags_ & 1) {
        return;
    }
    flags_ |= 1;
    relocate();
    allocVram();
    if (flag != 0) {
        transferToVram(1);
    } else {
        transferToVram(0);
    }
}

ARM void TextureObject::relocate()
{
#ifdef DQ5_PC
    // A texture freed from VRAM and set up again (a town character's own sprite after a
    // pose, TownCharacterDraw::restorePose) comes here a second time: the game then adds
    // the base to addresses, and copies from about 0x045xxxxx. The DS reads nothing there;
    // here that memory does not exist (issue 4). Addresses already: leave them.
    if ((unsigned int)texData_ >= 0x02000000) {
        return;
    }
#endif
    texData_ = (int)((unsigned char*)this + texData_);
    plttData_ = (int)((unsigned char*)this + plttData_);
    texSize_ = alignSize(texSize_, 0x400);
    plttSize_ = alignSize(plttSize_, 0x20);
    if (type_ == 1 || type_ == 2) {
        unk_54 = (int)((unsigned char*)this + unk_54);
        subPlttData_ = (int)((unsigned char*)this + subPlttData_);
        unk_50 = alignSize(unk_50, 0x400);
        subPlttSize_ = alignSize(subPlttSize_, 0x20);
    }
}

ARM static unsigned int alignSize(unsigned int value, unsigned int align)
{
    return (value + (align - 1)) & ~(align - 1);
}

ARM void TextureObject::freeVram()
{
    if (!(flags_ & 1)) {
        return;
    }
    flags_ &= ~1;
    if (texVramKey_ != 0) {
        g_VramTransfer.freeTexVram(texVramKey_);
    }
    if (plttVramKey_ != 0) {
        g_VramTransfer.freePlttVram(plttVramKey_);
    }
    if (type_ == 1 || type_ == 2) {
        if (subPlttVramKey_ != 0) {
            g_VramTransfer.freePlttVram(subPlttVramKey_);
        }
    }
}

ARM void TextureObject::allocVram()
{
    flags_ |= 1;
    texVramKey_ = g_VramTransfer.allocTexVram(texSize_);
    plttVramKey_ = g_VramTransfer.allocPlttVram(plttSize_);
    texAddr_ = g_VramTransfer.getTexVramAddr(texVramKey_);
    plttAddr_ = g_VramTransfer.getPlttVramAddr(plttVramKey_);
    if (type_ == 1 || type_ == 2) {
        subPlttVramKey_ = g_VramTransfer.allocPlttVram(subPlttSize_);
        subPlttAddr_ = g_VramTransfer.getPlttVramAddr(subPlttVramKey_);
    }
}

ARM void TextureObject::transferToVram(int flag)
{
    g_VramTransfer.transferToVram(0, (void*)texData_, texAddr_, texSize_, flag);
    g_VramTransfer.transferToVram(1, (void*)plttData_, plttAddr_, plttSize_, flag);
    if (type_ == 1 || type_ == 2) {
        g_VramTransfer.transferToVram(1, (void*)subPlttData_, subPlttAddr_, subPlttSize_, flag);
    }
}

ARM void TextureObject::transferFrom(TextureObject* src, int flag)
{
    if (src->flags_ & 1) {
        g_VramTransfer.transferToVram(0, (void*)texData_, texAddr_, texSize_, flag);
        g_VramTransfer.transferToVram(1, (void*)plttData_, plttAddr_, plttSize_, flag);
    } else {
        g_VramTransfer.transferToVram(0, (unsigned char*)src + src->texData_, texAddr_, texSize_, flag);
        g_VramTransfer.transferToVram(1, (unsigned char*)src + src->plttData_, plttAddr_, plttSize_, flag);
    }
}

ARM int TextureObject::getTexAddr()
{
    return texAddr_;
}

ARM int TextureObject::getTexData()
{
    return texData_;
}

ARM int TextureObject::getPlttAddr()
{
    return plttAddr_;
}

ARM int TextureObject::getPlttData()
{
    return plttData_;
}

ARM int TextureObject::getPlttSize()
{
    return plttSize_;
}

ARM void TextureObject::setTexImageParam()
{
    G3_TexImageParam((GXTexFmt)texFormat_, GX_TEXGEN_TEXCOORD, (GXTexSizeS)sizeS_, (GXTexSizeT)sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, texAddr_);
}

ARM void TextureObject::setTexImageParamNoTransparent()
{
    G3_TexImageParam((GXTexFmt)texFormat_, GX_TEXGEN_TEXCOORD, (GXTexSizeS)sizeS_, (GXTexSizeT)sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_USE, texAddr_);
}

ARM void disableTexture()
{
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
    PC_GxCommand(0x040004a8, 0x60000000);
#else
    *(volatile unsigned int*)0x040004a8 = 0x60000000;
#endif
}

ARM void TextureObject::setTexPlttBase()
{
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
    PC_GxCommand(0x040004ac, (unsigned int)plttAddr_ >> (4 - (texFormat_ == 2)));
#else
    *(volatile unsigned int*)0x040004ac = (unsigned int)plttAddr_ >> (4 - (texFormat_ == 2));
#endif
}

ARM void TextureObject::setSubTexImageParam()
{
    if (type_ == 1) {
        G3_TexImageParam(GX_TEXFMT_A3I5, GX_TEXGEN_TEXCOORD, (GXTexSizeS)sizeS_, (GXTexSizeT)sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, texAddr_);
    }
    if (type_ == 2) {
        G3_TexImageParam(GX_TEXFMT_A5I3, GX_TEXGEN_TEXCOORD, (GXTexSizeS)sizeS_, (GXTexSizeT)sizeT_, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, GX_TEXPLTTCOLOR0_TRNS, texAddr_);
    }
}

ARM void TextureObject::setSubTexPlttBase()
{
    if (type_ == 1) {
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
        PC_GxCommand(0x040004ac, (unsigned int)subPlttAddr_ >> 4);
#else
        *(volatile unsigned int*)0x040004ac = (unsigned int)subPlttAddr_ >> 4;
#endif
    }
    if (type_ == 2) {
#ifdef DQ5_PC  // a geometry command (pc/include/pc_gxport.h)
        PC_GxCommand(0x040004ac, (unsigned int)subPlttAddr_ >> 4);
#else
        *(volatile unsigned int*)0x040004ac = (unsigned int)subPlttAddr_ >> 4;
#endif
    }
}

ARM int TextureObject::getWidth()
{
    int width = 0;
    if (sizeS_ == 0) {
        width = 8;
    }
    if (sizeS_ == 1) {
        width = 0x10;
    }
    if (sizeS_ == 2) {
        width = 0x20;
    }
    if (sizeS_ == 3) {
        width = 0x40;
    }
    if (sizeS_ == 4) {
        width = 0x80;
    }
    if (sizeS_ == 5) {
        width = 0x100;
    }
    if (sizeS_ == 6) {
        width = 0x200;
    }
    if (sizeS_ == 7) {
        width = 0x400;
    }
    return width;
}

ARM int TextureObject::getHeight()
{
    int height = 0;
    if (sizeT_ == 0) {
        height = 8;
    }
    if (sizeT_ == 1) {
        height = 0x10;
    }
    if (sizeT_ == 2) {
        height = 0x20;
    }
    if (sizeT_ == 3) {
        height = 0x40;
    }
    if (sizeT_ == 4) {
        height = 0x80;
    }
    if (sizeT_ == 5) {
        height = 0x100;
    }
    if (sizeT_ == 6) {
        height = 0x200;
    }
    if (sizeT_ == 7) {
        height = 0x400;
    }
    return height;
}
