#include "common.h"

struct Group {
    u8 pad0[0x3C];
    void *items[2];
    u8 pad44[2];
    bool f46;
};
struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    u8 pad4[0xBC];
    u128 qC0;
    u8 padD0[0x98];
    Group *group;
};

extern "C" void func_0032EEE4(void *, u128);
extern "C" void func_0032EDF8(void *, s32);
extern "C" void func_0032FA50(Group *);

extern "C" void func_005937A8(Obj *p)
{
    p->f8();
    for (s32 i = 0; i < 2; i++) {
        void *x = p->group->items[i];
        if (x) {
            func_0032EEE4(x, p->qC0);
            func_0032EDF8(x, 1);
        }
    }
    Group *g = p->group;
    g->f46 = true;
    func_0032FA50(g);
}
