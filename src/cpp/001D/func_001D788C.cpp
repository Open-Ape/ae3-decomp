#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name n0, n20, n40, n60;
    f32 f80, f84, f88, f8C, f90, f94;
};

extern "C" {
extern char D_006DAE50[];
extern char D_006DAE58[];
extern char D_006DAE60[];
extern char D_006DAE68[];
extern char D_006DAE78[];
extern char D_006DAE80[];
extern char D_006DAE88[];
extern char D_006DAE90[];
extern char D_006DAEA0[];
extern char D_006DAEB0[];
extern char D_006DAEC0[];
extern char D_006DAED0[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001D788C(void *self, Out *out, void *x)
{
    out->n0 = func_002BB3BC(x, D_006DAE60, Octaword_fromText(D_006DAE50));
    out->n20 = func_002BB3BC(x, D_006DAE68, Octaword_fromText(D_006DAE58));
    out->n40 = func_002BB3BC(x, D_006DAE78, Octaword_fromText(D_006DAE58));
    out->n60 = func_002BB3BC(x, D_006DAE80, Octaword_fromText(D_006DAE58));
    out->f80 = func_002BB1D0(x, D_006DAE88, 20.0f);
    out->f84 = func_002BB1D0(x, D_006DAE90, 1.0f);
    out->f88 = func_002BB1D0(x, D_006DAEA0, 60.0f);
    out->f8C = func_002BB1D0(x, D_006DAEB0, 1.0f);
    out->f90 = func_002BB1D0(x, D_006DAEC0, 0.0f);
    out->f94 = func_002BB1D0(x, D_006DAED0, 0.0f);
}
