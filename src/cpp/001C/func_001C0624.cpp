#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; s32 v; };

extern "C" {
extern char D_006D6F38[];
extern char D_006D6F40[];
extern char D_006D6F48[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001C0624(void *self, Out *out, void *x)
{
    out->n = func_002BB3BC(x, D_006D6F40, Octaword_fromText(D_006D6F38));
    out->v = func_002BB2B0(x, D_006D6F48, 100000);
}
