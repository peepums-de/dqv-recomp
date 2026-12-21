#pragma once
#include <globaldefs.h>
#include <nitro/types.h>

// DQV: the map link table (map_link.bin), a variant of DQIV's CMapLink: the
// names and the index are two chunks; no "HASH" table.

typedef struct {
    u32 id;      // 0x00
    u32 size;    // 0x04, of the payload that follows
} Chunk;

typedef struct {
    const u8* data;    // 0x00: the names ("DATA")
    const u8* index;   // 0x04: the index entries ("INDX")
    u16 count;         // 0x08: index entries
    u16 pad;           // 0x0a
    s32 exitId;        // 0x0c
} MapLink;

/* Walks the chunks and keeps the names and the index entries. */
extern "C" void func_02061a8c(MapLink* self, const Chunk* chunk);
/* Binary-searches the index for key; if it exists, returns the name of the
   first exit entry with this exitId (and stores its target in self->exitId). */
extern "C" u16 func_02061b08(MapLink* self, s32 key, s32 exitId);
