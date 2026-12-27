#include "common.h"
#include "game/enemies/PowerLoader.h"

typedef struct {
    u8 pad[0x38];
    void **entries;
    s32 count;
} Table;

static inline void *Get(Table *t, s32 i) {
    return i < t->count ? t->entries[i] : 0;
}

void Puppet_play(void *, void *, s32, s32);

/* Sets the hit reaction guard and requests motion 2 when the loader becomes dormant. */
void PowerLoader_enterDormant(PowerLoader *self) {
    self->unknown_6ED = 1;
    Puppet_play(self->body, Get(self->table, 2), 0, 0);
}
