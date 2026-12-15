#include "common.h"

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
extern char D_006DC3D0[];
extern char D_006DC3D8[];
extern char D_006DC3E0[];
extern void *D_006AD6A8[];
void func_00626C70(Alloc *a) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00627FC0(Rep *r, const Alloc *a) throw();
void func_0049C148(String *s) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
};

static inline void destroy_inline(String *s)
{
    Alloc a;
    ((Rep *)s->p - 1)->dispose(&a);
    func_00626C70(&a);
    func_0049C148(s);
}

struct Obj { void **vt; };

extern "C" {
void func_001EF664(void *self, const char *s) throw();
void func_001EF708(void *self, const char *s) throw();
void func_001EF424(void *self) throw();
void func_003583F0(Obj *o, String *s) throw();
void func_00359024(Obj *o) throw();
void *_Znwj(u32) throw();
}

extern "C" void func_001EED4C(void *self)
{
    func_001EF664(self, D_006DC3D0);
    func_001EF708(self, D_006DC3D8);
    func_001EF424(self);
    Obj *o = (Obj *)_Znwj(0x1C);
    {
        String t;
        Alloc a;
        func_00627128(&t, D_006DC3E0, &a);
        func_003583F0(o, &t);
        destroy_inline(&t);
    }
    o->vt = D_006AD6A8;
    func_00359024(o);
}
