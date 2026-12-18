#include "common.h"
#include "m2c_macros.h"

f32 func_0034522C(void *);
extern f32 D_006971E8;

/* matching device: max.s */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: min.s */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: truncate the quotient without moving it to an integer register. */
static inline f32 Truncate(f32 x)
{
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    return x;
}


/* The 2 pi wrap suggests that +0x90 is an angle and +0x94 its step. */
void func_00334258(void *self) {
    f32 speed;
    f32 current;
    f32 angle;
    f32 step;
    void *owner = M2C_FIELD(self, void **, 0x6C);
    if (M2C_FIELD(self, u8 *, 0xC4) && func_0034522C(owner) > 0.0f)
        step = 0.03490658f;
    else
        step = -0.013962632f;
    speed = Min(Max(M2C_FIELD(self, f32 *, 0x94) + step, 0.0f), D_006971E8);
    angle = M2C_FIELD(self, f32 *, 0x90) + speed;
    M2C_FIELD(self, f32 *, 0x94) = speed;
    M2C_FIELD(self, f32 *, 0x90) = angle - Truncate(angle / 6.2831855f) * 6.2831855f;
    if (M2C_FIELD(self, u8 *, 0xC4) == 0) {
        M2C_FIELD(self, f32 *, 0x98) = 0.2f;
    }
    current = M2C_FIELD(self, f32 *, 0x9C);
    M2C_FIELD(self, u8 *, 0xC4) = 0;
    M2C_FIELD(self, f32 *, 0x9C) = current + (M2C_FIELD(self, f32 *, 0x98) - current) * 0.2f;
}
