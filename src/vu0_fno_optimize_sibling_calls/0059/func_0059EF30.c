/* matching device: enable VU0 registers and keep the final call before the epilogue. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef struct { void *vt; s32 value; } State;

f32 func_0033645C(f32, f32);
State *func_003467DC(s32 *);
void func_0034FD30(void *, void *);

static inline f32 lane(s128 v)
{
    f32 result;
    /* matching device: read the low vector lane through a general register. */
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 integral(f32 value)
{
    f32 tmp;
    /* matching device: convert to an integer and back without leaving the FPU. */
    __asm__("cvt.w.s %0,%1" : "=f"(tmp) : "f"(value));
    __asm__("cvt.s.w %0,%1" : "=f"(tmp) : "f"(tmp));
    return tmp;
}

void func_0059EF30(void *self, void *out)
{
    f32 result;

    M2C_FIELD(out, f32 *, 0x208) = 0.1f;
    M2C_FIELD(out, f32 *, 0x214) = 0.1f;
    M2C_FIELD(out, f32 *, 0x20C) = 0.4f;
    M2C_FIELD(out, f32 *, 0x218) = 0.4f;
    M2C_FIELD(out, s32 *, 0x21C) &= ~0x40;
    M2C_FIELD(out, f32 *, 0x228) = M2C_FIELD(self, f32 *, 0x5C);
    s32 *input = M2C_FIELD(self, s32 **, 0x20);
    M2C_FIELD(out, f32 *, 0x22C) = 0.5f;

    State *owner = func_003467DC(input);
    Vec direction = ((Vec (**)(State *))owner->vt)[3](owner);
    /* matching device: subtract the fixed VU constant from itself to form zero. */
    register Vec unit asm("vf0");
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    Vec negative = __builtin_mips5900_vsub(15, zero, direction, direction);
    f32 x = lane((s128)negative);
    f32 z = lane((s128)__builtin_mips5900_pcpyud((Pair)negative, (Pair)(s128)0));
    f32 angle = func_0033645C(z, x) + M2C_FIELD(self, f32 *, 0x54);
    if (angle < 0.0f) {
        f32 t = angle - 3.1415927f;
        result = (t - integral(t / 6.2831855f) * 6.2831855f) + 3.1415927f;
    } else {
        f32 t = angle + 3.1415927f;
        result = (t - integral(t / 6.2831855f) * 6.2831855f) - 3.1415927f;
    }
    M2C_FIELD(out, f32 *, 0x190) = result;
    M2C_FIELD(out, f32 *, 0x198) = result;
    M2C_FIELD(out, f32 *, 0x194) = result;
    M2C_FIELD(out, s32 *, 0x184) = 0;
    M2C_FIELD(out, s32 *, 0x180) = 0;
    func_0034FD30(self, out);
}
