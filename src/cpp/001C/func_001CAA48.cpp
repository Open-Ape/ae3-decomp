#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; s32 i20, i24, i28; };

extern "C" {
extern char D_006D91A0[];
extern char D_006D91A8[];
extern char D_006D91B0[];
extern char D_006D91B8[];
extern char D_006D91C0[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001CAA48(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006D91A8, Octaword_fromText(D_006D91A0));
    out->i20 = func_002BB2B0(x, D_006D91B0, 0xFF);
    out->i24 = func_002BB2B0(x, D_006D91B8, 0xFF);
    out->i28 = func_002BB2B0(x, D_006D91C0, 0xFF);
}
