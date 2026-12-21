#pragma once
#include <globaldefs.h>

// Dragon Quest V: the base of the sugoroku (T 'n' T board) commands. Not
// ScriptCommand: the board runs them itself (DqvTownUnk0214baa8, ov001) and
// initialize takes no parameter. Its vtable and its two empty functions are
// emitted with the board (ov001 0x0214AD44, 0x021522BC; not decompiled yet,
// scratch/DqvTownUnk0214baa8_wip.cpp); the commands' vtables in ov028 point at
// that terminate.
struct DqvSugorokuCommand {
    virtual void initialize() {}
    virtual void execute() = 0;
    virtual void terminate() {}
    virtual int isEnd() = 0;
};
