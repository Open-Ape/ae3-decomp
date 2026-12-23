/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls keep the VU operations and the final call. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack lane pairs with ppacw. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4si v;
};

struct Params {
    u8 pad[0x1A4];
    f32 f1A4;
};

/* Offsets inferred from the vector copies and model calls. */
struct Obj {
    u8 pad00[0x30];
    Vec q30;
    u8 pad40[0x20];
    Vec q60;
    u8 pad70[0x20];
    Params *params;
    u8 pad94[0x1C];
    v4sf m[4];
    u8 padF0[8];
    s32 model;
};

extern "C" {
void func_00285EEC(v4si, Obj *, f32, f32);
void func_00276234(s32, Vec *);
void func_00276538(s32, v4sf);
void func_00278014(s32);

void func_004F9DA0(Obj *self) {
    v4sf p, t, r;

    /* matching device: keep the saved receiver live. */
    register Obj *saved asm("s0");
    asm("move %0,%1" : "=r"(saved) : "r"(self));
    /* matching device: retain the position address across the first call. */
    register Vec *pos asm("s1") = &saved->q60;
    /* matching device: load through the input after saving the receiver. */
    asm("" : "+r"(self) : "r"(saved));
    v4si q = self->q60.v;
    /* matching device: keep the address separate from the quadword. */
    asm("" : "+r"(pos));
    saved->q30.v = q;
    func_00285EEC(q, saved, saved->params->f1A4, 50.0f);
    func_00276234(saved->model, pos);
    p = (v4sf)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    t = __builtin_mips5900_vmulbc(15, saved->m[0], p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, saved->m[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, saved->m[2], p, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, saved->m[3], p, 8, p);
    func_00276538(saved->model, r);
    func_00278014(saved->model);
}
}
