#pragma interface
#include "common.h"

extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" void func_0023F9A0(void *) throw();
extern "C" char D_006A3280[];
extern "C" void func_00275BC4(void *) throw();
extern "C" void func_00103F8C(void *, s32) throw();
extern "C" char D_006A3298[];
extern "C" char D_006A32A8[];

struct Item500 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item500() throw();
    unsigned char reserved_4[0xDC];
};

struct Item260 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item260() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_bossBase {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual ~boss_bossBase();
    unsigned char reserved_4[0x120];
};

struct Interface124 {
    virtual void i0();
};

struct boss_GoliacHead : boss_bossBase, Interface124 {
    virtual ~boss_GoliacHead();
};

boss_GoliacHead::~boss_GoliacHead() {
    boss_GoliacHead *self = this;
    void *owned = *(void **)((unsigned char *)self + 0x1CC);
    if (owned) { func_00275BC4(owned); operator delete(owned); }
    owned = *(void **)((unsigned char *)self + 0x1D0);
    if (owned) { func_00275BC4(owned); operator delete(owned); }
    func_00103F8C(self, *(s32 *)((unsigned char *)self + 0x1D4));
    *(void **)((unsigned char *)self + 0xEA0) = D_006A3298;
    *(void **)((unsigned char *)self + 0xE80) = D_006A3280;
    func_0010D608((unsigned char *)self + 0xE00);
    func_0010D608((unsigned char *)self + 0xD80);
    func_0010D608((unsigned char *)self + 0xD00);
    func_0010D608((unsigned char *)self + 0xC80);
    func_0010D608((unsigned char *)self + 0xC00);
    func_0010CE28((unsigned char *)self + 0xB20);
    func_0010CE28((unsigned char *)self + 0xA40);
    func_0010CE28((unsigned char *)self + 0x960);
    func_0010CE28((unsigned char *)self + 0x880);
    func_0010CE28((unsigned char *)self + 0x7A0);
    if ((Item500 *)((unsigned char *)self + 0x500) != 0) {
        Item500 *e = (Item500 *)((unsigned char *)self + 0x500) + 3;
    top0:
        if ((Item500 *)((unsigned char *)self + 0x500) != e) {
            e--;
            e->~Item500();
            goto top0;
        }
    }
    if ((Item260 *)((unsigned char *)self + 0x260) != 0) {
        Item260 *e = (Item260 *)((unsigned char *)self + 0x260) + 3;
    top1:
        if ((Item260 *)((unsigned char *)self + 0x260) != e) {
            e--;
            e->~Item260();
            goto top1;
        }
    }
    *(void **)((unsigned char *)self + 0x1E0) = D_006A32A8;
    func_0023F9A0((unsigned char *)self + 0x178);
}
