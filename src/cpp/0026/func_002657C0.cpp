#include "common.h"

struct Obj;
struct PtrVec;
extern "C" void func_00512B7C(Obj *, int, int, int);
extern "C" void func_00510884(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;

};

struct Mgr {
    u8 pad[0x80];
    PtrVec list;
};



static inline void Push(Mgr *m, PtrVec *v, Obj *const &x)
{
    Obj **e = m->list.end;
    if (e != m->list.cap) {
        if (e != 0)
            *e = x;
        ++m->list.end;
    } else {
        func_00510884(v, e, x);
    }
}



extern Mgr *D_006496D8;

extern "C" void func_002657C0(int a, int b, int c)
{
    Mgr *m = D_006496D8;
    PtrVec *v = &m->list;
    if (m) {
        Obj *x = (Obj *)operator new(0x80);
        func_00512B7C(x, a, b, c);
        Push(m, v, (Obj *)x);
    }
}
