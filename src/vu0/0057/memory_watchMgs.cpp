#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtractions. */
typedef float Vec __attribute__((vector_size(16)));

/* Field roles inferred from the target slot and the two position tests. */
struct Tracker {
    u8 pad[16];
    s32 kind;
    void *slot;
    s128 pos;
    u8 active, checked;
};
struct Camera {
    s128 tracked;
    u8 active;
    s128 pos;
    u8 valid;
};
struct Candidate { u8 pad[32]; s128 pos; s32 id; };
extern "C" {
extern Camera D_00693E50;
extern Candidate D_00693E90;
s32 isPlayer(s32);
void *getPlayer();
s32 mgsStage_getAlertState();
s32 EntityHandle_isValid(void *);
void *EntityHandle_assign(void *, void *);
f32 Vector_dot(s128, s128);
f32 memory_getSightDistance(void *, s32);
}

static inline f32 distance2(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return Vector_dot((s128)d, (s128)d);
}

static inline void consider(Tracker *self, s128 query, s128 candidate)
{
    void **slot = &self->slot;
    if (EntityHandle_isValid(slot) && self->active) {
        f32 d = distance2(candidate, query);
        f32 other = distance2(self->pos, query);
        s32 hit = d < other;
        if (!(hit & 0xFF))
            return;
    }
    EntityHandle_assign(slot, 0);
    self->pos = candidate;
    self->active = 1;
}

extern "C" void memory_watchMgs(Tracker *self, s128 query)
{
    Candidate *entry = &D_00693E90;
    Camera *camera = &D_00693E50;
    if (self->active) {
        if (self->kind == 1 && isPlayer((s32)self->slot)) {
            camera->tracked = self->pos;
            camera->active = 1;
        }
        return;
    }
    if (mgsStage_getAlertState() == 2 || mgsStage_getAlertState() == 3) {
        if (camera->valid) {
            EntityHandle_assign(&self->slot, getPlayer());
            self->pos = camera->pos;
        }
    } else if (entry->id >= 0) {
        f32 distance = __builtin_sqrtf(distance2(query, entry->pos));
        s32 hit = distance < memory_getSightDistance(self, entry->id);
        if (hit & 0xFF) {
            consider(self, query, entry->pos);
            self->checked = 1;
        }
    }
}
