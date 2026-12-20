#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Lane {
    v4si *v;
    s32 index;
};

static inline v4si set_lane(v4si vec, int n, s32 bits)
{
    v2di mask = (v2di)(u128)0xFFFFFFFF;
    v2di word;

    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(bits), "r"(mask));
    /* matching device: rotate the word and mask into the same lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - n * 4));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (v4si)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)vec, mask), word);
}

/* Offsets inferred from the packed position and the two scalar loads. */
struct Obj {
    u8 pad[0xC0];
    v4si pos;
    u8 gap[0x40];
    f32 start, end;
};

static inline f32 get_lane(v4si vec, int n)
{
    v4si t;
    f32 f;
    /* matching device: shift the selected lane into the low word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(n * 4), "r"(vec));
    /* matching device: copy the low word to a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

extern "C" void func_0016D790(Obj *o, f32 t)
{
    v4si p = o->pos;
    union { f32 f; s32 i; } value;

    Lane src, dst;
    t /= o->end - o->start;
    src.v = &p;
    src.index = 2;
    value.f = get_lane(*src.v, src.index) + t;
    dst = src;
    o->pos = set_lane(*dst.v, dst.index, value.i);
}
