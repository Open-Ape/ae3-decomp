#include "common.h"

struct Slot { u16 x, y; };

extern "C" {
s32 func_001651E4(Slot *);
void func_00165220(Slot *);
void func_00284118(s32);
void func_00284138(f32);
void func_003214CC(void **);
void func_00345370(void *);
void func_00351358(void *);
extern u8 D_006B1BC0[], D_006B2200[];
}

struct B_0058EA24 {
    u8 pad4[0x1C];
    void *owner;
    u8 pad24[0x3C];
    Slot a, b;
    void *member;
    virtual void key();
    virtual ~B_0058EA24();
};

B_0058EA24::~B_0058EA24()
{
    Slot *first = &a;
    if (func_001651E4(first))
        func_00165220(first);
    Slot *second = &b;
    if (func_001651E4(second))
        func_00165220(second);
    func_00345370(owner);
    func_00284138(1.0f);
    func_00284118(128);
    member = D_006B2200;
    func_003214CC(&member);
    *(void **)this = D_006B1BC0;
    func_00351358(this);
}
