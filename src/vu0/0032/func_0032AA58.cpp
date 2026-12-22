/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: the compiler would fold the minimum of two constants. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Layouts and names are inferred from the calls and the field accesses. */
typedef f32 (*Curve)(f32);

struct Name {
    u128 low, high;
};

struct Body {
    u8 pad0[0x47B];
    bool silent;
};

struct Owner {
    u8 pad0[4];
    Body *body;
};

struct Link {
    u8 pad0[8];
    void *scene;
};

struct View {
    u8 pad0[4];
    Link *link;
};

struct Blend {
    f32 time, duration;
    Curve curve;
    f32 unkC;
    f32 value, start, end;
};

struct Fade {
    f32 time, duration;
    Curve curve;
    f32 value, start, end;
};

struct Follower {
    u8 pad0[0x64];
    Owner *owner;
    View *view;
    u8 pad6C[0x138];
    Blend turn;
    u8 pad1C0[0x40];
    u8 size[0x40];
    Fade fade;
    u8 pad258[0x154];
    s32 state;
    u8 pad3B0[0xC];
    f32 delay;
};

extern "C" {
extern Name D_0070C740;
s32 func_00246370();
void func_002464B0(void *, s32, f32, f32);
void func_0032A458(Follower *, const char *, s32, s32, f32);
void func_003319A4(void *, u128, Curve, f32);
void func_00362178(Name *);
f32 func_0057F644(f32);

/* Starts the follower's way out: it shrinks, turns and fades after the given delay. */
void func_0032AA58(Follower *self, f32 delay)
{
    if (self->state == 2)
        return;
    self->state = 2;
    self->delay = delay;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 length = 0.6f;
    func_0032A458(self, "app", 6, 1, one);
    func_003319A4(self->size, makeVec(zero, zero, zero, zero), func_0057F644, length);
    f32 turnLength = 0.5f;
    self->fade.start = self->fade.value;
    self->fade.time = zero;
    self->turn.time = zero;
    self->fade.end = 1.5f;
    self->fade.curve = func_0057F644;
    self->fade.time = least(zero, length);
    self->turn.end = 12.566369f;
    self->turn.duration = turnLength;
    self->turn.curve = func_0057F644;
    self->fade.duration = length;
    self->turn.value = zero;
    self->turn.start = zero;
    void *scene = self->view->link->scene;
    self->turn.time = least(zero, turnLength);
    func_002464B0(scene, func_00246370(), one, 3.0f);
    if (!self->owner->body->silent) {
        Name name = D_0070C740;
        func_00362178(&name);
    }
}
}
