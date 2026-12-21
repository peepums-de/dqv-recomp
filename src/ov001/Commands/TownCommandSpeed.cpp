// Dragon Quest V: not in DQIV. The speed DQIV's TownCommand.cpp kept as a file static
// (defaultSpeed), a global of its own file in DQV: the town script command files scale their
// rates by it (ov001 0x0215183C, built by its own static initializer 0x0214FAA0).
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"

const dss::Fix32 defaultSpeed(0x66);
