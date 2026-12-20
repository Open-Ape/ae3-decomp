/* matching device: enable VU0 for the position sum. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));
extern "C" u128 func_0047DACC(u128, f32);

/* matching device: replace the W lane while preserving the other lanes. */
static inline u128 SetW(u128 pos, f32 w)
{
    Words packed;
    /* matching device: pack Z and the new W for the upper doubleword. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(w), "r"(pos));
    packed = __builtin_mips5900_prot3w(packed);
    return (u128)__builtin_mips5900_pcpyld((Double)packed, (Double)pos);
}

/* The sum is a 128-bit integer that the vector add reads and writes; the counter of the for loop is its own
   variable (C++ scope), which decides the saved registers. */
extern "C" s32 func_0032E164(u8 *self, u128 *out)
{
    u128 sum = 0;
    s32 count = 0;
    for (s32 i = 0; i < 2; i++) {
        u8 *item = FIELD(u8 *, self, 60 + i * 4);
        if (item && FIELD(s32, item, 852) == 3) {
            f32 height = FIELD(f32, item, 172);
            Vec pos = (Vec)func_0047DACC(FIELD(u128, item, 112), height);
            sum = (u128)__builtin_mips5900_vadd(15, (Vec)sum, pos, pos);
            count++;
        }
    }
    if (count >= 2) {
        Vec avg = __builtin_mips5900_vmulf(15, (Vec)sum, 0.5f, (Vec)sum);
        *out = SetW((u128)avg, 1.0f);
        return 1;
    }
    return 0;
}
