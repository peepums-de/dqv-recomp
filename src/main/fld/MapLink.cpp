// Dragon Quest V: the map link table's first function (a DQV variant of
// DQIV's CMapLink: the names and the index are two chunks; no "HASH" table).
#include "main/fld/MapLink.hpp"

extern "C" void OS_Terminate(void);

extern "C" void func_02061a8c(MapLink* self, const Chunk* chunk) {
    while (chunk->id != 0) {
        switch (chunk->id) {
        case 0x41544144: // "DATA"
            self->data = (const u8*)chunk + sizeof(Chunk);
            break;
        case 0x58444e49: // "INDX"
            self->count = *(const u16*)((const u8*)chunk + sizeof(Chunk));
            self->index = (const u8*)chunk + sizeof(Chunk) + 2;
            break;
        default:
            OS_Terminate();
            break;
        }
        chunk = (const Chunk*)((const u8*)chunk + chunk->size + sizeof(Chunk));
    }
}

typedef struct {
    u16 key;
    u16 exits;
    u16 name;
} Index;

typedef struct {
    u32 exitId;
    u32 targetId;
    u16 name;
    u16 pad;
} Exit;

/* The index as Index records (index[mid].key, index[lo].exits): through byte
   offsets (index + lo * 6, + 2, + 4) mwcc shared the entry's address between
   the key compare and the loads and added it before the compare; DQV adds it
   after the `bne` (docs/DECOMP.md, found by the permuter). */
extern "C" u16 func_02061b08(MapLink* self, s32 key, s32 exitId) {
    const Index* index = (const Index*)self->index;
    const Exit* exit;
    s32 lo = 0;
    s32 hi = (s32)self->count - 1;
    int i;
    u16 exits;

    while (lo < hi) {
        s32 mid = (lo + hi) / 2;
        if (index[mid].key < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    {
        if (key == index[lo].key) {
            exits = index[lo].exits;
            exit = (const Exit*)(self->data + index[lo].name);
            for (i = 0; i < (s32)exits; i++) {
                if ((s32)exit[i].exitId == exitId && exit[i].name != 0) {
                    self->exitId = exit[i].targetId;
                    return exit[i].name;
                }
            }
        }
    }
    return 0;
}
