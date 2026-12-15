#include "common.h"

extern "C" void func_005142F4(s32 *, s32 *, s32) throw();
extern "C" void func_005143C8(s32 **, s32 **) throw();
extern "C" void func_005143A8(s32 *, s32) throw();

struct Alloc_00267658 {
    Alloc_00267658() {}
    Alloc_00267658(const Alloc_00267658 &) {}
    ~Alloc_00267658() {}
};

static inline void Swap(s32 *&a, s32 *&b)
{
    s32 *t = a;
    a = b;
    b = t;
}

struct Vec_00267658 {
    s32 *b;
    s32 *e;
    s32 *c;
    Vec_00267658(const Alloc_00267658 & = Alloc_00267658()) : b(0), e(0), c(0) {}
    ~Vec_00267658() { func_005143A8(b, c - b); }
    void swap(Vec_00267658 &o)
    {
        Swap(b, o.b);
        Swap(e, o.e);
        func_005143C8(&c, &o.c);
    }
};

extern Vec_00267658 D_006496E0;

extern "C" void func_00267658(void)
{
    func_005142F4(D_006496E0.b, D_006496E0.e, 0);
    Vec_00267658().swap(D_006496E0);
}
