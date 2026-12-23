#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; f32 f20; s32 i24; };

extern "C" {
extern char D_006D8D80[];
extern char D_006D8D88[];
extern char D_006D8D90[];
extern char D_006D8D98[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 d) throw();
s32 func_002BB2B0(void *x, const char *s, s32 d) throw();
}

extern "C" void func_001C9744(void *self, Out *out, void *x)
{
    out->n = func_002BB3BC(x, D_006D8D88, Octaword_fromText(D_006D8D80));
    out->f20 = func_002BB1D0(x, D_006D8D90, 0.0f);
    out->i24 = func_002BB2B0(x, D_006D8D98, 0);
}
