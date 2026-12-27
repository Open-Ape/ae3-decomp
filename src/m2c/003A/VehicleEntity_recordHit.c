#include "common.h"

typedef struct { s128 data[5]; } Entry;
typedef struct { Entry entries[8]; s32 next; } Ring;
typedef struct { u8 pad[0x70]; Ring ring; } Object;

s32 boss_HitHistory_isNew(s32, void *);

/* Returns 1 for a hit that the vehicle has not received yet and remembers it, 0 for one of the last eight. */
s32 VehicleEntity_recordHit(Object *self, s32 arg1, s32 arg2, Entry *entry)
{
    Ring *ring = &self->ring;
    s32 ok = boss_HitHistory_isNew((s32)ring, entry);
    s32 result = 1;

    if (ok) {
        s32 index = self->ring.next;
        /* matching device: add the byte offset before the ring base. */
        Entry *dest = (Entry *)(ring->next * sizeof(Entry) + (u32)ring);
        self->ring.next = (index == 7) ? 0 : index + 1;
        *dest = *entry;
    } else {
        result = 0;
    }
    return result;
}
