#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    s32 values[10];
};

extern "C" {
extern char D_006D8070[];
extern char D_006D8078[];
extern char D_006D8080[];
extern char D_006D8088[];
extern char D_006D8090[];
extern char D_006D8098[];
extern char D_006D80A0[];
extern char D_006D80A8[];
extern char D_006D80B0[];
extern char D_006D80B8[];
extern char D_006D80C0[];
extern char D_006D80C8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
s32 func_002BB2B0(u8 *, const char *, s32);
}

extern "C" void func_001C61D8(void *self, Out *out, u8 *x)
{
    out->name = func_002BB3BC(x, D_006D8078, Octaword_fromText(D_006D8070));
    out->values[0] = func_002BB2B0(x, D_006D8080, 0);
    out->values[1] = func_002BB2B0(x, D_006D8088, 0);
    out->values[2] = func_002BB2B0(x, D_006D8090, 0);
    out->values[3] = func_002BB2B0(x, D_006D8098, 0);
    out->values[4] = func_002BB2B0(x, D_006D80A0, 0);
    out->values[5] = func_002BB2B0(x, D_006D80A8, 0);
    out->values[6] = func_002BB2B0(x, D_006D80B0, 0);
    out->values[7] = func_002BB2B0(x, D_006D80B8, 0);
    out->values[8] = func_002BB2B0(x, D_006D80C0, 0);
    out->values[9] = func_002BB2B0(x, D_006D80C8, 0);
}
