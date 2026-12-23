#pragma interface
#include "common.h"

extern "C" void func_0010A360(void *) throw();
extern "C" void func_0010ACA8(void *) throw();
extern "C" void func_0010B334(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void EntityHandle_destruct(void *) throw();
extern "C" void func_00443348(void *) throw();
extern "C" void func_00474E54(void *) throw();
extern "C" void func_00275BC4(void *) throw();
extern "C" void func_0010B094(void *, int) throw();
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
    virtual void j2();
    virtual void j3();
    virtual void j4();
    virtual void j5();
    virtual void j6();
};

struct Interface12C {
    virtual void k0();
};

struct boss_Red : boss_bossBase, Interface124, Interface128, Interface12C {
    virtual ~boss_Red();
    virtual void c0();
    virtual void c1();
    virtual void c2();
};

boss_Red::~boss_Red() {
    boss_Red *self = this;
    void *p = *(void **)((unsigned char *)self + 0x5F0);
    if (p != 0) { func_00474E54(p); operator delete(p); }
    *(void **)((unsigned char *)self + 0x5F0) = 0;
    p = *(void **)((unsigned char *)self + 0x590);
    if (p != 0) { func_00275BC4(p); operator delete(p); }
    func_0010ACA8((unsigned char *)self + 0x1B0);
    func_0010B094((unsigned char *)self + 0x460, 0);
    *(void **)((unsigned char *)self + 0x590) = 0;
    EntityHandle_destruct((unsigned char *)self + 0x1440);
    EntityHandle_destruct((unsigned char *)self + 0x13E8);
    *(void **)((unsigned char *)self + 0x1380) = D_006A3280;
    func_00443348((unsigned char *)self + 0x800);
    *(void **)((unsigned char *)self + 0x7E0) = D_006A3280;
    *(void **)((unsigned char *)self + 0x790) = D_006A3280;
    *(void **)((unsigned char *)self + 0x740) = D_006A3280;
    *(void **)((unsigned char *)self + 0x6F0) = D_006A3280;
    *(void **)((unsigned char *)self + 0x6A0) = D_006A3280;
    func_0010A360((unsigned char *)self + 0x680);
    *(void **)((unsigned char *)self + 0x600) = D_006A3280;
    func_0010CE28((unsigned char *)self + 0x470);
    func_0010CE28((unsigned char *)self + 0x380);
    func_0010CE28((unsigned char *)self + 0x2A0);
    func_0010CE28((unsigned char *)self + 0x1C0);
    func_0010B334((unsigned char *)self + 0x1A8);
    *(void **)((unsigned char *)self + 0x130) = D_006A32A8;
}
