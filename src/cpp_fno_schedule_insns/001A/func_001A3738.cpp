#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Vec {
    v4si q;
    Vec() {}
    Vec(v4si a) : q(a) {}
    Vec(const Vec &o) : q(o.q) {}
};
struct O { u8 pad[0x40]; v4si q40; v4si q50; };
struct S {
    u8 pad[0x10];
    O *h10;
    u8 pad14[0x640];
    u8 h654[0x1C];
    /* matching device: volatile flags and -fno-schedule-insns keep the first store ahead of the second constant. */
    volatile bool h670;
    volatile bool h671;
    u8 pad672[0x1A];
    void *h68C;
};

extern "C" {
extern u8 D_006354E9;
extern u8 D_006354E0;
v4si func_00235940(void *, v4si);
}
extern "C" void func_00184520(void *, Vec, Vec, v4si *);

extern "C" s32 func_001A3738(S *s)
{
    void *d = s->h654;
    bool f = false;
    Vec v;
    if (D_006354E9 != 0) {
        f = D_006354E0 == 0;
    }
    O *o = s->h10;
    v4si pos = o->q40;
    s->h670 = f;
    s->h671 = true;
    v.q = func_00235940(s->h68C, pos);
    func_00184520(d, s->h10->q40, s->h10->q50, &v.q);
    return 0;
}
