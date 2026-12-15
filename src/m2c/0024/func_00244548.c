#include "common.h"

typedef struct Elem Elem;
typedef struct {
    u8 pad[0x24];
    void (*fn)(Elem *);
} ElemVtbl;
struct Elem {
    ElemVtbl *vt;
    u8 pad[0x7C];
};

typedef struct {
    Elem *begin;
    Elem *end;
    u8 pad8[4];
    u8 x0c[4];
} Vec;

typedef struct {
    s32 a, b, c, d;
} Dims;

extern void func_0023993C(void *);

void func_00244548(Vec **self)
{
    Elem *p;
    for (p = (*self)->begin; p != (*self)->end; p++) {
        Dims d;
        p->vt->fn(p);
        d.a = 0x30;
        d.b = 0x70;
        d.c = 0x80;
        d.d = 0x40;
    }
    {
        Vec *v = *self;
        v->end = v->begin;
        func_0023993C(v->x0c);
    }
}
