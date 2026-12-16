#include "common.h"

struct Obj;
struct PtrVec;
extern "C" void func_005129B8(Obj *, int, int, int);
extern "C" void func_00510728(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;

};

struct Mgr {
    u8 pad[0x68];
    PtrVec list;
};

static inline void Push(Mgr *m, PtrVec *v, Obj *const &x)
{
    Obj **e = m->list.end;
    if (e != m->list.cap) {
        if (e != 0)
            *e = x;
        /* matching device: reload the end pointer after storing a new element. */
        __asm__("" : "+m"(m->list.end));
        ++m->list.end;
    } else {
        func_00510728(v, e, x);
    }
}

extern Mgr *D_006496D8;

extern "C" int func_002655F0(int a, int b, int c)
{
    Mgr *m = D_006496D8;
    PtrVec *v = &m->list;
    if (m) {
        Obj *x = (Obj *)operator new(0x90);
        func_005129B8(x, a, b, c);
        Push(m, v, (Obj *)x);
        return (m->list.end - m->list.begin) - 1;
    }
    return -1;
}
