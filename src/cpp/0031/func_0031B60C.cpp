// func_0031B60C and func_0031B6B8: constructor (base-object and complete-object copies) of a table that owns an
// array of `count` entries of 0x160 bytes. (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
typedef unsigned int size_t;

void *operator new[](size_t);

extern "C" {
extern f32 D_00635484;
extern f32 D_00697000;
extern void func_0031AC84(f32);
}

struct B_0031AF2C {
    u8 pad000[0x160];
    B_0031AF2C() throw();
};

struct EntryArray {
    B_0031AF2C *entries;
    EntryArray() {}
    void operator=(B_0031AF2C *p) { entries = p; }
};

struct B_0031B60C {
    s32 f00;
    s32 count;
    EntryArray entries;
    f32 f0C;
    u8 f10;
    B_0031B60C(s32 n);
    B_0031AF2C *Allocate(s32 n)
    {
        B_0031AF2C *p = new B_0031AF2C[n];
        f10 = 0;
        return p;
    }
};

B_0031B60C::B_0031B60C(s32 n) : f00(0), count(n)
{
    entries = Allocate(n);
    func_0031AC84(D_00635484);
    f0C = D_00697000;
}
