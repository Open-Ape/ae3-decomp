#include "common.h"

struct Obj;
struct PtrVec;
extern "C" void func_0050C88C(Obj *, int, int, int);
extern "C" void func_0050C730(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;
};

struct Mgr {
    u8 pad[4];
    PtrVec list;
};

static inline void Push(Mgr *m, PtrVec *v, Obj *const &x)
{
    Obj **e = m->list.end;
    if (e != m->list.cap) {
        if (e != 0)
            *e = x;
        m->list.end = e + 1;
    } else {
        func_0050C730(v, e, x);
    }
}

extern "C" int func_00256384(Mgr **owner, int a, int b, int c)
{
    Mgr *m = *owner;
    Obj *x = (Obj *)operator new(0x90);
    /* matching device: form the vector address after allocation */
    __asm__("" : "+r"(m));
    /* matching device: constrain the lifetime of m. */
    __asm__("" : "+r"(m) : : "memory");
    /* matching device: prepare constructor arguments in call order. */
    register Obj *arg_x asm("a0") = x;
    register int arg_a asm("a1") = a;
    register int arg_c asm("a3") = c;
    asm("" : "+r"(arg_x));
    asm("" : "+r"(arg_a));
    asm("" : "+r"(arg_c));
    PtrVec *v = &m->list;
    func_0050C88C(arg_x, arg_a, b, arg_c);
    Push(m, v, (Obj *)x);
    return m->list.end - m->list.begin - 1;
}
