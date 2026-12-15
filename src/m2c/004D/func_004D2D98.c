#include "common.h"

typedef struct {
    u8 pad0[0x20];
    u8 used;
    u8 pad21[0x15F];
} Entry;

typedef struct {
    u8 pad0[0x74];
    Entry *entries;
    s16 *order;
    s32 count;
} Pool;

Entry *func_004D2D98(Pool *self)
{
    s32 i;

    if (self->count < 64) {
        for (i = 0; i < 64; i++) {
            Entry *e = &self->entries[i];
            if (!e->used) {
                self->order[self->count++] = i;
                return e;
            }
        }
    }
    return 0;
}
