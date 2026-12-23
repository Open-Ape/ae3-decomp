#include "common.h"

typedef struct Mat {
    f32 r[4][4];
} __attribute__((aligned(16))) Mat;

typedef struct Obj {
    u8 pad0[0x20];
    Mat m;
    s32 a60;
    u8 b64[4];
    s32 c68;
    s32 pad6C;
    s32 d70;
} Obj;

typedef struct Arg {
    s32 a;
    s32 d;
    s32 b;
    s32 c;
    void *z0;
    s32 z1;
} Arg;

void func_00103528(Arg *arg, s32 a1, Mat *m, s32 c);

void func_002459E8(Obj *p, s32 a1)
{
    Arg s = { p->a60, p->d70, (s32)p->b64, p->c68, 0, 0 };
    s32 unused[4];
    Mat m = p->m;

    func_00103528(&s, a1, &m, p->c68);
}
