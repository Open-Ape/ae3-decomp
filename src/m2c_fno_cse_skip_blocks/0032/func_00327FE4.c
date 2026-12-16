/* matching device: -fno-cse-skip-blocks preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pack the replacement Y lane in the low doubleword. */
static inline v4si SetY(v4si v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

/* matching device: read the low word after rotating Y into it. */
static inline f32 GetY(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(__builtin_mips5900_prot3w(v)));
    return f;
}

typedef struct {
    u8 pad0[0x20];
    v4si pos;
    u8 pad30[0x2C];
    f32 height;
} Model;

typedef struct {
    u8 pad0[0x6C];
    Model *model;
    u8 pad70[0x18];
    v4si *target;
    u8 pad8C[0x38];
    f32 speed;
    u8 padC8[4];
    u8 useModel;
    u8 padCD[3];
    v4si goal;
} Obj;

void func_00327FE4(Obj *o) {
    v4si *g = &o->goal;
    v4si v = *o->target;
    Model *m = o->model;
    /* matching device: hold the result vector in t7. */
    register v4si r asm("t7");
    o->speed *= 0.9f;
    r = v;
    if (o->useModel)
        r = SetY(v, GetY(SetY(m->pos, m->height)));
    /* matching device: constrain the lifetime of r. */
    __asm__("" : "+r"(r));
    *g = r;
}
