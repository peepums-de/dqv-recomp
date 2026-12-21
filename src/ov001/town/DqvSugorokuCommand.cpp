// Dragon Quest V: not in DQIV. DqvSugorokuCommand's vtable and the copies of its two empty
// virtuals (ov001 0x0214AD44, .data 0x021522BC): the one translation unit of ov001 that keeps
// them, right before the board's file (which loses its own copies at the link). Nothing else
// in it survives the link: the helper below is never called and -dead drops it.
#pragma ipa file
#pragma thumb on                                  // the copies are Thumb (bx lr, 2 bytes each)
#include "ov028/DqvSugorokuCommand.hpp"

namespace {
    struct KeepVtable : DqvSugorokuCommand {      // the base is abstract
        void execute() {}
        int isEnd() { return 0;}
    };
}

THUMB void DqvSugorokuCommand_keepVtable()   // never called: -dead drops it (and KeepVtable with it)
{
    KeepVtable command;
    command.initialize();
}
