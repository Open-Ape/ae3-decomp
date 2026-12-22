#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtractions. */
typedef float Vec __attribute__((vector_size(16)));

/* Field names are inferred from the resets here and from the calls that read them. */
struct Config {
    u8 pad[0x344];
    f32 minimum;
    u8 pad348[0x30];
    f32 reach;
};
struct Aim {
    Config *config;
    u8 pad4[8];
    s32 state;
    s32 kind;
    u8 pad14[0x1D];
    bool blocked;
    u8 pad32[2];
    s32 frames;
    f32 elapsed;
    u8 tracked;
    u8 pad3D[7];
    u8 near, guided;
    u8 pad46[2];
    void *target;
};

extern "C" {
extern u8 D_006354E0, D_006354E7;
f32 func_004748AC(Vec, Vec);
u8 func_00207F84(void);
s32 func_00575FC0(Aim *, s128, s128, s128, s32, bool, u8, bool);
void func_00576A70(Aim *, s128, void *, s128);
}

static inline f32 distance2(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return func_004748AC(d, d);
}

static inline bool assist()
{
    return D_006354E7 && !D_006354E0;
}

/* Tests the point against the aim and records the target when it is hit. */
static inline s32 consider(Aim *self, s128 from, s128 direction, void *target, s128 point, s32 id, bool full)
{
    f32 distance = distance2(point, from);
    f32 reach = self->config->reach;
    s32 hit = distance < reach * reach;
    if (!hit)
        hit = func_00575FC0(self, from, direction, point, id, full, 0, assist());
    if (hit)
        func_00576A70(self, from, target, point);
    return hit;
}

static inline bool outside(Aim *self, s128 from, void *target, s128 point, s32 id)
{
    if (id < 5 || self->state == 1)
        return false;
    f32 distance = distance2(point, from);
    f32 minimum = self->config->minimum;
    s32 far = minimum * minimum < distance;
    if ((u8)far)
        return false;
    func_00576A70(self, from, target, point);
    return true;
}

static inline void lock(Aim *self)
{
    self->kind = 1;
    self->blocked = false;
    self->frames = 0;
    self->elapsed = 0;
    self->tracked = 0;
    self->near = 0;
    self->guided = 0;
    self->target = 0;
}

extern "C" void func_005760C0(Aim *self, s128 from, s128 direction, void *target, s128 point, s32 id)
{
    if (self->kind == 0) {
        if ((u8)consider(self, from, direction, target, point, id, false)) {
            lock(self);
        } else {
            bool &blocked = self->blocked;
            blocked |= outside(self, from, target, point, id);
        }
    } else {
        bool full = self->elapsed < 0.0f || func_00207F84();
        if ((u8)consider(self, from, direction, target, point, id, full))
            lock(self);
    }
}
