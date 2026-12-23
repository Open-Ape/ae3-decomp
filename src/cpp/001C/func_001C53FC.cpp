#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a, b; f32 f40; };

extern "C" {
extern char D_006D7F78[];
extern char D_006D7F80[];
extern char D_006D7F88[];
extern char D_006D7F90[];
extern char D_006D7FA0[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C53FC(void *self, Out *out, void *x)
{
    out->a = func_002BB3BC(x, D_006D7F80, Octaword_fromText(D_006D7F78));
    out->b = func_002BB3BC(x, D_006D7F90, Octaword_fromText(D_006D7F88));
    out->f40 = func_002BB1D0(x, D_006D7FA0, 0.0f);
}
