#include "common.h"

struct Name { u128 a, b; };
struct Pair { Name a, b; };

extern "C" {
extern char D_006D6BA8[];
extern char D_006D6BB0[];
extern char D_006D6BB8[];
extern char D_006D6BC0[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
}

extern "C" void func_001BE8B8(void *self, Pair *out, void *x)
{
    out->a = func_002BB3BC(x, D_006D6BB0, Octaword_fromText(D_006D6BA8));
    out->b = func_002BB3BC(x, D_006D6BC0, Octaword_fromText(D_006D6BB8));
}
