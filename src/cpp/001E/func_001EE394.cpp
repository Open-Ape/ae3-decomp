#include "common.h"

struct Name { u128 a, b; };
struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refcopy() { ref++; return (char *)(this + 1); } };
struct String { char *p; };
struct Holder { String s; bool flag; };

extern "C" {
extern char D_006AD688[];
extern char D_006DC398[];
extern Rep D_00772900;
Name Octaword_fromText(const char *s) throw();
void *func_0041B800(s32 size) throw();
void func_00626C70(Alloc *a) throw();
}
inline Alloc::~Alloc() throw() { func_00626C70(this); }

static inline void init_string(String *s)
{
    Alloc a;
    s->p = D_00772900.refcopy();
}

struct Obj {
    void *vt;
    Holder *h;
    s32 pad[2];
    Name name;
};



extern "C" void func_001EE394(Obj *self)
{
    Holder *h;

    self->vt = D_006AD688;
    self->name = Octaword_fromText(D_006DC398);
    h = (Holder *)func_0041B800(8);
    init_string(&h->s);
    h->flag = false;
    self->h = h;
}
