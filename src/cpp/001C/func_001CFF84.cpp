#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f20, f24, f28; s32 i2C, i30, i34; };

extern "C" {
extern char D_006D9E48[];
extern char D_006D9E50[];
extern char D_006D9E58[];
extern char D_006D9E68[];
extern char D_006D9E70[];
extern char D_006D9E88[];
extern char D_006D9E98[];
extern char D_006D9EA8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001CFF84(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006D9E50, Octaword_fromText(D_006D9E48));
    out->f20 = func_002BB1D0(x, D_006D9E58, 0.0f);
    out->f24 = func_002BB1D0(x, D_006D9E68, 0.0f);
    out->f28 = func_002BB1D0(x, D_006D9E70, 0.0f);
    out->i2C = func_002BB2B0(x, D_006D9E88, 0);
    out->i30 = func_002BB2B0(x, D_006D9E98, 0);
    out->i34 = func_002BB2B0(x, D_006D9EA8, 0);
}
