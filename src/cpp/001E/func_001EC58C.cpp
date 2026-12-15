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

struct Flags_001EC58C {
    u32 vertical : 1;
};

struct Zoom_001EC58C {
    v4si scale;
    u8 pad10[0x10];
    u32 flags;
    u8 pad24[0x38 - 0x24];
    s32 state;
    f32 t;
    bool IsVertical() const { return ((Flags_001EC58C *)&flags)->vertical; }
};

struct Owner_001EC58C {
    Zoom_001EC58C *zoom;
};

extern "C" void func_001EC58C(Owner_001EC58C *o)
{
    Zoom_001EC58C *p = o->zoom;
    switch (p->state) {
    case 0:
        p->state = 1;
        p->t = 5.0f;
    case 1:
        p->t = p->t + (1.0f - p->t) * 0.45454544f;
        if (p->IsVertical()) {
            p->scale = Vec4(p->t, 1.0f / p->t, 0.0f, 0.0f);
        } else {
            p->scale = Vec4(1.0f / p->t, p->t, 0.0f, 0.0f);
        }
        break;
    }
}
