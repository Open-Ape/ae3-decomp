/* matching device: -fno-cse-skip-blocks loads the constant 1 again in the second branch. */
#include "common.h"

enum Kind { KIND_LAST = 3 };

struct Action;
typedef s32 (Action::*State)();

struct Clip {
    u8 pad00[0x40];
    s32 active;
};

struct Node {
    u8 pad000[0x140];
    Clip *clip;
};

struct Name {
    u8 text[0x30];
} __attribute__((aligned(16)));

struct Params {
    f32 values[4];
};

struct Actor {
    u8 pad000[0x2E8];
    u8 effect[0x48C - 0x2E8];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 mode;
    u8 pad844[8];
    s32 unk84C;
};

struct Action {
    u8 pad00[0x20];
    Actor *actor;
    u8 pad24[8];
    State state;
    s32 frames;
    f32 speed;
    u8 pad3C[8];
    Kind kind;
};

extern "C" {
extern const State D_00710B38, D_00710B40, D_00710B48;
extern const char D_00710B50[];
extern f32 D_00635484;
void func_0031ADC4(Params *, f32, f32);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00332428(void *, s32);
s32 func_0034367C(Actor *, const char *, s32);
s32 func_003439A0(Actor *, s32);
void *func_00344DA0(Actor *);
s32 func_00350988();
void func_00350F54(Name *, s32, Params *);
s32 func_00351218(Action *);
s32 func_005AAA20(Action *self);
}

s32 func_005AAA20(Action *self)
{
    Name name;
    Params params;
    f32 rate = 1.0f;
    Actor *actor = self->actor;

    actor->flags = 0x20;
    func_00332428(actor->effect, 0);
    actor->unk84C = 1;
    actor->mode = 0x22;
    s32 key = func_0034367C(actor, D_00710B50, -1);
    func_0031ADC4(&params, rate, 2.0f);
    func_00350F54(&name, key, &params);
    if (self->speed == 0.0f) {
        func_0031AF8C(func_00344DA0(actor), &name, 1, rate)->clip->active = 1;
        self->state = D_00710B38;
        return func_00351218(self);
    } else {
        s32 count = 7;
        if (func_003439A0(actor, 2)) {
            /* matching device: keep the branch instead of a conditional move. */
            asm("");
            count = 5;
        }
        /* matching device: one variable for both tests keeps the constant in a saved register. */
        s32 last = 3;
        if (func_00350988() == last) {
            count -= 3;
            rate = 2.0f;
        }
        if (self->speed != 1.0f) {
            rate /= self->speed + self->speed;
            count = (s32)((f32)count * self->speed);
        }
        self->frames = (s32)(((f32)(count + 1) + 0.499999f) * D_00635484 * 0.016666666f);
        func_0031AF8C(func_00344DA0(actor), &name, 2, rate)->clip->active = 1;
        if (self->kind == last)
            self->state = D_00710B40;
        else
            self->state = D_00710B48;
        return func_00351218(self);
    }
}
