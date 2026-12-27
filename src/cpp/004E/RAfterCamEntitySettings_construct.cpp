#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    Name n20;
    Name n40;
    f32 f60;
    f32 f64;
    u8 pad68[8];
    u128 v70;
    u128 v80;
};

/* Start values for the settings of a camera that follows a path: blends of one second, eye and target 20 units up. */
extern "C" void RAfterCamEntitySettings_construct(Obj *self)
{
    Name z;

    self->n40 = z;
    self->n20 = z;
    self->n0 = z;
    f32 one = 1.0f;
    f32 zero = 0.0f;
    /* matching device: keep 20 in t7 until the shared xy pair is packed. */
    register f32 twenty asm("t7") = 20.0f;

    self->f64 = one;
    self->f60 = one;
    /* matching device: hold the shared xy pair in t5 and reuse t7 for zw. */
    register v4si xy asm("t5");
    register v4si zw asm("t7");
    /* matching device: pack the low words of the two scalar inputs. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(twenty), "r"(zero));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(one), "r"(zero));
    /* matching device: keep xy available across both vector stores. */
    asm("" : "+r"(xy));
    self->v70 = (u128)__builtin_mips5900_ppacw(zw, xy);
    /* matching device: reuse the register holding zero in t6 for the second zw pair. */
    register v4si pair asm("t6");
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(one), "r"(one));
    self->v80 = (u128)__builtin_mips5900_ppacw(pair, xy);
}
