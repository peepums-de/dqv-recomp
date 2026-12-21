// Dragon Quest V: from DQIV-DECOMP's src/main/dss/TextureBillboard.cpp, changed to DQV's
#include "main/dss/Billboard.hpp"
#include "main/cmn/CommonEffectData.hpp"

ARM void TextureBillboard::unkfunc_02058680(const BillboardVertex* vertex, const BillboardTexCoord* texCoord, void* texture)
{
    texture_ = texture;
    ((TextureObject*)texture)->setupVram(1);
    setVertex(vertex);
    setTexCoord(texCoord);
    RenderObject::texture_ = texture_;
}

ARM void TextureBillboard::unkfunc_020586c4()
{
    ((TextureObject*)texture_)->freeVram();
}

ARM void TextureBillboard::unkfunc_020586d4(int a)
{
    ((TextureObject*)texture_)->transferFrom((TextureObject*)(void*)a, 0);
}
