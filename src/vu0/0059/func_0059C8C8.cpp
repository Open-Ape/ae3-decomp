#include "common.h"

namespace {

/* Names inferred from the list count, animation accessors and position update. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct List {
    u8 pad[8];
    s32 count;
    u8 padC[0xC];
    u32 type;
};
struct Actor {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    Vec direction;
    u8 padF0[0x40C - 0xF0];
    List *list;
    u8 pad410[0x48C - 0x410];
    u32 flags;
};
struct State {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x44 - 0x24];
    s32 mode;
    u8 pad48[0xB4 - 0x48];
    s32 action;
    u8 padB8[0xF8 - 0xB8];
    f32 end;
    u8 padFC[0x118 - 0xFC];
    s32 index;
    u8 pad11C[0x12C - 0x11C];
    f32 start;
    u8 pad130[0x170 - 0x130];
    s32 base;
};
struct Motion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };

}

extern "C" {
Handle *func_00344D90(Actor *);
f32 func_00344DEC(Actor *);
f32 func_00344DC4(Actor *);
s32 func_00350970();
void func_00335818(u8 *, u128, f32);
s32 func_003439A0(Actor *, s32);
void *func_00335FD4(Actor *, s32, u8, s32);
s32 func_00335F9C(Actor *);
extern f32 D_00697000, D_00697004, D_0069700C;
extern u8 *D_00697208;

static inline Vec setHeight(u128 position, f32 height)
{
    u128 xy;
    /* matching device: replace the second lane and preserve the upper two. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(position));
    Pair zw = __builtin_mips5900_pcpyud((Pair)position, (Pair)position);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

/* Both final calls leave the next state in the return register, as in the adjacent state handlers. */
/* matching device: enable VU0 arithmetic for the direction scale and position sum. */
void *func_0059C8C8(State *self)
{
    Actor *actor = self->actor;
    List *list = actor->list;
    actor->flags &= ~0x20;
    if (list->count == 0)
        actor->flags = (actor->flags & ~0x200) | 0x400;
    else
        actor->flags = (actor->flags | 0x200) & ~0x400;

    if (list->type - 2 < 2U && self->index == 0 && self->mode == 1) {
        Motion *motion = func_00344D90(actor)->node->motion;
#ifdef VERSION_SCPS_15096
        motion->time = D_00697000 * 18.0f / D_0069700C;
#else
        motion->time = D_00697004 * 18.0f;
#endif
        if (!func_00350970()) {
            Vec delta = actor->direction;
            delta = __builtin_mips5900_vmulf(15, delta, 10.0f, delta);
            Vec origin = setHeight(actor->position, actor->height);
            /* matching device: keep the sum in vf2 until it transfers to the argument register. */
            register Vec point asm("vf2") = __builtin_mips5900_vadd(15, origin, delta, delta);
            __asm__("" : "+j"(point));
            func_00335818(D_00697208, (u128)point, 1.0f);
        }
    } else {
        func_00335818(D_00697208, 0, 0.0f);
    }

    f32 duration = func_00344DEC(actor);
    self->start = duration * 0.3f;
    f32 threshold = duration * 0.6f;
    void *result;
    if (threshold <= func_00344DC4(actor) && func_003439A0(actor, 5)) {
        s32 index = self->index;
        result = func_00335FD4(actor, 4, 0, self->base + index);
    } else {
        self->action = 53;
        self->end = duration * 0.55f;
        result = (void *)func_00335F9C(actor);
    }
    return result;
}
}
