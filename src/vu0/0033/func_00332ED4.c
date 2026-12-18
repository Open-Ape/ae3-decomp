/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef s128 Words;
typedef long long Halves __attribute__((vector_size(16)));

typedef struct {
    Words point, detail;
    s32 field20, field24, index;
    u8 hit;
} Trace;

void func_0029023C(Trace *, Words, Words, s32, s32, u8);
Words func_003336D0(void *);
s32 func_00344A38(void *, s32);
extern const f32 D_0070E008; /* Distance threshold, 9.0f. */

static inline Words WithHeight(Words point, s32 height)
{
    Words xy;
    /* matching device: interleave the height bits with X before joining ZW. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(point));
    Halves zw = __builtin_mips5900_pcpyud((Halves)point, (Halves)point);
    return (Words)__builtin_mips5900_pcpyld(zw, (Halves)xy);
}

static inline Words Pair(s32 x, s32 y)
{
    Words pair;
    /* matching device: pack the low scalar words in GPRs. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

/* Height is the bit pattern of the Y coordinate. */
static inline Vec Offset(Words zw, s32 height)
{
    Words xy = Pair(0, height);
    Words result;
    /* matching device: combine XY and ZW without a store. */
    __asm__("ppacw %0,%1,%2" : "=r"(result) : "r"(zw), "r"(xy));
    return (Vec)result;
}

static inline f32 FirstLane(Vec v)
{
    union { s32 bits; f32 value; } x;
    /* matching device: extract X via a word shift before moving to the FPU. */
    __asm__("sll %0,%1,0" : "=r"(x.bits) : "r"((s128)v));
    return x.value;
}

void func_00332ED4(void *self)
{
    Trace trace;

    if (M2C_FIELD(self, f32 *, 0xB8) >= 1.0f) {
        s32 active = 0;
        void *other = M2C_FIELD(M2C_FIELD(self, void **, 0xB0), void **, 0x40);
        Words point = M2C_FIELD(other, Words *, 0x20);
        Words target = WithHeight(point, M2C_FIELD(other, s32 *, 0x5C));
        Vec origin = (Vec)func_003336D0(self);
        Words delta = (Words) __builtin_mips5900_vsub(15, (Vec)target, origin, (Vec)target);
        Words square = (Words) __builtin_mips5900_vmul(15, (Vec)delta, (Vec)delta, (Vec)delta);
        Vec xy = __builtin_mips5900_vaddbc(11, (Vec)square, (Vec)square, 2, (Vec)square);
        Vec xyz = __builtin_mips5900_vaddbc(15, xy, xy, 4, xy);
        f32 sum = FirstLane(xyz);
        f32 distance;
        /* matching device: form the threshold address in t5 between the
           scalar transfer and the two latency slots before sqrt.s. */
        register const f32 *limit asm("t5");
        __asm__("la %0,%1" : "=r"(limit) : "i"(&D_0070E008), "f"(sum));
        __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(distance) : "f"(sum), "r"(limit) : "memory");

        if (distance < *limit)
            active = 1;
        if (distance < 20.0f) {
            Words zw = Pair(0, 0);
            Vec start = Offset(zw, 0x41200000); /* 10.0f */
            /* matching device: overwrite the offset on the first add. */
            __asm__("vadd.xyzw %0,%1,%0" : "+j"(start) : "j"((Vec)target));
            Words from = (Words)start;
            Vec pos = (Vec)func_003336D0(self);
            Vec end = __builtin_mips5900_vadd(15, pos, Offset(zw, 0x40A00000), pos); /* 5.0f */
            func_0029023C(&trace, from, (Words)end, 0, 0, 0);
            active = trace.hit ? 1 : active;
        }
        if (active)
            func_00344A38(other, M2C_FIELD(self, s32 *, 0xB4));
    }
}
