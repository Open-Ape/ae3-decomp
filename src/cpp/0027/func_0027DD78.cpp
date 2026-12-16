#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack lane pairs with ppacw. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

struct B_0027DD78 {
    void *vtable;
    v4si position, velocity, scale, size, minimum, maximum;
    s32 lifetime;
    B_0027DD78();
};
extern char D_006AF718[];

B_0027DD78::B_0027DD78()
{
    vtable = D_006AF718;
    position = (v4si)(u128)0;
    size = MakeVec4(300, 300, 300, 0);
    lifetime = 100;
    velocity = MakeVec4(0.0001f, -0.0f, 0, 0);
    scale = MakeVec4(50, 25, 0, 0);
    minimum = MakeVec4(1000000, 1000000, 1000000, 0);
    maximum = MakeVec4(-1000000, -1000000, -1000000, 0);
}
