#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Obj {
    void *vt;
    s32 owner;
    Pair pair;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 pad1C;
    u128 f20;
    u128 f30;
    f32 f40;
    s32 pad44[3];
    u128 f50;
    s64 serial;
    s32 pad68[2];
    s32 f70;
    s32 pad74[9];
    s16 f98;
    s16 f9A;
    s32 f9C;
    s32 padA0[2];
    f32 fA8;
} Obj;

extern s64 D_006A2F28;
extern Pair D_00706F10;
extern s32 monkey_FlameProcess_vtable;

void monkey_FlameProcess_construct(Obj *p, s32 owner, s32 f18)
{
    Pair pair = D_00706F10;
    s64 serial = D_006A2F28++;
    f32 zero = 0.0f;
    p->owner = owner;
    p->vt = &monkey_FlameProcess_vtable;
    p->pair.a = pair.a;
    p->f10 = 0;
    p->f14 = 0;
    p->pair.b = pair.b;
    p->f20 = 0;
    p->f30 = 0;
    p->f18 = f18;
    p->f40 = zero;
    p->f50 = 0;
    p->serial = serial;
    p->f70 = 0;
    p->f98 = -1;
    p->f9A = -1;
    p->f9C = 0;
    p->fA8 = zero;
}
