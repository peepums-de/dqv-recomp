// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuIconData.cpp, changed to DQV's
#include "main/menu/MenuIconData.hpp"
#include "main/menu/MenuBg.hpp"
#include "main/data/MsgPackCache.hpp"
#include "main/data/FileLoader.hpp"
#include "main/text/TextAPI.hpp"

static int s_itemIconType;  // declared first: the objects are then laid out as in DQV
// DQV: MsgPackCache (four files read entry by entry into a cache)
static MsgPackCache s_item32;
static MsgPackCache s_char32;
static MsgPackCache s_command32;
static MsgPackCache s_command24;
static MsgPackCache s_face48;
static MsgPackCache s_wireless48;
static MsgPackCache s_loading48;

THUMB void loadMenuIconFiles()
{
    s_command32.setup("DATA/G2D/icon/command32.mptp");
    s_command24.setup("DATA/G2D/icon/command24.mptp");
    s_item32.setup(NULL, "DATA/G2D/icon/item32.mptp", 600, 24);
    s_char32.setup(NULL, "DATA/G2D/icon/char32.mptp", 520, 14);
    s_face48.setup(NULL, "DATA/G2D/icon/face48.mpt", 0x900, 12);
    s_wireless48.setup("DATA/G2D/icon/wireless48.mpt");
    s_loading48.setup("DATA/G2D/icon/loading48.mpt");
    s_itemIconType = 0;
}

THUMB void setItemIconType(int type)
{
    if (s_itemIconType != type) {
        const char* path = NULL;
        s_itemIconType = type;
        if (type == 0) {
            path = "DATA/G2D/icon/item32.mptp";
        }
        if (type == 1) {
            path = "DATA/G2D/icon/sure32.mptp";
        }
        if (path != NULL) {
            dss::g_File.read(path, s_item32.data_.getAddr(), 1);
            g_MenuBg.icon_.loadPalettes();
        }
    }
}

THUMB void* getMenuIconData(int type, int index)
{
    if (index != 9999) {
        if (type == 0xf0000000) {
            setItemIconType(0);
        }
        if (type == 0xf7000000) {
            setItemIconType(1);
        }
    }
    MsgPackCache* data;
    switch (type) {
    case 0xf0000000:
        data = &s_item32;
        break;
    case 0xf1000000:
        data = &s_char32;
        break;
    case 0xf3000000:
        data = &s_command32;
        break;
    case 0xf4000000:
        data = &s_command24;
        break;
    case 0xf5000000:
        data = &s_face48;
        break;
    case 0xf8000000:
        data = &s_wireless48;
        break;
    case 0xf9000000:
        data = &s_loading48;
        break;
    case 0xf7000000:
        data = &s_item32;
        break;
    default:
        return NULL;
    }
    return data->get(index);
}
