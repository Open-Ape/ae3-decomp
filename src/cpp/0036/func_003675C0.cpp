#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; Name() {} Name(const Name &o) : a(o.a), b(o.b) {} };

struct Inner { u8 pad[0x20]; s32 f20; };
struct Self { Inner *p; };

extern "C" {
extern Name D_00714CD0;
extern char D_00714CF0[];
extern char D_00714CF8[];
void *func_002716BC(void) throw();
Name func_003714A0(void *x, Name n) throw();
Name Octaword_fromText(const char *s) throw();
}

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

extern "C" void func_003675C0(Self *self)
{
    Name r = func_003714A0(func_002716BC(), D_00714CD0);
    if (r == Octaword_fromText(D_00714CF0)) {
        self->p->f20 = 0;
    } else if (r == Octaword_fromText(D_00714CF8)) {
        self->p->f20 = 1;
    }
}
