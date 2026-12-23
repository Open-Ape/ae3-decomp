#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n1, n2, n3, n4; f32 fA0, fA4; };

extern "C" {
extern char D_006D97A8[];
extern char D_006D97B0[];
extern char D_006D97B8[];
extern char D_006D97C0[];
extern char D_006D97D0[];
extern char D_006D97E0[];
extern char D_006D97F0[];
extern char D_006D9800[];
extern char D_006D9810[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001CD7B0(void *self, Out *out, void *x)
{
    out->n0 = func_002BB3BC(x, D_006D97B8, Octaword_fromText(D_006D97A8));
    out->n1 = func_002BB3BC(x, D_006D97C0, Octaword_fromText(D_006D97B0));
    out->n2 = func_002BB3BC(x, D_006D97D0, Octaword_fromText(D_006D97B0));
    out->n3 = func_002BB3BC(x, D_006D97E0, Octaword_fromText(D_006D97B0));
    out->n4 = func_002BB3BC(x, D_006D97F0, Octaword_fromText(D_006D97B0));
    out->fA0 = func_002BB1D0(x, D_006D9800, 1.0f);
    out->fA4 = func_002BB1D0(x, D_006D9810, 1.0f);
}
