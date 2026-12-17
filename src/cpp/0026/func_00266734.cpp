#include "common.h"

struct Obj;

extern "C" {
void func_00264680(Obj *, const void *, const void *) throw();
}

struct Obj {
    u8 data[0x90];
};

struct PtrVec;
extern "C" void func_00510B88(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;
};

struct Mgr {
    u8 pad[0x74];
    PtrVec list;
};

extern "C" Mgr *D_006496D8;

static inline void Push(Mgr *m, PtrVec *v, Obj *const &x)
{
    Obj **e = m->list.end;
    if (e != m->list.cap) {
        if (e != 0)
            *e = x;
        m->list.end = e + 1;
    } else {
        func_00510B88(v, e, x);
    }
}

extern "C" void func_00266734(const void *first, const void *second)
{
    Mgr *m = D_006496D8;
    Obj *x = (Obj *)operator new(0x90);
    func_00264680(x, first, second);
    /* matching device: preserve the register used for v. */
    register PtrVec *v asm("s0") = &m->list;
    /* matching device: constrain the lifetime of v. */
    __asm__ volatile("" : "+r"(v));
    Obj *tmp;
    PtrVec *list = v;
    /* matching device: form the address of the stack copy in a2 after setting up the receiver. */
    register Obj **slot asm("a2") = &tmp;
    tmp = x;

    Push(m, list, *slot);
}
