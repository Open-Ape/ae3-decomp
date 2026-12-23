#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34;
    s32 i38;
};

extern "C" {
extern char D_006D6EC0[];
extern char D_006D6EC8[];
extern char D_006D6ED0[];
extern char D_006D6ED8[];
extern char D_006D6EE0[];
extern char D_006D6EE8[];
extern char D_006D6EF0[];
extern char D_006D6EF8[];
extern char D_006D6F00[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(u8 *, const char *, s32);
}

extern "C" void func_001BFF3C(void *self, Out *out, u8 *x)
{
    out->name = func_002BB3BC(x, D_006D6EC8, Octaword_fromText(D_006D6EC0));
    out->f20 = func_002BB1D0(x, D_006D6ED0, 50.0f);
    out->f24 = func_002BB1D0(x, D_006D6ED8, 50.0f);
    out->f28 = func_002BB1D0(x, D_006D6EE0, 50.0f);
    out->f2C = func_002BB1D0(x, D_006D6EE8, 50.0f);
    out->f30 = func_002BB1D0(x, D_006D6EF0, 50.0f);
    out->f34 = func_002BB1D0(x, D_006D6EF8, 50.0f);
    out->i38 = func_002BB2B0(x, D_006D6F00, 0);
}
