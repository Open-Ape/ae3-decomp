#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_00103F8C(void *, s32) throw();
extern "C" void func_0010B334(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" char D_006A32A8[];

struct Item520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item520() throw();
    unsigned char reserved_4[0xDC];
};

struct Item1A0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item1A0() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_FTDEMO {
    virtual ~boss_FTDEMO();
    unsigned char raw[1];
};

boss_FTDEMO::~boss_FTDEMO() {
    boss_FTDEMO *self = this;
    func_00103F8C(self, *(s32 *)((unsigned char *)self + 0x194));
    func_0010D608((unsigned char *)self + 0xDA0);
    func_0010D608((unsigned char *)self + 0xD20);
    func_0010D608((unsigned char *)self + 0xCA0);
    func_0010D608((unsigned char *)self + 0xC20);
    func_0010D608((unsigned char *)self + 0xBA0);
    func_0010D608((unsigned char *)self + 0xB20);
    func_0010D608((unsigned char *)self + 0xAA0);
    func_0010D608((unsigned char *)self + 0xA20);
    func_0010D608((unsigned char *)self + 0x9A0);
    func_0010D608((unsigned char *)self + 0x920);
    func_0010D608((unsigned char *)self + 0x8A0);
    if ((Item520 *)((unsigned char *)self + 0x520) != 0) {
        Item520 *e = (Item520 *)((unsigned char *)self + 0x520) + 4;
    top0:
        if ((Item520 *)((unsigned char *)self + 0x520) != e) {
            e--;
            e->~Item520();
            goto top0;
        }
    }
    if ((Item1A0 *)((unsigned char *)self + 0x1A0) != 0) {
        Item1A0 *e = (Item1A0 *)((unsigned char *)self + 0x1A0) + 4;
    top1:
        if ((Item1A0 *)((unsigned char *)self + 0x1A0) != e) {
            e--;
            e->~Item1A0();
            goto top1;
        }
    }
    func_0010B334((unsigned char *)self + 0x198);
    *(void **)((unsigned char *)self + 0x130) = D_006A32A8;
    boss_bossBase_destruct_base(self);
}
