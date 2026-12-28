// PC host: the settings, the Thor app's (pc/host/settings_rows.inc, made
// from its SettingsActivity.java by tools/pc_settings_rows.py), kept in
// data\settings.ini: [settings] key = the chosen value's index; other
// sections (key bindings) as text.
#include "pc_settings.h"

#include <windows.h>

#include <cstdlib>
#include <cstring>

namespace pcsettings {
namespace {

struct RowDef {
    const char* key;
    const char* label;
    int def;
    int nvalues;
    int values[16];
    int nlabels;
    const char* labels[16];
};

#define ROW(var, key, label, def, nv, vals, nl, labs) {key, label, def, nv, UNPAREN vals, nl, UNPAREN labs},
#define UNPAREN(...) __VA_ARGS__
RowDef g_rows[] = {
#include "settings_rows.inc"
    // the PC's alone (the Android app waits while another one is in front)
    {"muteBackground", "Mute in background", 0, 2, {0, 1}, 2, {"Off", "On"}},
};
#undef ROW

int g_index[sizeof(g_rows) / sizeof(g_rows[0])];
std::wstring g_file;
constexpr int NROWS = sizeof(g_rows) / sizeof(g_rows[0]);

int find(const char* key) {
    for (int i = 0; i < NROWS; i++)
        if (strcmp(g_rows[i].key, key) == 0) return i;
    return -1;
}

std::wstring wide(const char* s) {
    std::wstring w;
    for (; *s; s++) w += static_cast<wchar_t>(static_cast<unsigned char>(*s));
    return w;
}

}  // namespace

void load(const std::wstring& data_dir) {
    g_file = data_dir + L"\\settings.ini";
    for (int i = 0; i < NROWS; i++) {
        RowDef& r = g_rows[i];
        g_index[i] = GetPrivateProfileIntW(L"settings", wide(r.key).c_str(), r.def, g_file.c_str());
        if (g_index[i] < 0 || g_index[i] >= r.nvalues) g_index[i] = r.def;
    }
}

int count() { return NROWS; }
const char* key(int row) { return g_rows[row].key; }
const char* label(int row) { return g_rows[row].label; }
int choices(int row) { return g_rows[row].nvalues; }
const char* choice_label(int row, int i) { return i < g_rows[row].nlabels ? g_rows[row].labels[i] : ""; }

int index(const char* k) {
    int i = find(k);
    return i < 0 ? 0 : g_index[i];
}

int value(const char* k) {
    int i = find(k);
    if (i < 0) return 0;
    return g_rows[i].values[g_index[i]];
}

void set_index(const char* k, int idx) {
    int i = find(k);
    if (i < 0 || idx < 0 || idx >= g_rows[i].nvalues) return;
    g_index[i] = idx;
    wchar_t v[16];
    _itow(idx, v, 10);
    WritePrivateProfileStringW(L"settings", wide(k).c_str(), v, g_file.c_str());
}

std::string text(const char* section, const char* k, const char* def) {
    wchar_t buf[256];
    GetPrivateProfileStringW(wide(section).c_str(), wide(k).c_str(), wide(def).c_str(), buf, 256, g_file.c_str());
    std::string s;
    for (wchar_t* p = buf; *p; p++) s += static_cast<char>(*p < 128 ? *p : '?');
    return s;
}

void set_text(const char* section, const char* k, const std::string& v) {
    WritePrivateProfileStringW(wide(section).c_str(), wide(k).c_str(), wide(v.c_str()).c_str(), g_file.c_str());
}

}  // namespace pcsettings
