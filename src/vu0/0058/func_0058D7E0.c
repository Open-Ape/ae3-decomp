/* matching device: -mvu0-use-vf1-vf31 selects the VU subtraction instructions. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* The input and output fields are inferred from their load and store offsets. */
typedef struct {
    u8 pad[0x20];
    s32 *owner;
    u8 pad24[0x30];
    f32 angleOffset, unused, value5C, value60, value64;
} Input;
typedef struct {
    u8 pad[0x180];
    f32 x, y, spare[2], angle0, angle1, angle2;
    u8 pad19C[0x68];
    f32 a, b, c, d, e, f, g, h, i, j, k;
} Output;

typedef struct { void *vt; s32 value; } State;
State *func_003467DC(s32 *);
f32 func_00328FE4(f32, f32);
f32 func_00329BEC(f32, f32);

static inline f32 Low(s128 v)
{
    f32 x;
    /* matching device: read the low vector word */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Trunc(f32 x)
{
    /* matching device: truncate in the FPU */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(x) : "f"(x));
    return x;
}

/* matching device: share the input loads but leave both angle calls direct. */
static inline s128 setup(Input *self, Output *out)
{
    register Vec unit asm("vf0"); /* matching device: VU0 constant */
    Vec zero, v;
    State *owner;
    s128 neg;

    out->h = self->value60;
    out->b = 0.1f;
    out->c = 0.4f;
    out->e = 0.1f;
    out->f = 0.4f;
    out->i = 0.3f;
    out->d = out->a + self->value64;
    f32 value = self->value5C;
    s32 *input = self->owner;
    out->k = 0.5f;
    out->j = value;
    owner = func_003467DC(input);
    v = ((Vec (**)(State *))owner->vt)[3](owner);
    zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    neg = (s128)__builtin_mips5900_vsub(15, zero, v, v);
    return neg;
}

/* matching device: inline the same signed wrap and store sequence in both paths. */
static inline void setAngle(Output *out, f32 a)
{
    f32 result;
    if (a < 0.0f) {
        a -= 3.1415927f;
        a -= Trunc(a / 6.2831855f) * 6.2831855f;
        /* matching device: keep the final addition on the negative branch. */
        __asm__ volatile("");
        result = a + 3.1415927f;
    } else {
        a += 3.1415927f;
        a -= Trunc(a / 6.2831855f) * 6.2831855f;
        result = a - 3.1415927f;
    }
    out->angle0 = result;
    out->angle2 = result;
    out->y = 0.0f;
    out->angle1 = result;
    out->x = 0.0f;
}

void func_0058D7E0(Input *self, Output *out)
{
    s128 neg = setup(self, out);
    f32 a = func_00328FE4(Low(m2c_ee_pcpyud(neg, 0)), Low(neg));
    setAngle(out, a + self->angleOffset);
}

void func_00590F28(Input *self, Output *out)
{
    s128 neg = setup(self, out);
    f32 a = func_00329BEC(Low(m2c_ee_pcpyud(neg, 0)), Low(neg));
    setAngle(out, a + self->angleOffset);
}
