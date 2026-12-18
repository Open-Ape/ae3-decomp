/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls for the retail instruction sequence. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline f32 LengthX(Vec v)
{
    f32 x, result;
    /* matching device: read the low lane of the sum of squares. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    /* matching device: retain the two delay slots before the EE square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

void func_0032F1B0(void *, f32, f32);
void func_0020AF68(void *);
u128 func_0032DDF4(void *, s32, f32);
void func_003563C8(void *, u128, f32, f32);
void func_0026B524(s32, s32);

void func_0032F288(u8 *self)
{
    if (--FIELD(s32, self, 0x3A0) > 0) {
        func_0032F1B0(self, 0.95f, 0.9f);
    } else if (self[0x378]) {
        u8 *slot = (u8 *)(FIELD(u32, self, 0x358) * 4 + FIELD(u32, self, 0x58));
        u8 *child = FIELD(u8 *, slot, 0x3C);
        if (child) {
            void ***item = FIELD(void ***, child, 0x5C);
            if (item) {
                ((void (*)(void *))(*item)[1])(item);
                FIELD(void ***, child, 0x5C) = 0;
            }
            func_0020AF68(child);
            FIELD(u8 *, slot, 0x3C) = 0;
        }
    } else {
        u128 target = func_0032DDF4(FIELD(void *, self, 0x58), FIELD(s32, self, 0x358), 1.0f);
        func_003563C8(self + 0x60, target, 0.95f, 0.95f);
        func_0026B524(**(s32 **)(FIELD(u8 *, self, 0x5C) + 4), 10);
        u128 point = SetY(FIELD(u128, self, 0x70), FIELD(f32, self, 0xAC));
        Vec v = Sub((Vec)target, (Vec)point);
        Vec d = __builtin_mips5900_vmul(15, v, v, v);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        if (LengthX(d) < 8.0f)
            FIELD(s32, self, 0x354) = 1;
    }
}
