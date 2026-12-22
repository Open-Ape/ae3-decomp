/* matching device: -Os -G0 -mno-check-zero-division omits the extra trap after the remainder operation. */
#include "common.h"

extern u8 D_00698E48;
f32 func_0036F548(void *, f32, f32);

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random(f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one __asm__("vf0");
    register VuFloats r __asm__("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * high;
}
#endif

void func_00332610(s32 *self)
{
    u8 delay[6][2] = { {200, 100}, {2, 2}, {1, 1}, {2, 3}, {1, 1}, {2, 4} };
    if ((u32)self[1] < 7 && self[2] < 7) {
        if (--self[3] <= 0) {
            self[4] = (self[4] + 1) % 6;
            s32 base = delay[self[4]][0];
#ifdef VERSION_SCPS_15096
            f32 r = Random(1.0f);
#else
            f32 r = func_0036F548(&D_00698E48, 0.0f, 1.0f);
#endif
            self[3] = base + (s32)(r * (delay[self[4]][1] + 1));
        }
        self[2] = self[4] + 1;
    }
}
