#include "common.h"
#include "game/enemies/enemy_MonkeyRider.h"

typedef struct {
    u8 pad[0x38];
    void **entries;
    s32 count;
} Table;

static inline void *Get(Table *t, s32 i) {
    return i < t->count ? t->entries[i] : 0;
}

void Puppet_play(void *, void *, s32, s32);

/* When the rider enters idle, requests motion entry 2 on the puppet's first layer. */
s32 enemy_MonkeyRider_enterIdle(enemy_MonkeyRider *self) {
    Puppet_play(self->anim, Get(self->table, 2), 0, 0);
    return 0;
}
