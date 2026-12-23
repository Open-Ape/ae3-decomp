#include "common.h"

typedef struct { s32 a; s32 b; } Pair;

extern s8 D_0072D420;

typedef struct {
    s32 a;
    s32 b;
    u8 flag;
} Obj2;
extern Obj2 D_007725E0;

void func_00428B80(void (*)());
void func_00247384();
void Octaword_fromText(void *, void *);
Pair *func_0036D6F4(void *, void *);
void func_00505B90(void *);

static inline Obj2 *get(void) {
    if (!D_0072D420) {
        Obj2 *q = &D_007725E0;
        func_00505B90(&q->a);
        func_00505B90(&q->b);
        D_0072D420 = 1;
        q->flag = 0;
        func_00428B80(func_00247384);
    }
    return &D_007725E0;
}

s32 func_00246F88(void *arg0, s32 arg1) {
    u8 sp[0x20];
    Pair *p;
    Obj2 *o = get();

    Octaword_fromText(sp, arg0);
    p = func_0036D6F4(&o->b, sp) ?: func_0036D6F4(&o->a, sp);
    return p ? p->b : 0;
}
