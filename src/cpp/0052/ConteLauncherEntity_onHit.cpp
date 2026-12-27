#include "game/entity/ConteLauncherEntity.h"

/* The hit as five quadwords, the way it is copied. */
struct Entry { u128 q[5]; };

extern "C" {
s32 boss_HitHistory_isNew(ConteHits *r, const Hit *hit) throw();
}

extern "C" s32 ConteLauncherEntity_onHit(ConteLauncherEntity *self, Entity *source, s32 shape, const Hit *hit)
{
    ConteHits *r = &self->hits;
    if (!boss_HitHistory_isNew(r, hit)) {
        return 0;
    }
    s32 i = self->hits.next;
    s32 slot = r->next;
    self->hits.next = (i == 7) ? 0 : i + 1;
    *(Entry *)&r->entry[slot] = *(const Entry *)hit;
    return 2;
}
