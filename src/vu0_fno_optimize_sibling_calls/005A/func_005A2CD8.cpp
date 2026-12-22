#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins and -fno-optimize-sibling-calls
   keeps every exit on the shared epilogue. */
namespace {
/* Layout inferred from the jump, camera shake and surface checks. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x20];
    f32 dx, dy;
    u8 pad58[4];
    f32 y, y1, y2;
    u8 pad68[0x78];
    Vec facing;
    u8 padF0[0x150];
    f32 speedX, speedY;
    u8 pad248[4];
    f32 height, height1, height2;
    u8 pad258[0x344 - 0x258];
    f32 surface;
};
struct State { void (*handler)(); s32 adjustment; };
struct Track { f32 start, duration; f32 (*curve)(f32); f32 value, from, to; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    void *owner;
    State next;
    u8 pad38[6];
    u8 still;
    u8 pad3F[0x7C - 0x3F];
    Track shake[2];
    s32 delay, frames;
};
struct Lens { u8 pad[0x34]; f32 zoom; };
struct Node { u8 pad[0x148]; Lens *lens; };
struct Parts { u8 pad[8]; Node *node; };
struct Rig { u8 pad[4]; Parts *parts; };
struct Camera { u8 pad[4]; Rig *rig; u8 gap[0x78]; f32 shakeX, shakeY; u8 pad88[0x18]; u8 target[4]; };

/* matching device: pextlw replaces the Y lane in a general register. */
static inline s128 WithY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
}

extern "C" {
extern Camera *D_00697220;
extern const State D_0070F6E8;
f32 func_0057F64C(f32);
void func_003452F8(Actor *, Vec, f32 (*)(f32), f32, f32);
s32 func_005A2F20(Action *, s128, f32);
void func_0034C48C(Actor *, void *);
void func_00331948(Track *);
s32 func_00351218(Action *);
s32 func_00339BF0(Actor *, f32);
void func_00330E9C(void *);
void func_0033E804(Actor *, s32, f32, f32);
s32 func_003439A0(Actor *, s32);
void func_005A3920(Action *);

static inline void UpdateShake(Track *x, Track *y)
{
    func_00331948(x);
    func_00331948(y);
}

/* Holds the actor at the swimming depth once it has floated up to it. */
static inline void FloatAtSurface(Action *self)
{
    Actor *actor = self->actor;
    f32 y = actor->surface - 6.0f;
    if (y - 0.5f <= actor->y && actor->height >= 0.0f) {
        actor->y1 = actor->y2 = actor->y = y;
        actor->dx = actor->dy = 0.0f;
        actor->height1 = actor->height2 = actor->height = 0.0f;
        actor->speedX = actor->speedY = 0.0f;
        self->still = func_003439A0(actor, 2) ^ 1;
    } else {
        self->still = 0;
    }
}

void func_005A2CD8(Action *self)
{
    Actor *actor = self->actor;
    if (--self->delay == 0) {
        func_003452F8(actor, actor->facing, func_0057F64C, -8.0f, 0.4f);
        Vec ahead = __builtin_mips5900_vmulf(15, actor->facing, 5.0f, actor->facing);
        Vec point = (Vec)WithY(actor->position, actor->y);
        point = __builtin_mips5900_vadd(15, point, ahead, point);
        if (func_005A2F20(self, WithY((s128)point, actor->surface - 3.0f), 8.0f)) {
            D_00697220->rig->parts->node->lens->zoom = 0.3f;
            func_0034C48C(actor, D_00697220->target);
            return;
        }
    }
    D_00697220->shakeX = self->shake[0].value;
    D_00697220->shakeY = self->shake[1].value;
    UpdateShake(&self->shake[0], &self->shake[1]);
    if (--self->frames == 0) {
        __builtin_memcpy(&self->next, &D_0070F6E8, sizeof(State));
        func_00351218(self);
        return;
    }
    if (!func_00339BF0(actor, 1.0f)) {
        func_00330E9C(self->owner);
        func_0033E804(self->actor, 2, 0.0f, 0.0f);
        return;
    }
    FloatAtSurface(self);
    func_005A3920(self);
}
}
