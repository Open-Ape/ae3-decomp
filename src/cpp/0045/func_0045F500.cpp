#pragma interface
#include "common.h"

extern "C" void func_00103CE8(void *) throw();
extern "C" void func_0010B334(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" void func_0020AF68(void *) throw();
extern "C" char D_006A32A8[];

struct Item5B0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item5B0() throw();
    unsigned char reserved_4[0x7C];
};

struct Item1B0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item1B0() throw();
    unsigned char reserved_4[0xDC];
};

struct C_006A40B8 {
    virtual ~C_006A40B8();
    unsigned char raw[1];
};

C_006A40B8::~C_006A40B8() {
    C_006A40B8 *self = this;
    func_0020AF68(self);
    if ((Item5B0 *)((unsigned char *)self + 0x5B0) != 0) {
        Item5B0 *e = (Item5B0 *)((unsigned char *)self + 0x5B0) + 3;
    top0:
        if ((Item5B0 *)((unsigned char *)self + 0x5B0) != e) {
            e--;
            e->~Item5B0();
            goto top0;
        }
    }
    func_0010D608((unsigned char *)self + 0x530);
    if ((Item1B0 *)((unsigned char *)self + 0x1B0) != 0) {
        Item1B0 *e = (Item1B0 *)((unsigned char *)self + 0x1B0) + 4;
    top1:
        if ((Item1B0 *)((unsigned char *)self + 0x1B0) != e) {
            e--;
            e->~Item1B0();
            goto top1;
        }
    }
    func_0010B334((unsigned char *)self + 0x1A4);
    *(void **)((unsigned char *)self + 0x130) = D_006A32A8;
    func_00103CE8(self);
}
