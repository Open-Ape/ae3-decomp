#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_00275BC4(void *) throw();
extern "C" void func_0010B334(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" char D_006A32A8[];

struct Item2B0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item2B0() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_StartDemoSP1 {
    virtual ~boss_StartDemoSP1();
    unsigned char raw[1];
};

boss_StartDemoSP1::~boss_StartDemoSP1() {
    boss_StartDemoSP1 *self = this;
    void *owned = *(void **)((unsigned char *)self + 0x124);
    if (owned) { func_00275BC4(owned); operator delete(owned); }
    owned = *(void **)((unsigned char *)self + 0x128);
    if (owned) { func_00275BC4(owned); operator delete(owned); }
    func_0010D608((unsigned char *)self + 0x7B0);
    func_0010D608((unsigned char *)self + 0x730);
    func_0010D608((unsigned char *)self + 0x6B0);
    func_0010D608((unsigned char *)self + 0x630);
    if ((Item2B0 *)((unsigned char *)self + 0x2B0) != 0) {
        Item2B0 *e = (Item2B0 *)((unsigned char *)self + 0x2B0) + 4;
    top0:
        if ((Item2B0 *)((unsigned char *)self + 0x2B0) != e) {
            e--;
            e->~Item2B0();
            goto top0;
        }
    }
    func_0010CE28((unsigned char *)self + 0x1D0);
    func_0010B334((unsigned char *)self + 0x1C0);
    *(void **)((unsigned char *)self + 0x130) = D_006A32A8;
    boss_bossBase_destruct_base(self);
}
