// The module loader's tables (generated: build/pc/gen/pc_tables.cpp by
// tools/pc_linkprep.py). See docs/PC.md, "Globals at retail addresses".
#pragma once

struct PcGlobal {
    unsigned addr;               // retail address
    unsigned size;
    const unsigned char* init;   // initial value (native pointers), 0: .bss (cleared)
};

struct PcPatch {
    unsigned addr;     // a retail data word that points to code
    const void* func;  // the native function (0: none)
};

struct PcModuleTable {
    const char* name;  // main, itcm, dtcm, ov000...
    const PcGlobal* globals;
    void (*const* ctors)();  // static constructors, retail order, 0-terminated
    const PcPatch* patches;
    unsigned start, end;  // the module's address range
    unsigned char* const* guards;  // its function-local statics' guard variables (cleared at load)
};

extern const PcModuleTable g_PcModules[];
