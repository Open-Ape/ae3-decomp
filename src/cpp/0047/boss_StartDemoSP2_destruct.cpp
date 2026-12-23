#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" void func_00443348(void *) throw();
extern "C" char D_006A3280[];

struct Item180 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item180() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_StartDemoSP2 {
    virtual ~boss_StartDemoSP2();
    unsigned char raw[1];
};

boss_StartDemoSP2::~boss_StartDemoSP2() {
    boss_StartDemoSP2 *self = this;
    func_00443348((unsigned char *)self + 0x7F0);
    *(void **)((unsigned char *)self + 0x7A0) = D_006A3280;
    func_0010D608((unsigned char *)self + 0x720);
    func_0010D608((unsigned char *)self + 0x6A0);
    func_0010D608((unsigned char *)self + 0x620);
    func_0010D608((unsigned char *)self + 0x5A0);
    func_0010D608((unsigned char *)self + 0x520);
    func_0010D608((unsigned char *)self + 0x4A0);
    func_0010D608((unsigned char *)self + 0x420);
    func_0010CE28((unsigned char *)self + 0x340);
    if ((Item180 *)((unsigned char *)self + 0x180) != 0) {
        Item180 *e = (Item180 *)((unsigned char *)self + 0x180) + 2;
    top0:
        if ((Item180 *)((unsigned char *)self + 0x180) != e) {
            e--;
            e->~Item180();
            goto top0;
        }
    }
    boss_bossBase_destruct_base(self);
}
