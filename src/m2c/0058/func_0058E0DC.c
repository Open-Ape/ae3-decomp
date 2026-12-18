#include "common.h"
#include "m2c_macros.h"

u32 func_0031AE0C(void *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54(s32, s32, void *);
extern const f32 D_00635484;
extern void *D_00697154;
extern s32 D_0070B8E8;
typedef f32 (*Curve)(f32);
f32 func_003317FC(f32);
f32 func_0057F63C(f32);

/* matching device: the EE minimum is a single instruction. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void func_0058E0DC(void *self)
{
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 zero;
    void *owner;
    void *effect;

    owner = M2C_FIELD(self, void **, 0x20);
    func_0031AE0C(sp + 0x30, 1.0f, 2.0f, 35.0f);
    func_00350F54((s32)sp, (s32)&D_0070B8E8, sp + 0x30);
    effect = func_0031AF8C(func_00344DA0(owner), sp, 4, 1.0f);
    M2C_FIELD(self, _Bool *, 0x16D) = 0;
    M2C_FIELD(M2C_FIELD(effect, void **, 0x140), s32 *, 0x40) = 1;
    M2C_FIELD(self, _Bool *, 0x16C) = 0;
    M2C_FIELD(self, _Bool *, 0x16E) = 0;
    M2C_FIELD(owner, s32 *, 0x8B8) = 0;
    M2C_FIELD(self, _Bool *, 0x16F) = 0;
    M2C_FIELD(self, f32 *, 0x174) = 0.0f;
    zero = M2C_FIELD(self, f32 *, 0x174);
    M2C_FIELD(self, f32 *, 0x17C) = zero;
    M2C_FIELD(D_00697154, _Bool *, 0x100) = 1;
    M2C_FIELD(self, s32 *, 0x170) = 0;
    M2C_FIELD(self, f32 *, 0x194) = zero;
    M2C_FIELD(self, f32 *, 0x1A8) = 1.0f;
    /* matching device: schedule the zero stores after 1.0f and retain the first reset. */
    __asm__("swc1 %1,%0" : "=m"(M2C_FIELD(self, f32 *, 0x1A0)) : "f"(zero));
    __asm__("swc1 %1,%0" : "=m"(M2C_FIELD(self, f32 *, 0x1A4))
            : "f"(zero), "m"(M2C_FIELD(self, f32 *, 0x194)));
    M2C_FIELD(self, s32 *, 0x178) = (s32) (D_00635484 * 8.499998f * 0.016666666f);
    M2C_FIELD(self, f32 *, 0x190) = 2.0943947f;
    M2C_FIELD(self, Curve *, 0x184) = &func_003317FC;
    M2C_FIELD(self, f32 *, 0x188) = -2.4434605f;
    M2C_FIELD(self, f32 *, 0x17C) = minimum(zero, 0.4f);
    M2C_FIELD(self, f32 *, 0x18C) = -2.4434605f;
    /* matching device: give the second minimum its own register and order its store. */
    {
        register f32 limit asm("$f5") = minimum(zero, 0.35f);
        __asm__("" : "+f"(limit) : "m"(M2C_FIELD(self, f32 *, 0x194)));
        __asm__("swc1 %1,%0" : "=m"(M2C_FIELD(self, f32 *, 0x194)) : "f"(limit) : "memory");
    }
    M2C_FIELD(self, Curve *, 0x19C) = &func_0057F63C;
    {
        f32 value = 0.4f;
        /* matching device: keep the value in a register before the store. */
        __asm__("" : "+f"(value));
        M2C_FIELD(self, f32 *, 0x180) = value;
    }

    M2C_FIELD(self, f32 *, 0x198) = 0.35f;
    /* matching device: sequence this field access. */
    __asm__ volatile("" : : "m"(M2C_FIELD(self, f32 *, 0x198)) : "memory");
}
