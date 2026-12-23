#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010D608(void *) throw();

struct Item1020 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Item1020() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_Antenna {
    virtual ~boss_Antenna();
    unsigned char raw[1];
};

boss_Antenna::~boss_Antenna() {
    boss_Antenna *self = this;
    func_0010D608((unsigned char *)self + 0x16E0);
    func_0010D608((unsigned char *)self + 0x1660);
    func_0010D608((unsigned char *)self + 0x15E0);
    func_0010D608((unsigned char *)self + 0x1560);
    func_0010CE28((unsigned char *)self + 0x1480);
    if ((Item1020 *)((unsigned char *)self + 0x1020) != 0) {
        Item1020 *e = (Item1020 *)((unsigned char *)self + 0x1020) + 5;
    top0:
        if ((Item1020 *)((unsigned char *)self + 0x1020) != e) {
            e--;
            e->~Item1020();
            goto top0;
        }
    }
    func_0010CE28((unsigned char *)self + 0xF40);
    func_0010CE28((unsigned char *)self + 0xE60);
    func_0010CE28((unsigned char *)self + 0xD80);
    func_0010CE28((unsigned char *)self + 0xCA0);
    func_0010CE28((unsigned char *)self + 0xBC0);
    func_0010CE28((unsigned char *)self + 0xAE0);
    func_0010CE28((unsigned char *)self + 0xA00);
    func_0010CE28((unsigned char *)self + 0x920);
    func_0010CE28((unsigned char *)self + 0x840);
    func_0010CE28((unsigned char *)self + 0x760);
    func_0010CE28((unsigned char *)self + 0x680);
    func_0010CE28((unsigned char *)self + 0x5A0);
    func_0010CE28((unsigned char *)self + 0x4C0);
    func_0010CE28((unsigned char *)self + 0x3E0);
    func_0010CE28((unsigned char *)self + 0x300);
    func_0010CE28((unsigned char *)self + 0x220);
    func_0010CE28((unsigned char *)self + 0x140);
    boss_bossBase_destruct_base(self);
}
