#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a; f32 f; };

extern "C" {
extern char D_006D6B60[];
extern char D_006D6B68[];
extern char D_006D6B70[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 d) throw();
}

extern "C" void func_001BE284(void *self, Out *out, void *x)
{
    out->a = func_002BB3BC(x, D_006D6B68, Octaword_fromText(D_006D6B60));
    out->f = func_002BB1D0(x, D_006D6B70, 1.0f);
}
