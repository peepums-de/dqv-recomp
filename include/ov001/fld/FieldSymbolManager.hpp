#pragma once
#include "globaldefs.h"

// symbols (towns, caves...) shown on the field map. DQV: the records are
// FieldSymbolData's (dq5ds_field_symbol.dat), 128 of them
struct FieldSymbolManager {
    struct SmallMapSymbol {
        unsigned char type;
        unsigned char x;
        unsigned char y;
    };

    static const int SYMBOL_NUM = 128;
    static const int KANBAN_MESSAGE = 0xc4c7b;

    int index_;                                 // 0x000
    SmallMapSymbol small_[SYMBOL_NUM];          // 0x004
    int walkX_;                                 // 0x184
    int walkY_;                                 // 0x188
    int resetFlag_;                             // 0x18C

    FieldSymbolManager();
    ~FieldSymbolManager();
    static FieldSymbolManager* getSingleton();
    void initialize();
    void terminate();
    bool checkSymbol(int uid, int flag);
};
