#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
};

extern "C" {
extern char D_006D73C8[];
extern char D_006D73D0[];
extern char D_006D73D8[];
extern char D_006D73F0[];
extern char D_006D7400[];
extern char D_006D7418[];
extern char D_006D7430[];
extern char D_006D7448[];
extern char D_006D7458[];
extern char D_006D7468[];
extern char D_006D7480[];
extern char D_006D7498[];
extern char D_006D74A8[];
extern char D_006D74B8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C1F3C(void *self, Out *out, u8 *x)
{
    out->name = func_002BB3BC(x, D_006D73D0, Octaword_fromText(D_006D73C8));
    out->f20 = func_002BB1D0(x, D_006D73D8, 20.0f);
    out->f24 = func_002BB1D0(x, D_006D73F0, 980.0f);
    out->f28 = func_002BB1D0(x, D_006D7400, 40.0f);
    out->f2C = func_002BB1D0(x, D_006D7418, 0.5f);
    out->f30 = func_002BB1D0(x, D_006D7430, 60.0f);
    out->f34 = func_002BB1D0(x, D_006D7448, 100.0f);
    out->f38 = func_002BB1D0(x, D_006D7458, 2.0f);
    out->f3C = func_002BB1D0(x, D_006D7468, 60.0f);
    out->f40 = func_002BB1D0(x, D_006D7480, 3.0f);
    out->f44 = func_002BB1D0(x, D_006D7498, 30.0f);
    out->f48 = func_002BB1D0(x, D_006D74A8, 2.0f);
    out->f4C = func_002BB1D0(x, D_006D74B8, 20.0f);
}
