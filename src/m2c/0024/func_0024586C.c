#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct Elem Elem;
typedef struct {
    u8 pad[0x2C];
    void (*fn)(Elem *, v4si);
} ElemVtbl;
struct Elem {
    ElemVtbl *vt;
    u8 pad[0x7C];
};

typedef struct {
    Elem *begin;
    Elem *end;
} Vec;

typedef struct {
    s32 a, b, c, d;
} Dims;

/* matching device: the game's inline Vec4(x, y, z, w), xy pair first */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

void func_0024586C(Vec *self)
{
    v4si v = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
    Elem *p;
    for (p = self->begin; p != self->end; p++) {
        Dims d;
        p->vt->fn(p, v);
        d.a = 0x30;
        d.b = 0x70;
        d.c = 0x80;
        d.d = 0x40;
    }
}
