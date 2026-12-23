#pragma interface
#include "common.h"

extern "C" void func_0010A360(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010D608(void *) throw();
extern "C" void func_00443348(void *) throw();
extern "C" char D_006A3280[];
extern "C" char D_006A32A8[];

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
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual ~boss_bossBase();
    unsigned char reserved_4[0x120];
};

struct Interface124 {
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual void i5();
    virtual void i6();
    virtual void i7();
    virtual void i8();
};

struct Interface128 {
    virtual void j0();
    virtual void j1();
};

struct Interface12C {
    virtual void k0();
};

struct boss_Blue2 : boss_bossBase, Interface124, Interface128, Interface12C {
    virtual ~boss_Blue2();
};

boss_Blue2::~boss_Blue2() {
    boss_Blue2 *self = this;
    *(void **)((unsigned char *)self + 0xDB4) = D_006A3280;
    func_0010A360((unsigned char *)self + 0xB00);
    func_00443348((unsigned char *)self + 0xAC0);
    func_0010D608((unsigned char *)self + 0xA40);
    func_0010D608((unsigned char *)self + 0x9C0);
    func_0010D608((unsigned char *)self + 0x940);
    func_0010D608((unsigned char *)self + 0x8C0);
    func_0010D608((unsigned char *)self + 0x840);
    func_0010D608((unsigned char *)self + 0x7C0);
    func_0010D608((unsigned char *)self + 0x740);
    func_0010D608((unsigned char *)self + 0x6C0);
    func_0010D608((unsigned char *)self + 0x640);
    func_0010CE28((unsigned char *)self + 0x560);
    func_0010CE28((unsigned char *)self + 0x480);
    func_0010CE28((unsigned char *)self + 0x380);
    func_0010CE28((unsigned char *)self + 0x2A0);
    func_0010CE28((unsigned char *)self + 0x1C0);
    *(void **)((unsigned char *)self + 0x150) = D_006A32A8;
}
