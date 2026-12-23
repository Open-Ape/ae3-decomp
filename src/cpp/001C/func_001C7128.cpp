#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58;
};

extern "C" {
extern char D_006D8248[];
extern char D_006D8250[];
extern char D_006D8258[];
extern char D_006D8268[];
extern char D_006D8278[];
extern char D_006D8288[];
extern char D_006D8298[];
extern char D_006D82A8[];
extern char D_006D82B8[];
extern char D_006D82C8[];
extern char D_006D82D8[];
extern char D_006D82E8[];
extern char D_006D82F8[];
extern char D_006D8308[];
extern char D_006D8318[];
extern char D_006D8328[];
extern char D_006D8338[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C7128(void *self, Out *out, void *x)
{
    f32 d = 10.0f;
    out->name = func_002BB3BC(x, D_006D8250, Octaword_fromText(D_006D8248));
    out->f20 = func_002BB1D0(x, D_006D8258, 20.0f);
    out->f24 = func_002BB1D0(x, D_006D8268, d);
    out->f28 = func_002BB1D0(x, D_006D8278, d);
    out->f2C = func_002BB1D0(x, D_006D8288, d);
    out->f30 = func_002BB1D0(x, D_006D8298, d);
    out->f34 = func_002BB1D0(x, D_006D82A8, d);
    out->f38 = func_002BB1D0(x, D_006D82B8, d);
    out->f3C = func_002BB1D0(x, D_006D82C8, d);
    out->f40 = func_002BB1D0(x, D_006D82D8, d);
    out->f44 = func_002BB1D0(x, D_006D82E8, d);
    out->f48 = func_002BB1D0(x, D_006D82F8, d);
    out->f4C = func_002BB1D0(x, D_006D8308, d);
    out->f50 = func_002BB1D0(x, D_006D8318, d);
    out->f54 = func_002BB1D0(x, D_006D8328, d);
    out->f58 = func_002BB1D0(x, D_006D8338, d);
}
