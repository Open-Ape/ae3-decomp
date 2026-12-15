#include "common.h"

struct Name {
    u128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};

struct Obj;

extern "C" {
void func_00513204(Obj *, const Name *) throw();
}

struct Obj {
    u8 data[0x60];
    Obj(const Name *n) throw() { func_00513204(this, n); }
};

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct PtrVec;
extern "C" void func_00510E40(PtrVec *, Obj **, Obj *const &);

struct PtrVec {
    Obj **begin;
    Obj **end;
    Obj **cap;
    void push_back(Obj *const &x)
    {
        if (end != cap) {
            new (end) Obj *(x);
            ++end;
        } else {
            func_00510E40(this, end, x);
        }
    }
};

struct Mgr {
    u8 pad[0x98];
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
        func_00510E40(v, e, x);
    }
}

extern "C" void func_00266AAC(const Name *src)
{
    Name n = *src;
    Mgr *m = D_006496D8;
    Obj *x = (Obj *)operator new(0x60);
    PtrVec *v = &m->list;
    func_00513204(x, &n);
    Push(m, v, (Obj *)x);
}
