#include "common.h"

struct Matrix {
    u128 r[4];
    Matrix();
};

struct Target_0023EEB8 {
    u8 pad0[0x40];
    Matrix m;
};
struct Holder_0023EEB8 {
    u8 pad0[0x2C];
    u8 *p2C;
};
struct Obj_0023EEB8 {
    u8 pad0[8];
    Holder_0023EEB8 *p8;
    bool bC;
    u8 rot[1];
};

extern "C" {
int strcmp(const char *, const char *);
void func_00359BC8(Matrix *, const void *);
extern const char D_006EA4F0[];
void func_0023EEB8(Obj_0023EEB8 *o, const char *name);
}

void func_0023EEB8(Obj_0023EEB8 *o, const char *name)
{
    /* matching device: keep rot in s1 across its uses. */
    register u8 *rot asm("s1") = o->rot;
    __asm__("" : "+r"(rot));
    if (strcmp(name, D_006EA4F0) == 0) {
        Matrix m;
        func_00359BC8(&m, rot);
        Holder_0023EEB8 *h = o->p8;
        o->bC = 0;
        Target_0023EEB8 *t = (Target_0023EEB8 *)(h->p2C - 0x90);
        t->m = m;
    }
}
