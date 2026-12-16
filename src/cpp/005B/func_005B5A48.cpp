#include "common.h"

typedef unsigned int size_t;
extern "C" size_t strlen(const char *);

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void func_00626C70(Alloc *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider { char *p; };
extern "C" void func_00626F38(Hider *h, char *p, const Alloc &a) throw();
extern "C" void func_00626D48(Rep *r, const Alloc &a) throw();
extern "C" void func_0049C148(Hider *h) throw();

struct StrBase {
    Hider h;
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
};

struct Str;
extern "C" {
void func_00626F40(Str *s) throw();
void func_006271F8(Str *s) throw();
void func_00627128(Str *s, const char *str, const Alloc &a) throw();
Str *func_00627248(StrBase *s, const char *str, size_t n) throw();
Str *func_00627718(StrBase *s, const StrBase &o) throw();
void func_00626FB0(StrBase *s, const StrBase &o) throw();
}

struct Str : StrBase {
    Str() { func_00626F40(this); }
    Str(const Str &o) { func_00626FB0(this, o); }
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, a); }
    ~Str() { func_006271F8(this); }
    Str &operator=(const char *s) { func_00627248(this, s, strlen(s)); return *this; }
    Str &operator=(const Str &o) { func_00627718(this, o); return *this; }
};

struct LStr : StrBase {
    LStr() { func_00626F38(&h, D_00772900.refcopy(), Alloc()); }
    ~LStr() { func_00626D48(rep(), get_allocator()); func_0049C148(&h); }
};

extern "C" Str func_005B5F38(const StrBase &a, const char *b) throw();
extern "C" Str func_0049BF08(const StrBase &a, const StrBase &b) throw();
extern "C" void *func_0041B800(size_t n) throw();

inline void *operator new(size_t, void *p) { return p; }

extern "C" char D_00713CA8[];
extern "C" char D_00713CF0[];
extern "C" char D_00713CF8[];

struct Item;
extern "C" void func_005B5F84(Item *p) throw();

struct CStr : StrBase {
    CStr(const StrBase &o) { func_00626FB0(this, o); }
};

struct Item {
    CStr a;
    CStr b;
    CStr c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    Item(const StrBase &x, const StrBase &y, const StrBase &z) : a(x), b(y), c(z), d(1), e(0), f(0), g(0)
    {
        func_005B5F84(this);
    }
};

struct Names {
    LStr a;
    Str b;
    Str c;
};

struct Self {
    StrBase name;
    u8 pad[0x4C];
    Item *item;
};

extern "C" void func_005B5A48(Self *self)
{
    Names n;
    n.c = D_00713CA8;
    {
        Str t = func_005B5F38(n.c, D_00713CF0);
        n.b = func_0049BF08(func_0049BF08(t, self->name), Str(D_00713CF8));
        /* matching device: keep the two saved string addresses distinct until t is destroyed. */
        asm volatile("");
    }
    self->item = new (func_0041B800(sizeof(Item))) Item(n.a, n.b, n.c);
}
