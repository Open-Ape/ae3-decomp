#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name a;
    Name b;
    f32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64;
};

extern "C" {
extern char D_006DA140[];
extern char D_006DA148[];
extern char D_006DA150[];
extern char D_006DA160[];
extern char D_006DA168[];
extern char D_006DA178[];
extern char D_006DA180[];
extern char D_006DA190[];
extern char D_006DA198[];
extern char D_006DA1A8[];
extern char D_006DA1B0[];
extern char D_006DA1C0[];
extern char D_006DA1C8[];
extern char D_006DA1D8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001D1E6C(void *self, Param *out, void *x)
{
    out->a = func_002BB3BC(x, D_006DA148, Octaword_fromText(D_006DA140));
    out->b = func_002BB3BC(x, D_006DA160, Octaword_fromText(D_006DA150));
    out->f40 = func_002BB1D0(x, D_006DA168, 0.5f);
    out->f44 = func_002BB1D0(x, D_006DA178, 0.0f);
    out->f48 = func_002BB1D0(x, D_006DA180, 0.0f);
    out->f4C = func_002BB1D0(x, D_006DA190, 10.0f);
    out->f50 = func_002BB1D0(x, D_006DA198, -10.0f);
    out->f54 = func_002BB1D0(x, D_006DA1A8, 0.0f);
    out->f58 = func_002BB1D0(x, D_006DA1B0, 0.0f);
    out->f5C = func_002BB1D0(x, D_006DA1C0, 0.0f);
    out->f60 = func_002BB1D0(x, D_006DA1C8, 0.0f);
    out->f64 = func_002BB1D0(x, D_006DA1D8, 0.0f);
}
