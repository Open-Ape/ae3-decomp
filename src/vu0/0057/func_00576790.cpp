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
s32 func_00221668(s32);
void *func_00221644();
s32 func_002EB150();
s32 func_0020B470(void *);
void *func_0020B3F4(void *, void *);
f32 func_004748AC(s128, s128);
f32 func_00575F18(void *, s32);
}

static inline f32 distance2(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return func_004748AC((s128)d, (s128)d);
}

static inline void consider(Tracker *self, s128 query, s128 candidate)
{
    void **slot = &self->slot;
    if (func_0020B470(slot) && self->active) {
        f32 d = distance2(candidate, query);
        f32 other = distance2(self->pos, query);
        s32 hit = d < other;
        if (!(hit & 0xFF))
            return;
    }
    func_0020B3F4(slot, 0);
    self->pos = candidate;
    self->active = 1;
}

extern "C" void func_00576790(Tracker *self, s128 query)
{
    Candidate *entry = &D_00693E90;
    Camera *camera = &D_00693E50;
    if (self->active) {
        if (self->kind == 1 && func_00221668((s32)self->slot)) {
            camera->tracked = self->pos;
            camera->active = 1;
        }
        return;
    }
    if (func_002EB150() == 2 || func_002EB150() == 3) {
        if (camera->valid) {
            func_0020B3F4(&self->slot, func_00221644());
            self->pos = camera->pos;
        }
    } else if (entry->id >= 0) {
        f32 distance = __builtin_sqrtf(distance2(query, entry->pos));
        s32 hit = distance < func_00575F18(self, entry->id);
        if (hit & 0xFF) {
            consider(self, query, entry->pos);
            self->checked = 1;
        }
    }
}
