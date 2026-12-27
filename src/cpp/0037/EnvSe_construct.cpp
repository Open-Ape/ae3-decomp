#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the x and y components as a pair of words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: use the same packing for the upper two components. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4si v;
    Vec(v4si x) : v(x) {}
};

struct Obj {
    Vec a, b, c, d;
    v4si e;
    s32 mode;
    f32 scale;
    u8 pad58[8];
    bool on;
    f32 range;
    bool done;
};

extern "C" void EnvSe_restart(Obj *);

/* Start values of a sound of the surroundings: plays once, interval 1 second, random part 10 seconds, switched on. */
extern "C" void EnvSe_construct(Obj *o)
{
    Vec z[2] = { Vec((v4si)(u128)0), Vec((v4si)(u128)0) };
    o->e = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    o->done = 0;
    o->mode = 1;
    o->c = z[0];
    o->d = z[1];
    o->scale = 1.0f;
    o->on = 1;
    o->range = 10.0f;
    o->a = z[0];
    /* matching device: delay the last vector store to the call. */
    while (0) {}
    o->b = z[1];
    EnvSe_restart(o);
}
