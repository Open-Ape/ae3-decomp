#include "game/entity/DummyMonkeyEntity.h"

/* The hit as five quadwords, the way it is copied. */
struct Entry { u128 q[5]; };

extern "C" {
s32 func_0044BE58(DummyMonkeyHits *r, const Hit *hit) throw();
}

extern "C" s32 DummyMonkeyEntity_onHit(DummyMonkeyEntity *self, Entity *source, s32 shape, const Hit *hit)
{
    DummyMonkeyHits *r = &self->hits;
    int accepted = func_0044BE58(r, hit);
    int result = 0;
    if (accepted) {
        s32 i = self->hits.next;
        s32 slot = r->next;
        self->hits.next = (i == 7) ? 0 : i + 1;
        *(Entry *)&r->entry[slot] = *(const Entry *)hit;
        result = 2;
        if (!self->hurt) {
            self->hurt = true;
            result = 1;
        }
    }
    return result;
}
