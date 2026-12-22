#include "common.h"

/* Provisional layout of the action and its actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { u128 lo, hi; };
struct Body { u8 pad[0x40]; Vec pos; };
struct Model { u8 pad[0x1A0]; Name name; };
struct Actor {
    u8 pad[0x10];
    Model *model;
    Body *body;
    u8 pad18[8];
    void *control;
    void *sound;
    u8 pad28[0x18];
    s32 kind;
};
struct Action {
    void *vt;
    Actor *actor;
    f32 time;
    f32 duration;
};

extern f32 D_00635488;
extern "C" {
extern const Name D_00705510, D_00705530;
void func_003103A8(Actor *, s32);
void func_003167E0(void *, s32);
Vec func_003167D4(void *);
void func_00276538(Body *, Vec);
s32 func_00276B68(Body *, Name *, s32, s32, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, s32, s32);
void func_00277118(Body *, s32, f32);
void func_00317F60(Actor *);
void func_00165578(void *, Name *, u128);
void func_0036252C(Name *, u128, s32, s32, f32, s32, s32, s32);
void func_0031230C(void *);
s32 func_00560B40(Action *self, s32 flags);
}

static inline bool bit(s32 flags, s32 index)
{
    return (flags >> index) & 1;
}

s32 func_00560B40(Action *self, s32 flags)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    void *control = actor->control;

    if (bit(flags, 0) || (u8)(flags >> 1 & 1))
        return 1;
    if (self->time < 0.0f) {
        func_003103A8(actor, 2);
        func_003167E0(control, 1);
        Vec goal = func_003167D4(control);
        func_00276538(body, __builtin_mips5900_vsub(15, goal, body->pos, goal));
        if (func_00276B68(body, &actor->model->name, 0, 0, 0.0f))
            func_002767F4(body);
        self->duration = func_002773D4(body, 0, 0) * 0.6666666f;
        func_00277118(body, 0, 1.5f);
        self->time = 0.0f;
        func_00317F60(actor);
#ifndef VERSION_SCPS_15096
        if (actor->kind == 1) {
            s32 handle[4];
            Name copy, key;
            u128 lo = D_00705510.lo;
            u128 hi = D_00705510.hi;
            key.lo = lo;
            key.hi = hi;
            /* matching device: finish the first name before its copy. */
            __asm__("" : "+r"(lo) : "m"(key));
            copy.lo = lo;
            u128 position = (u128)body->pos;
            /* matching device: load the position between the two halves of the copy. */
            __asm__("" : "+r"(hi) : "r"(position));
            copy.hi = hi;
            func_00165578(handle, &copy, position);
            u128 center = (u128)body->pos;
            key = D_00705530;
            func_0036252C(&key, center, 64, 64, 1.0f, 0, 0, 0);
        }
#endif
    }
    self->time += D_00635488;
    if (self->time < self->duration)
        return 0;
    func_0031230C(actor->sound);
    return 2;
}
