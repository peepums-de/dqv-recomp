// PC host: the settings (settings.cpp): the Thor app's rows, in data\settings.ini
#pragma once
#include "pc_host.h"

#include <string>

namespace pcsettings {
void load(const std::wstring& data_dir);
int count();
const char* key(int row);
const char* label(int row);
int choices(int row);
const char* choice_label(int row, int i);
int index(const char* key);  // the choice (0..choices-1)
int value(const char* key);  // its value (as the Thor's: percent, key, mode...)
void set_index(const char* key, int index);  // saved at once
std::string text(const char* section, const char* key, const char* def);  // other sections (key bindings)
void set_text(const char* section, const char* key, const std::string& v);
}  // namespace pcsettings
