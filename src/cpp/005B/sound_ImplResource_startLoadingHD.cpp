#include "common.h"

typedef unsigned int size_t;
extern "C" size_t strlen(const char *);

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider { char *p; };
extern "C" void string_Alloc_hider_construct(Hider *h, char *p, const Alloc &a) throw();
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void string_Alloc_hider_destruct(Hider *h) throw();

struct StrBase {
    Hider h;
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
};

struct Str;
extern "C" {
void string_construct(Str *s) throw();
void string_destruct(Str *s) throw();
void string_constructWithCString(Str *s, const char *str, const Alloc &a) throw();
Str *string_assignCharsN(StrBase *s, const char *str, size_t n) throw();
Str *string_assign(StrBase *s, const StrBase &o) throw();
void string_constructCopy(StrBase *s, const StrBase &o) throw();
}

struct Str : StrBase {
    Str() { string_construct(this); }
    Str(const Str &o) { string_constructCopy(this, o); }
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    ~Str() { string_destruct(this); }
    Str &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
    Str &operator=(const Str &o) { string_assign(this, o); return *this; }
};

struct LStr : StrBase {
    LStr() { string_Alloc_hider_construct(&h, D_00772900.refcopy(), Alloc()); }
    ~LStr() { string_Rep_M_dispose(rep(), get_allocator()); string_Alloc_hider_destruct(&h); }
};

extern "C" Str string_concat_StringAndCString(const StrBase &a, const char *b) throw();
extern "C" Str string_concat(const StrBase &a, const StrBase &b) throw();
extern "C" void *operator_new(size_t n) throw();

inline void *operator new(size_t, void *p) { return p; }

extern "C" char D_00713CA8[];
extern "C" char D_00713CF0[];
extern "C" char D_00713CF8[];

struct Item;
extern "C" void SoundHdLoader_setNameFromPath(Item *p) throw();

struct CStr : StrBase {
    CStr(const StrBase &o) { string_constructCopy(this, o); }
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
        SoundHdLoader_setNameFromPath(this);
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

/* Begins to load the header file of the set in the background, where allocHD would load it at once. */
extern "C" void sound_ImplResource_startLoadingHD(Self *self)
{
    Names n;
    n.c = D_00713CA8;
    {
        Str t = string_concat_StringAndCString(n.c, D_00713CF0);
        n.b = string_concat(string_concat(t, self->name), Str(D_00713CF8));
        /* matching device: keep the two saved string addresses distinct until t is destroyed. */
        asm volatile("");
    }
    self->item = new (operator_new(sizeof(Item))) Item(n.a, n.b, n.c);
}
