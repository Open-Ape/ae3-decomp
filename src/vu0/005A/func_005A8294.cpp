/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
/* An enumeration, so its store does not depend on the integer stores around it. */
enum Phase { PHASE_NONE, PHASE_LIGHT, PHASE_KNOCKED = 9 };
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x240 - 0xF0];
    f32 climbTime, climbDuration;
    u8 pad248[4];
    f32 climb, climbStart, climbEnd;
    u8 pad258[0x2E8 - 0x258];
    u8 controller[0x330 - 0x2E8];
    f32 damage;
    u8 pad334[0x48C - 0x334];
    s32 flags;
    u8 pad490[0x7C8 - 0x490];
    s32 f7C8;
    u8 pad7CC[0x840 - 0x7CC];
    s32 mode;
    u8 pad844[0x84C - 0x844];
    Phase phase;
    u8 pad850[0x8B8 - 0x850];
    s32 count;
};
struct Action;
typedef void (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    u8 pad34[4];
    bool backwards;
};
struct Clip {
    u8 data[0x30];
};
struct Part {
    u8 pad[0x40];
    s32 enabled;
};
struct Node {
    u8 pad[0x140];
    Part *part;
};
struct Random;

extern "C" {
extern const State D_007106A8;
extern const char D_007106B0[], D_007106C0[], D_007106D0[], D_007106E0[];
extern Random D_00698E48;
void func_00344798(Actor *);
s128 func_0033DCA4(Actor *);
f32 func_0036F548(Random *, f32, f32);
void func_00344FF8(Actor *, s32);
s32 func_00350988();
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void func_00355A50(Vec *, s128, f32);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
void func_00332428(void *, s32);
s32 func_00351218(Action *);
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: read the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

/* matching device: the EE minimum, maximum and absolute value as one instruction each. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Abs(f32 v)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* Knocks the actor back along the damage direction, forwards or backwards. */
extern "C" s32 func_005A8294(Action *self)
{
    Actor *actor = self->actor;
    f32 climb = 130.0f;
    actor->flags = 0x1140;
    actor->mode = 0x1A;
    func_00344798(actor);
    actor->f7C8 = 0;
    s128 direction = func_0033DCA4(actor);
    f32 dot = Dot(actor->facing, (Vec)direction);
    f32 frames = func_0036F548(&D_00698E48, 3.0f, 5.0f);
    if (actor->phase != PHASE_NONE) {
        f32 height = actor->climb;
        if (actor->phase == PHASE_LIGHT) {
            climb = 114.0f;
            frames *= 0.5f;
        } else {
            frames *= 0.2f;
            climb = Min(Max(height + 120.0f, climb), 150.0f);
        }
    }
    func_00344FF8(actor, (s32)frames);
    f32 rate = 0.8f - Min(actor->damage * 0.0285714269f, 0.4f);
    f32 speed;
    Clip first, second, third, fourth;
    if (dot > 0.0f || (func_00350988() != 0 && func_00350988() != 7)) {
        func_00350FA8(&first, D_007106B0);
        func_00350FA8(&second, D_007106C0);
        Node *node = func_0031AF8C(func_00344DA0(actor), &first, 5, 1.0f);
        node->part->enabled = 1;
        node = func_0031AF8C(node, &second, 1, rate);
        node->part->enabled = 1;
        func_00355A50(&actor->facing, direction, 10.4719734f);
        self->backwards = false;
        speed = (Abs(dot) * 0.25f + 1.0f) * -30.0f;
    } else {
        func_00350FA8(&third, D_007106D0);
        func_00350FA8(&fourth, D_007106E0);
        Node *node = func_0031AF8C(func_00344DA0(actor), &third, 5, 1.0f);
        node->part->enabled = 1;
        node = func_0031AF8C(node, &fourth, 1, rate);
        node->part->enabled = 1;
        f32 base = func_0036F548(&D_00698E48, -20.0f, -30.0f);
        self->backwards = true;
        speed = base * (Abs(dot) * 0.5f + 1.0f);
    }
    func_003452F8(actor, direction, func_0057F64C, speed, 0.8f);
    actor->climb = climb;
    actor->climbEnd = climb;
    actor->climbStart = climb;
    actor->climbDuration = 0.0f;
    actor->climbTime = 0.0f;
    func_00332428(actor->controller, 9);
    actor->count = 0;
    actor->phase = PHASE_KNOCKED;
    self->next = D_007106A8;
    return func_00351218(self);
}
