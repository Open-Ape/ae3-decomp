#include "common.h"

namespace {

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Roles inferred from the position, direction, sound and state accesses. */
struct Body {
    u8 pad[0x20];
    Vec position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    s128 direction;
    u8 padF0[0x3D0 - 0xF0];
    Body *sound;
};
struct Target {
    u8 pad[0x80];
    u128 position;
    u8 pad90[0xBC - 0x90];
    f32 height;
    u8 padC0[0x3AC - 0xC0];
    s32 mode;
};
struct Timer {
    void (**methods)(Timer *);
    f32 limit;
    s32 count;
    f32 *values;
};
struct Data {
    u8 pad[0x40];
    Timer timer;

    void reset(f32 limit)
    {
        timer.limit = limit;
        timer.methods[1](&timer);
    }
};
struct State {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Data *data;
    s32 (State::*next)();
    f32 elapsed;
    u32 count;
};

static inline Vec setY(Vec v, f32 y)
{
    u128 xy;
    /* matching device: insert Y without changing X or extending the scalar to 128 bits. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0.w supplies the numerator 1 for the reciprocal square root. */
    register Vec one asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(one, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

}

extern "C" {
void func_00345570(Body *, f32);
u128 func_0047DACC(u128, f32);
/* This call also supplies the angular rate in f12. */
void func_00355A50(s128 *, Vec, f32);
void func_0032BD54(Target *, u8);
void func_00349B50(Body **, const char *);
s32 func_00351630(Timer *);
s32 func_00351218(State *);
f32 func_0034522C(Body *);
void *func_0033CD88(Body *, s32);
extern Target *D_00697174;
extern s32 (State::*const D_0070CAC0)();
extern const char D_0070C5C0[];
extern f32 D_00635488;
}

/* matching device: -fno-optimize-sibling-calls keeps both state changes on the shared return path. */
extern "C" s32 func_00591E4C(State *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    func_00345570(body, zero);
    if (D_00697174) {
        f32 height = D_00697174->height;
        Vec target = (Vec)func_0047DACC(D_00697174->position, height);
        Vec origin = setY(body->position, body->height);
        Vec delta = __builtin_mips5900_vsub(15, target, origin, origin);
        Vec direction = normalize(setY(delta, zero));
        func_00355A50(&body->direction, direction, 8.377579f);

        if (D_00697174->mode == 1) {
            func_0032BD54(D_00697174, 1);
            self->data->reset(zero);
        }
        Timer *timer = &self->data->timer;
        if (!(self->count & 15))
            func_00349B50(&body->sound, D_0070C5C0);
        ++self->count;
        if (func_00351630(timer) >= 0) {
            self->next = D_0070CAC0;
            return func_00351218(self);
        }

        if (func_0034522C(body) > zero)
            self->elapsed = zero;
        else
            self->elapsed += D_00635488;
        if (self->elapsed >= 0.1f) {
            if (D_00697174 && D_00697174->mode == 3)
                func_0032BD54(D_00697174, 0);
            self->data->reset(0.0f);
        } else {
            return 0;
        }
    }
    return (s32)func_0033CD88(body, 8);
}
