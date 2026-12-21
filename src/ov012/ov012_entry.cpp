// Dragon Quest V: the first function of ov012 (Thumb). DQIV-DECOMP has it at the top of
// src/ov009/casino/CasinoSystem.cpp; DQV links it at the overlay's start, apart from the rest
// of CasinoSystem.cpp (0x02128170), so it is a unit of its own.
#include "ov009/casino/CasinoSystem.hpp"

// empty, called by CasinoPart right after loading the overlay
THUMB void CasinoSystem::overlayEntry()
{
}
