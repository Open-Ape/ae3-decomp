// func_0049D384: constructor of an object (vtable 0x006A5EC0) built on the named base of func_0049C5CC
// (vtable 0x006A5D90). It holds three flag entries (vtable 0x006A5CD0, default-built, then assigned from
// temporaries named D_006CD7C0/C8/D0 that each point at one byte of the owner block passed in a2 and clear it)
// and one member (vtable 0x006A5EE8, name D_006CD648) keeping the owner block pointer.
// func_0049D05C is the entry destructor. Placeholder class names after their vtables.
// Matching notes: real virtual classes (vtable symbols in config/cpp_symbols.txt) so the entry
// vtable address is shared in s7; the out-of-line calls must be throw() so the body is one scheduling block;
// the entry copies and the link owner are written as members of the outer object (this-relative addressing,
// an inlined Entry::operator= would keep &e[i] in a register); the four entry flags are u8, not bool.
#include "common.h"

struct Name { u128 a, b; };
struct Owner { s32 f0; u8 b4, b5, b6; };

extern "C" {
extern char D_006CD608[];
extern char D_006CD648[];
extern char D_006CD7C0[];
extern char D_006CD7C8[];
extern char D_006CD7D0[];
Name Octaword_fromText(const char *s) throw();
}

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

struct C_006A5D90 {
    Name name;
    bool b30;
    s32 f34;
    C_006A5D90() : name(Octaword_fromText(D_006CD608))
    {
        b30 = 0;
        f34 = 0;
    }
    C_006A5D90(const Name &n) throw();
    virtual ~C_006A5D90() throw();
};

struct C_006A5CD0 : C_006A5D90 {
    u8 *flag;
    u8 c3C, c3D, c3E, c3F;
    C_006A5CD0() {}
    C_006A5CD0(const Name &n, u8 *f) : C_006A5D90(n), flag(f)
    {
        *f = 0;
        c3C = 0;
        c3D = 1;
        c3E = 1;
        c3F = 0;
    }
    virtual ~C_006A5CD0() throw();
};

struct C_006A5EE8 : C_006A5D90 {
    Owner *owner;
    C_006A5EE8(const Name &n) : C_006A5D90(n) {}
    virtual ~C_006A5EE8() throw();
};

struct C_006A5EC0 : C_006A5D90 {
    C_006A5CD0 e[3];
    C_006A5EE8 link;
    C_006A5EC0(const Name &n, Owner *o) __attribute__((always_inline));
    virtual ~C_006A5EC0() throw();
    template <int I> void set(const C_006A5CD0 &t)
    {
        e[I].name = t.name;
        e[I].b30 = t.b30;
        e[I].f34 = t.f34;
        e[I].flag = t.flag;
        e[I].c3C = t.c3C;
        e[I].c3D = t.c3D;
        e[I].c3E = t.c3E;
        e[I].c3F = t.c3F;
    }
};

inline C_006A5EC0::C_006A5EC0(const Name &n, Owner *o) : C_006A5D90(n), link(Octaword_fromText(D_006CD648))
{
    link.owner = o;
    set<0>(C_006A5CD0(Octaword_fromText(D_006CD7C0), &o->b4));
    set<1>(C_006A5CD0(Octaword_fromText(D_006CD7C8), &o->b5));
    set<2>(C_006A5CD0(Octaword_fromText(D_006CD7D0), &o->b6));
}

extern "C" void func_0049D384(C_006A5EC0 *self, const Name *n, Owner *o)
{
    new (self, Place()) C_006A5EC0(*n, o);
}
