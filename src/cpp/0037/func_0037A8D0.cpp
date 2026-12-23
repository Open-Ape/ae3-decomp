#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &o) { a = *(const v4si *)((const char *)&o); b = *(const v4si *)((const char *)&o + 16); }
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Obj {
    u8 pad[0x10];
    Name name;
    bool IsNamed(const Name &n) const { return Eq128(name.a, n.a) && Eq128(name.b, n.b); }
};

extern "C" {
extern const char D_00719240[];
Name Octaword_fromText(const char *) throw();
}

extern "C" bool func_0037A8D0(Obj *o)
{
    if (o == 0)
        return false;
    {
        Name n = Octaword_fromText(D_00719240);
        return o->IsNamed(n);
    }
}
