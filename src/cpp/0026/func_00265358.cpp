#include "common.h"

struct Obj;
struct PtrVec;
extern "C" void func_00260700(Obj *, int, int, int, int);
extern "C" void func_00510264(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;

};

struct Mgr {
    u8 pad[0x20];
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
        func_00510264(v, e, x);
    }
}

extern Mgr *D_006496D8;

extern "C" int func_00265358(int a, int b, int c)
{
    Mgr *m = D_006496D8;
    if (m) {
        int index = m->list.end - m->list.begin;
        Obj *x = (Obj *)operator new(0xC0);
        func_00260700(x, a, b, c, index);
        m = D_006496D8;
        Push(m, &m->list, (Obj *)x);
        return index;
    }
    return -1;
}
