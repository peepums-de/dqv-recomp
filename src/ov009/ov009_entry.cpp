// Dragon Quest V: the first function of ov009 (Thumb). DQIV-DECOMP has it at the top of
// src/ov006/book/BookSystem.cpp; DQV links it at the overlay's start, apart from the rest of
// BookSystem.cpp (0x02128BEC), so it is a unit of its own.
#include "ov006/BookSystem.hpp"

// empty, called by BookPart right after loading the overlay
THUMB void BookSystem::onOverlayLoad()
{
}
