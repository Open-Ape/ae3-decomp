#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; f32 x, y; };

extern "C" {
extern char D_006D95C0[];
extern char D_006D95C8[];
extern char D_006D95D0[];
extern char D_006D95D8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001CC254(void *self, Out *out, void *x)
{
    out->n = func_002BB3BC(x, D_006D95C8, Octaword_fromText(D_006D95C0));
    out->x = func_002BB1D0(x, D_006D95D0, 0.0f);
    out->y = func_002BB1D0(x, D_006D95D8, 0.0f);
}
