#pragma once
#include "main/data/DataObject.hpp"

// DQV: a DataObject defined static in a header seven of the world map's files include
// (ov005 0x0216D8F8-0x0216D9BC: each file's own copy and destructor record, built by its
// own static initializer, 0x02135B50-0x02135C84); no code reads it. Which header it
// was is not known. DQV's initializers are ARM: they take the mode at the end of the
// file, so this header is included after the file's functions and leaves ARM on.
ARM static DataObject s_fieldUnkData;
