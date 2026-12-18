#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

void func_00285774(s32, s128, s32, s32, f32);
u128 func_0037A948(void);
f32 func_004748AC(s128, s128);

static inline s128 subtract(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;
    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

static inline f32 square_root(f32 x)
{
    f32 result;
    /* matching device: keep the two delay instructions before the EE square root. */
    __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* matching device: enable VU0 registers and keep the last call before the epilogue. */
void func_005ED074(void *self)
{
    if (M2C_FIELD(self, u8 *, 0xC04)) {
        s128 position = M2C_FIELD(self, s128 *, 0x30);
        s128 delta = subtract(position, func_0037A948());
        s32 index = 0;

        if (square_root(func_004748AC(delta, delta)) < 350.0f) {
            do {
                s32 current = index;
                f32 radius = 15.0f;
                void *record;

                /* matching device: stage the radius before calculating the record address. */
                __asm__("" : "+f"(radius));
                /* matching device: use the old index for the address and advance it before the call. */
                __asm__("addu %0,%2,%3\n\taddiu %1,%1,1"
                        : "=r"(record), "+r"(index)
                        : "r"(index * 0x210), "r"(self));
                func_00285774(4, M2C_FIELD(record, s128 *, 0x2F0), (s32)self, current, radius);
            } while (index < 4);
        }
        func_00285774(1, M2C_FIELD(self, s128 *, 0x30), (s32)self, 0, 30.0f);
    }
}
