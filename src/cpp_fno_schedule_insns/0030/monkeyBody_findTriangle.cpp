/* matching device: -Os -G0 -fno-schedule-insns for the instruction schedule. */
#include "common.h"

/* Layout inferred from the key load and the two entry lookup calls. */
struct Table;
struct Entry;
typedef struct { u8 pad[0x40]; s128 key; } Source;
typedef struct {
    u8 pad[0x14];
    Source *source;
    u8 gap[0x10];
    Table *list;
    u32 field2C;
    Entry *current;
} State;

extern "C" s32 NavTriangle_contains(Entry *, s128, f32);
extern "C" Entry *NavGraph_findTriangle(Table *, s128);

static inline u8 Invalid(Entry *p, s128 key)
{
    s32 v = NavTriangle_contains(p, key, 0.1f) ^ 1;
    return v;
}

extern "C" Entry *monkeyBody_findTriangle(State *self, Entry *candidate)
{
    /* matching device: keep the full key in s0 across both lookups. */
    register s128 key asm("s0") = self->source->key;

    if (!candidate) {
        if (!self->current || Invalid(self->current, key)) {
        find:
            Entry *found = NavGraph_findTriangle(self->list, key);
            if (found)
                self->current = found;
        }
    } else if ((u8)NavTriangle_contains(candidate, key, 0.1f)) {
        self->current = candidate;
    } else if (self->current && Invalid(self->current, key)) {
        goto find;
    }
    return self->current;
}
