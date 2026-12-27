#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack the vector lanes in two pairs with ppacw */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w) {
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
    Name &operator=(const Name &o) {
        /* matching device: separate vector initialization from the name copy. */
        __asm__ volatile("");
        b = o.b;
        a = o.a;
        return *this;
    }
};

struct Obj {
    Name n0;
    u128 v20;
    u128 v30;
    u128 v40;
};

/* Start values of a light of the stage: no name, white, second color 0.1, direction (0.144, 0.951, 0.274). */
/* matching device: enable the VU0 register set for the vector setup. */
extern "C" void LightParam_construct(Obj *self) {
    self->v20 = MakeVec4(1.0f, 1.0f, 1.0f, 1.0f);
    self->v30 = MakeVec4(0.1f, 0.1f, 0.1f, 1.0f);
    self->v40 = MakeVec4(0.144f, 0.951f, 0.274f, 1.0f);
    self->n0 = Name();
}
