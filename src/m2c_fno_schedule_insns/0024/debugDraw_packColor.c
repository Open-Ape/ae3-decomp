/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: extract the low word for conversion in the FPU. */
static inline f32 LaneX(u128 v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

/* Packs a color of four floats from 0 to 255 into one 32-bit number, red in the lowest byte. Nobody calls it. */
s32 debugDraw_packColor(u128 c) {
    u128 hi = (u128)__builtin_mips5900_pcpyud((v2di)c, (v2di)(__int128_t)0);
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(hi));
    f32 z = LaneX(hi);
    f32 w = LaneX((u128)__builtin_mips5900_prot3w((v4si)hi));
    s32 iw = w;
    f32 x = LaneX(c);
    f32 y = LaneX((u128)__builtin_mips5900_prot3w((v4si)c));
    /* matching device: preserve the register used for iz. */
    register s32 iz asm("t7") = z;
    /* matching device: constrain the lifetime of iz. */
    __asm__("" : "+r"(iz));
    s32 iy = y;
    s32 ix = x;
    return ix | (iw << 24) | ((iz << 16) | (iy << 8));
}
