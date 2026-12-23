// func_0010E5AC and func_0010E670: constructor (base-object and complete-object copies) of the class whose second
// vtable is D_006A3B50; the base class is built by func_00275344 with a Name made from the info's name string.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
};

struct Matrix {
    u128 r[4];
    Matrix() throw();
};

struct Info {
    s32 f00;
    const char *name;
};

struct B_0010E5AC;

extern "C" {
extern char D_006A3B50[];
extern Name Octaword_fromText(const char *) throw();
extern void func_0010E734(B_0010E5AC *) throw();
}

struct B_00275344 {
    u8 pad000[0x176];
    bool f176;
    u8 pad177[9];
    B_00275344(void *owner, v4si a, v4si b, const Name &c, const Name &name) throw();
};

struct B_0010E5AC : B_00275344 {
    Matrix f180;
    void *vtbl1C0;
    u8 pad1C4[8];
    s32 f1CC;
    u8 pad1D0[4];
    Info *info;
    s32 f1D8;
    s32 f1DC;
    B_0010E5AC(void *owner, v4si a, v4si b, const Name &c, Info *i, s32 d);
};

B_0010E5AC::B_0010E5AC(void *owner, v4si a, v4si b, const Name &c, Info *i, s32 d)
    : B_00275344(owner, a, b, c, Octaword_fromText(i->name))
{
    info = i;
    f1D8 = d;
    vtbl1C0 = D_006A3B50;
    f1DC = 0;
    func_0010E734(this);
    f176 = false;
    f1CC = 1;
}
