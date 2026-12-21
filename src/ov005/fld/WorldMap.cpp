// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/WorldMap.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the map file has a WUVT chunk (the
// tiles' texture corners, getUV), and getAttr gives map numbers above 0x3FF an
// attribute of their own (their high bits + 13)
#include "ov001/fld/WorldMap.hpp"
#include "nitro/os.hpp"

THUMB CWorldMap::CWorldMap()
{
}

THUMB CWorldMap::~CWorldMap()
{
}

THUMB void CWorldMap::setup(void* data)
{
    chunk* cnk = (chunk*)((header*)data + 1);

    while (cnk->id != 0) {
        switch (cnk->id) {
        case 0x4e595357: // "WSYN"
            m_size = (unsigned char*)(cnk + 1);
            break;
        case 0x41484357: // "WCHA"
            m_change_info = (CNK_CHANGE_INFO*)(cnk + 1);
            m_change_num = cnk->size / sizeof(CNK_CHANGE_INFO);
            break;
        case 0x50414d57: // "WMAP"
            m_map = (short*)(cnk + 1);
            break;
        case 0x414d4357: // "WCMA"
            m_change_map = (short*)(cnk + 1);
            break;
        case 0x58455457: // "WTEX"
            m_tex = (CNK_TEX*)(cnk + 1);
            m_tex_num = cnk->size / sizeof(CNK_TEX);
            break;
        case 0x54565557: // "WUVT"
            m_uv = (CNK_UV*)(cnk + 1);
            m_uv_map = (unsigned char*)(cnk + 1) + 16 * sizeof(CNK_UV);
            break;
        case 0x54414453: // "SDAT"
            m_symbol_chunk = cnk;
            break;
        default:
            OS_Terminate();
            break;
        }
        cnk = (chunk*)((unsigned char*)cnk + cnk->size + sizeof(chunk));
    }
}

THUMB int CWorldMap::getAttr(int x, int y)
{
    short i = m_map[y * (unsigned short)(m_size[2] * m_size[0]) + x] - 1;
    if ((i >> 10) != 0) {
        return (i >> 10) + 13;
    }
    return m_tex[i].attr;
}

THUMB int CWorldMap::getWorldNo(int x, int y)
{
    int i = m_map[y * (unsigned short)(m_size[2] * m_size[0]) + x];
    return (unsigned short)((unsigned short)(i - 1) & 0x3ff);
}

THUMB void CWorldMap::worldChange(int no)
{
    if (no < m_change_num) {
        CNK_CHANGE_INFO* info = &m_change_info[no];
        int y;
        int x;
        int offset = info->offset;
        unsigned short width = m_size[2] * m_size[0];
        for (y = info->sy; y < info->ey; y++) {
            int n = y * width;
            for (x = info->sx; x < info->ex; x++) {
                m_map[n + x] = m_change_map[offset++];
            }
        }
    } else {
        OS_Terminate();
    }
}

THUMB CNK_UV* CWorldMap::getUV(int x, int y)
{
    int n = y * (unsigned short)(m_size[2] * m_size[0]) + x;
    unsigned char c = m_uv_map[n / 2];
    int index = (n & 1) ? (c & 0xf) : ((c >> 4) & 0xf);
    return &m_uv[index];
}

THUMB void CWorldSymbol::setup_symbol(void* data)
{
    CWorldMap::chunk* cnk = (CWorldMap::chunk*)data;

    while (cnk->id != 0) {
        switch (cnk->id) {
        case 0x54414453: // "SDAT"
            m_symbol_data = (WorldSymbolData*)(cnk + 1);
            m_symbol_num = cnk->size / sizeof(WorldSymbolData);
            break;
        default:
            OS_Terminate();
            break;
        }
        cnk = (CWorldMap::chunk*)((unsigned char*)cnk + cnk->size + sizeof(CWorldMap::chunk));
    }
}
