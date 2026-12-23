#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_0010B334(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" void Entity_kill(void *) throw();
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

struct boss_StartDemo {
    virtual ~boss_StartDemo();
    unsigned char raw[1];
};

boss_StartDemo::~boss_StartDemo() {
    boss_StartDemo *self = this;
    Entity_kill(self);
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
    boss_bossBase_destruct_base(self);
}
