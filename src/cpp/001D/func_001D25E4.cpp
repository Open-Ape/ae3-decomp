#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a, b; f32 f40; s32 i44; };

extern "C" {
extern char D_006DA210[];
extern char D_006DA218[];
extern char D_006DA220[];
extern char D_006DA228[];
extern char D_006DA238[];
extern char D_006DA248[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001D25E4(void *self, Out *out, void *x)
{
    out->a = func_002BB3BC(x, D_006DA218, Octaword_fromText(D_006DA210));
    out->b = func_002BB3BC(x, D_006DA228, Octaword_fromText(D_006DA220));
    out->f40 = func_002BB1D0(x, D_006DA238, 0.0f);
    out->i44 = func_002BB2B0(x, D_006DA248, 0);
}
