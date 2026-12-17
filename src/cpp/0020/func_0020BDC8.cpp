#include "common.h"

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void Update();
};

struct Iter {
    Obj **p;
    Iter(Obj **q) : p(q) {}
    Obj *operator*() const { return *p; }
    Iter &operator++()
    {
        p++;
        return *this;
    }
    bool operator!=(const Iter &o) const { return p != o.p; }
};

struct Vec {
    Obj **begin_;
    Obj **end_;
    Iter begin() { return Iter(begin_); }
    Iter end() { return Iter(end_); }
};

struct Info {
    u8 pad[0x84];
    f32 x84;
};

extern "C" {
extern Vec D_00647A78;
extern void *D_0064943C;
extern u128 D_00647AF0, D_00647B00, D_00647B10;
extern f32 D_00647B20;
void func_002540E4(void *, u128, u128, u128, f32);
int func_0020BA94(void);
void func_00254094(void *, f32);
}

extern "C" void func_0020BDC8(void)
{
    for (Iter it = D_00647A78.begin(); it != D_00647A78.end(); ++it) {
        (*it)->Update();
        /* matching device: reload the iterator before reading the end pointer. */
        asm("" : "+r"(it.p) : : "memory");
    }
    {
        u128 c = D_00647B10;
        u128 b = D_00647B00;
        u128 a = D_00647AF0;
        func_002540E4(D_0064943C, a, b, c, D_00647B20);
    }
    func_00254094(D_0064943C, ((Info *)func_0020BA94())->x84);
}
