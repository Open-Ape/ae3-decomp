/* matching device: enable VU0 registers for both vector scales. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
extern f32 D_00635484;
extern const char D_0070D0E0[];
void func_00353C74(void *);
void func_00349B50(void *, const char *);
f32 func_003318A0(void *, f32);
f32 func_00331948(f32 *);

static inline s128 flatten(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert a float in the second vector lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)xy);
}

s32 func_005956A0(u8 *self)
{
    f32 *timer;
    u8 *part;
    /* matching device: derive both pointers before the incoming register is reused. */
    __asm__("addiu %0,%2,416\n\taddiu %1,%2,64"
            : "=&r"(timer), "=r"(part) : "r"(self));
    u8 *actor = M2C_FIELD(self, u8 **, 0x20);
    if (--M2C_FIELD(self, s32 *, 0x1C0) == 0) {
        M2C_FIELD(self, s32 *, 0x1C0) = (s32)(D_00635484 * 8.499998f * 0.016666666f);
        func_00353C74(part);
        /* matching device: start forming the name address before clearing the byte. */
        const char *name;
        __asm__ volatile("lui %0,%%hi(%1)" : "=r"(name) : "i"(D_0070D0E0));
        __asm__ volatile("sb $0,%0" : "=m"(self[0x98]));
        M2C_FIELD(self, s32 *, 0x9C) = 0;
        __asm__("addiu %0,%0,%%lo(%1)" : "+r"(name) : "i"(D_0070D0E0));
        func_00349B50(actor + 0x3D0, name);
        /* matching device: limit scheduling across this statement. */
        __asm__ volatile("" ::: "memory");
    }
    if (func_003318A0(timer, M2C_FIELD(self, f32 *, 0x1A0)) < 1.0f) {
        f32 scale = func_00331948(timer);
        Vec delta = M2C_FIELD(self, Vec *, 0x190);
        delta = __builtin_mips5900_vmulf(15, delta, scale, delta);
        delta = __builtin_mips5900_vmulf(15, delta, M2C_FIELD(actor, f32 *, 0x464), delta);
        f32 zero = 0;
        s128 flat = flatten((s128)delta, zero);
        M2C_FIELD(actor, f32 *, 0x204) = zero;
        M2C_FIELD(actor, f32 *, 0x200) = zero;
        M2C_FIELD(actor, s128 *, 0x210) = flat;
        M2C_FIELD(actor, s128 *, 0x230) = flat;
        M2C_FIELD(actor, s128 *, 0x220) = flat;
    }
    return 0;
}
