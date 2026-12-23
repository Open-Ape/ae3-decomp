#include "common.h"
#include "m2c_macros.h"

void *func_0033CD88(void *, int);
s32 func_00343800(void *);
s32 func_00344E14(u8 *);
void func_00348C24(s32, s32);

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

s32 func_0058AC48(void *self)
{
    f32 value;
    f32 limit = 359.63998f;
    /* matching device: load the positive limit before reading the owner. */
    __asm__ volatile("" : : "f"(limit) : "memory");
    /* matching device: keep a loop boundary between the two literal loads. */
    while (0) {}
    u8 pending;
    f32 low;
    void *owner;
    /* matching device: keep the owner load ahead of the negation. */
    owner = ({
        void *ptr;
        __asm__("lw %0,%1" : "=r"(ptr) : "m"(M2C_FIELD(self, void **, 0x20)));
        ptr;
    });
    /* matching device: tie the negation to the two live object pointers. */
    __asm__("neg.s %0,%1" : "=f"(low) : "f"(limit), "r"(owner), "r"(self) : "memory");

    M2C_FIELD(owner, s32 *, 0x244) = 0;
    value = minimum(maximum(M2C_FIELD(owner, f32 *, 0x24C) + (-20.0f), low), limit);
    M2C_FIELD(owner, f32 *, 0x240) = 0.0f;
    M2C_FIELD(owner, f32 *, 0x24C) = value;
    pending = M2C_FIELD(self, _Bool *, 0x19E);
    M2C_FIELD(owner, f32 *, 0x254) = value;
    M2C_FIELD(owner, f32 *, 0x250) = value;
    if (pending && !func_00343800(owner)) {
        int param = 4;
        /* matching device: prepare the second argument before forming the first. */
        __asm__("" : "+r"(param));
        func_00348C24((s32)(owner + 0x3D0), param);
        M2C_FIELD(self, _Bool *, 0x19E) = 0;
    }
    if (func_00344E14(owner))
        return (s32)func_0033CD88(owner, 8);
    return 0;
}
