#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n1, n2; f32 f60, f64, f68, f6C, f70, f74, f78, f7C; };

extern "C" {
extern char D_006D96B8[];
extern char D_006D96C0[];
extern char D_006D96C8[];
extern char D_006D96D0[];
extern char D_006D96E0[];
extern char D_006D96F0[];
extern char D_006D9700[];
extern char D_006D9710[];
extern char D_006D9720[];
extern char D_006D9730[];
extern char D_006D9740[];
extern char D_006D9750[];
extern char D_006D9760[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}


extern "C" void func_001CD020(void *self, Out *out, void *x)
{
    out->n0 = func_002BB3BC(x, D_006D96C0, Octaword_fromText(D_006D96B8));
    out->n1 = func_002BB3BC(x, D_006D96D0, Octaword_fromText(D_006D96C8));
    out->n2 = func_002BB3BC(x, D_006D96E0, Octaword_fromText(D_006D96C8));
    out->f60 = func_002BB1D0(x, D_006D96F0, 0.0f);
    out->f64 = func_002BB1D0(x, D_006D9700, 0.0f);
    out->f68 = func_002BB1D0(x, D_006D9710, 1.0f);
    out->f6C = func_002BB1D0(x, D_006D9720, 0.5f);
    out->f70 = func_002BB1D0(x, D_006D9730, -1.0f);
    out->f74 = func_002BB1D0(x, D_006D9740, 100.0f);
    out->f78 = func_002BB1D0(x, D_006D9750, 0.0f);
    out->f7C = func_002BB1D0(x, D_006D9760, 0.0f);
}
