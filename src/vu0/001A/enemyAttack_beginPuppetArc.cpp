/* matching device: -mvu0-use-vf1-vf31 keeps the position in a VU register. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si zw, xy;
    /* matching device: the last ppacw selects only the low word of each scalar. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: use the same packing for the X and Y pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    /* matching device: rotate the new W into the high pair and retain X and Y. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"((v4si)v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* Layouts inferred from the position load and the two range initializers. */
struct Src { u8 pad[0x40]; v4sf pos; };
struct Range { u8 pad[0x14]; };
struct Obj {
    Src *src;
    u8 pad4[0xC];
    v4sf base;
    u128 target;
    u128 eye;
    Range r40;
    Range r54;
    u8 flag;
    u8 pad69[3];
    s32 state;
};

extern "C" void SpeedCurve_set(Range *, f32, f32, f32);

/* Prepares a puppet arc from its current position, lowering the starting point by the specified height for reversed
 * motion. */
extern "C" void enemyAttack_beginPuppetArc(Obj *self, Src *src, bool flag, f32 x, f32 h)
{
    f32 down = -h;
    v4sf p = src->pos;
    /* matching device: store the original position before the optional offset. */
    asm("sqc2 %1,%0" : "=m"(self->base) : "j"(p));
    /* matching device: wait for the vector store and height transfer, passing flag through unchanged. */
    asm("sw %2,%0" : "=m"(self->src), "+r"(flag) : "r"(src), "r"(down), "m"(self->base));
    self->flag = flag;
    if (flag) {
        self->base = __builtin_mips5900_vadd(15, p, (v4sf)MakeVec4(0.0f, down, 0.0f, 0.0f), p);
    }

    f32 one = 1.0f;
    u128 v = SetW((u128)self->base, one);
    f32 distance = 200.0f;
    self->target = v;
    self->eye = v;
    SpeedCurve_set(&self->r40, x, distance, distance);
    SpeedCurve_set(&self->r54, h + h, 100.0f, 1.0f);
    self->state = 0;
}
