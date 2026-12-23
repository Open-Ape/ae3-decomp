#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f20, f24, f28; };

extern "C" {
extern char D_006D9FF8[];
extern char D_006DA000[];
extern char D_006DA008[];
extern char D_006DA018[];
extern char D_006DA020[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001D0E70(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006DA000, Octaword_fromText(D_006D9FF8));
    out->f20 = func_002BB1D0(x, D_006DA008, 0.0f);
    out->f24 = func_002BB1D0(x, D_006DA018, 0.0f);
    out->f28 = func_002BB1D0(x, D_006DA020, 0.0f);
}
