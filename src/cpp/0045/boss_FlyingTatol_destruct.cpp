#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_00103F8C(void *, s32) throw();

struct Item4B0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item4B0() throw();
    unsigned char reserved_4[0xDC];
};

struct Item130 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item130() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_FlyingTatol {
    virtual ~boss_FlyingTatol();
    unsigned char raw[1];
};

boss_FlyingTatol::~boss_FlyingTatol() {
    boss_FlyingTatol *self = this;
    func_00103F8C(self, *(s32 *)((unsigned char *)self + 0x12C));
    if ((Item4B0 *)((unsigned char *)self + 0x4B0) != 0) {
        Item4B0 *e = (Item4B0 *)((unsigned char *)self + 0x4B0) + 4;
    top0:
        if ((Item4B0 *)((unsigned char *)self + 0x4B0) != e) {
            e--;
            e->~Item4B0();
            goto top0;
        }
    }
    if ((Item130 *)((unsigned char *)self + 0x130) != 0) {
        Item130 *e = (Item130 *)((unsigned char *)self + 0x130) + 4;
    top1:
        if ((Item130 *)((unsigned char *)self + 0x130) != e) {
            e--;
            e->~Item130();
            goto top1;
        }
    }
    boss_bossBase_destruct_base(self);
}
