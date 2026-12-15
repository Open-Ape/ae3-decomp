/* Create a named entry with an empty sub-list and append it to the manager's entry list. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct Alloc;
struct SubList;
extern "C" {
void func_005123FC(SubList *, const Alloc *) throw();
void func_00512430(Alloc *) throw();
}

struct Alloc {
    u8 data[0x10];
    Alloc() throw() {}
    ~Alloc() throw() { func_00512430(this); }
};

struct SubList {
    u8 data[0x10];
    SubList(const Alloc &a) throw() { func_005123FC(this, &a); }
};

struct C_006AF530 {
    virtual void v0();
    Name name;
    SubList sub;
    C_006AF530(const Name &n) throw() : name(n), sub(Alloc()) {}
};

struct PtrVec;
extern "C" void func_00510CE4(PtrVec *, C_006AF530 **, C_006AF530 *const &);

struct PtrVec {
    C_006AF530 **begin;
    C_006AF530 **end;
    C_006AF530 **cap;
};

struct Mgr {
    u8 pad[0x8C];
    PtrVec list;
};

extern "C" Mgr *D_006496D8;

static inline void Push(Mgr *m, PtrVec *v, C_006AF530 *const &x)
{
    C_006AF530 **e = m->list.end;
    if (e != m->list.cap) {
        if (e != 0)
            *e = x;
        m->list.end = e + 1;
    } else {
        func_00510CE4(v, e, x);
    }
}

extern "C" void func_00266970(const Name *src)
{
    Mgr *m = D_006496D8;
    PtrVec *v = &m->list;
    C_006AF530 *x = new C_006AF530(*src);
    Push(m, v, (C_006AF530 *)x);
}
