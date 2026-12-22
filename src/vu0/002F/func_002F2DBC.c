/* matching device: folder flags -Os -G0 -mvu0-use-vf1-vf31 preserve the EE instruction order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
#endif
s32 func_0037052C(s32);
void *func_0028EB48(void *, s32, s32);
s32 func_003704E8(s32);
void func_001E7510(void *, Words);

void func_002F2DBC(u8 *self, u8 small)
{
    Vec offset;
    if (small)
#ifdef VERSION_SCPS_15096
        offset = (Vec)Pack(0.015625f, 7.0f / D_00649DC4, 0, 0);
#else
        offset = (Vec)Pack(0.015625f, 0.015624999068677425f, 0, 0);
#endif
    else
        offset = (Vec)Pack(2, 2, 0, 0);
    s32 i;
    for (i = 0; i < 2; ++i) {
        s32 *slot = (s32 *)(self + 0xCB8) + i;
        if (func_0037052C(*slot) & 0xFF) {
            u8 *entry = func_0028EB48(self + 0x23C, i + 18, 0);
            Vec pos = (Vec)Pack(FIELD(f32, entry, 16), FIELD(f32, entry, 20), 0, 0);
            /* matching device: keep the position in t7 before the vector add. */
            register Words packed asm("t7") = (Words)pos;
            /* matching device: retain the packed word until the VU transfer. */
            __asm__("" : "+r"(packed));
            Vec sum = (Vec)packed;
            /* matching device: add in place so the sum stays in vf1. */
            __asm__("vadd.xyzw %0,%0,%1" : "+j"(sum) : "j"(offset));
            Words result = (Words)sum;
            func_001E7510((void *)func_003704E8(*slot), result);
        }
    }
}
