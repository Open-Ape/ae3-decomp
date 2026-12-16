#include "common.h"

struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13();
    virtual s32 f14(O **);
};
struct S { u8 pad[0x20]; void *h20; u8 pad2[0x8AC]; O *o; };
struct CB { u8 *vt; S *s; };

extern "C" {
extern u8 D_006AB9B8[];
void func_002771C4(void *, CB *);

s32 func_001A0F70(S *p)
{
    CB cb;
    cb.s = p;
    cb.vt = D_006AB9B8;
    func_002771C4(p->h20, &cb);
    p->o->f14(&p->o);
    return 0;
}
}
