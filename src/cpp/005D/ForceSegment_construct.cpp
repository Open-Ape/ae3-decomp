#include "common.h"

#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));

/* Layout inferred from the vector and scalar store offsets. */
struct Obj_5DC05C {
    u128 f0;
    u128 f10;
    u128 f20;
    u128 f30;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    s32 f58;
    u8 pad5C[4];
    u8 m[0x40];
    u128 fA0;
};

extern "C" {
void Matrix_construct(void *);
void ForceSegment_construct(Obj_5DC05C *p);
}

/* Sets a segment of a wind or current to its defaults: 10 units wide and high, 1 long, length factor 1.3. */
void ForceSegment_construct(Obj_5DC05C *p)
{
    p->f44 = 1.3f;
    Matrix_construct(p->m);
    p->f50 = 0.0f;
    p->f58 = 0;
    f32 one = 1.0f;
    u128 ones = (u128)m2c_ee_vec4_bits(one, one, one, one);
    f32 z = p->f50;
    /* matching device: hold the replicated vector separately. */
    __asm__("" : "+r"(ones));
    /* matching device: pack the two pairs in t5 and t7. */
    register v4si zw asm("t5");
    register v4si xy asm("t7");
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(one), "r"(z));
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(z), "r"(zw));
    register u128 point asm("t5");
    __asm__("ppacw %0,%1,%2" : "=r"(point) : "r"(zw), "r"(xy));
    p->f0 = ones;
    p->f48 = 10.0f;
    p->f40 = one;
    p->fA0 = point;
    p->f30 = ones;

    /* matching device: isolate the third vector store between the two groups of defaults. */
    __asm__ volatile("" ::: "memory");
    p->f20 = ones;
    /* matching device: defer the last two scalar defaults until after f20. */
    __asm__ volatile("" ::: "memory");
    p->f4C = 10.0f;
    p->f54 = one;
    p->f10 = ones;
}
