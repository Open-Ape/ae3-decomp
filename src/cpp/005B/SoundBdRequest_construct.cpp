#include "common.h"

inline void *operator new(unsigned int, void *p) { return p; }

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;
extern "C" char D_007151E0[];
extern "C" s32 D_006981DC;
extern "C" unsigned int strlen(const char *);

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
};
struct Str;
extern "C" Str *string_assignCharsN(Str *a, const char *s, unsigned int n) throw();
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
};

struct Obj {
    Str s0;
    Str s4;
    s32 i8;
    Str sC;
    Str s10;
    s32 i14;
    s32 i18;
    s32 i1C;
    Str s20;
    s32 i24;
    s32 i28;
};

/* Makes an empty request for a file with samples and gives it the next number. */
extern "C" void SoundBdRequest_construct(Obj *self)
{
    new (&self->s0) Str;
    new (&self->s4) Str;
    new (&self->sC) Str;
    new (&self->s10) Str;
    new (&self->s20) Str;
    self->i8 = 0;
    self->i14 = 0;
    self->i18 = 0;
    self->i1C = 0;
    self->s20 = D_007151E0;
    self->i24 = D_006981DC++;
    self->i28 = 0;
}
