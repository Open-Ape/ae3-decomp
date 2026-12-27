#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

static inline f32 Vertical(Vec v)
{
    Vec axis = __builtin_mips5900_vsub(13, vz, vz, axis);
    axis = __builtin_mips5900_vaddbc(2, vz, vz, 8, axis);
    Vec dot = __builtin_mips5900_vmul(15, axis, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 result;
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(dot));
    return result;
}

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct State {
    u8 pad[0x300];
    Vec direction;
    u8 pad310[0x3E4];
    s32 flags;
    u8 pad6F8[8];
    s32 action;
    u8 pad704[0x14];
    u8 active;
    f32 timer;
    u8 pad720[12];
    f32 duration;
    int pad730;
    f32 ratio;
    u8 pad738[8];
    void (*next)(State *);
    int pad744;
    f32 weight;
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FF460;
f32 MGSPlayerBody_playMotion(State *, Name, f32, f32) throw();
int MGSPlayerBody_reactToHit(State *);
void MGSPlayerBody_stateBoxSit(State *);
}

/* Player state: puts the box over himself or stops walking in it, and sits down; the box tilts to the slope of the
 * ground. */
extern "C" void MGSPlayerBody_stateBoxSitDown(State *self)
{
    if (self->timer == 0.0f) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF460, 2.4f, 0.0f);
        self->duration -= game_pictureTime;
        self->weight = 0.0f;
        self->flags |= 0x8000000;
    }
    self->action = 17;
    self->flags |= 0x2020;
    if (MGSPlayerBody_reactToHit(self))
        return;
    if (Vertical(self->direction) < 0.9999f)
        self->weight = self->timer / self->duration;
    self->timer += game_pictureTime;
    if (self->flags & 0x800000)
        self->flags |= 0x20;
    if (self->duration <= self->timer) {
        self->next = MGSPlayerBody_stateBoxSit;
        self->timer = 0.0f;
        self->flags |= 0x10;
    }
}
