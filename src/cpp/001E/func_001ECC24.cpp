#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw pack helper (retail inline asm, as src/cpp/001E/func_001E4A64.cpp) */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Fade_001ECC24 {
    v4si color;
    u8 pad10[0x38 - 0x10];
    s32 state;
    f32 t;
};

struct Owner_001ECC24 {
    Fade_001ECC24 *fade;
};

extern "C" void func_001ECC24(Owner_001ECC24 *o)
{
    Fade_001ECC24 *p = o->fade;
    switch (p->state) {
    case 0:
        p->state = 1;
        p->t = -0.5f;
    case 1:
        p->t += 0.3f;
        if (1.0f < p->t) {
            p->t = 1.0f;
            p->state = 2;
        }
        p->color = Vec4(p->t, p->t, 1.0f, 1.0f);
        break;
    case 2:
        p->color = Vec4(p->t, p->t, 1.0f, 1.0f);
        break;
    }
}
