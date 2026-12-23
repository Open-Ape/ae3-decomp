/* matching device: disable early scheduling and expensive optimizations to keep the conditional calls separate. */
#include "common.h"
#include "m2c_macros.h"
void func_0033449C(void *);
s32 func_003439A0(void *, int);
void func_00345570(void *, f32);
void func_003455A4(void *, f32, f32);
extern f32 D_00635488;
extern void *D_00697CF4;

/* matching device: use the EE floating-point maximum. */
static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: use the EE floating-point minimum. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: negate the positive limit in the FPU instead of loading a second literal. */
static inline f32 negate(f32 value)
{
    return -value;
}

s32 func_0059A088(void *self)
{
    f32 value;
    f32 scale;
    s32 mode;
    void *owner = M2C_FIELD(self, void **, 0x20);
    M2C_FIELD(owner, s32 *, 0x244) = 0;
    M2C_FIELD(owner, s32 *, 0x240) = 0;
    value = minimum(maximum(M2C_FIELD(owner, f32 *, 0x24C) - M2C_FIELD(D_00697CF4, f32 *, 0x78), negate(24.0f)), 24.0f);
    M2C_FIELD(owner, f32 *, 0x250) = value;
    M2C_FIELD(owner, f32 *, 0x24C) = value;
    M2C_FIELD(owner, f32 *, 0x254) = value;

    s32 ok = func_003439A0(owner, 2);
    /* matching device: prepare the fallback argument in the branch delay slot. */
    register void *actor asm("a0") = owner;
    if (ok) {
        mode = M2C_FIELD(self, s32 *, 0x34);
        if (mode == 0)
            scale = M2C_FIELD(D_00697CF4, f32 *, 0x88);
        else if (mode == 2)
            scale = M2C_FIELD(D_00697CF4, f32 *, 0x8C);
        else
            scale = M2C_FIELD(D_00697CF4, f32 *, 0x90);
        func_003455A4(owner, M2C_FIELD(D_00697CF4, f32 *, 0x94), scale);
    } else {
        func_00345570(actor, 0.96f);
    }
    M2C_FIELD(self, f32 *, 0x38) += D_00635488;
    func_0033449C(owner);
    return 0;
}
