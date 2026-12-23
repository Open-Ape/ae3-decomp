#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[19]; };

extern "C" {
extern char D_006D8BA8[];
extern char D_006D8BB0[];
extern char D_006D8BB8[];
extern char D_006D8BC8[];
extern char D_006D8BE0[];
extern char D_006D8BF8[];
extern char D_006D8C10[];
extern char D_006D8C28[];
extern char D_006D8C40[];
extern char D_006D8C50[];
extern char D_006D8C60[];
extern char D_006D8C80[];
extern char D_006D8C98[];
extern char D_006D8CB0[];
extern char D_006D8CC8[];
extern char D_006D8CE0[];
extern char D_006D8CF8[];
extern char D_006D8D10[];
extern char D_006D8D28[];
extern char D_006D8D40[];
extern char D_006D8D50[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C8F44(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006D8BB0, Octaword_fromText(D_006D8BA8));
    out->f[0] = func_002BB1D0(x, D_006D8BB8, 0.0f);
    out->f[1] = func_002BB1D0(x, D_006D8BC8, 0.0f);
    out->f[2] = func_002BB1D0(x, D_006D8BE0, 0.0f);
    out->f[3] = func_002BB1D0(x, D_006D8BF8, 0.0f);
    out->f[4] = func_002BB1D0(x, D_006D8C10, 0.0f);
    out->f[5] = func_002BB1D0(x, D_006D8C28, 0.0f);
    out->f[6] = func_002BB1D0(x, D_006D8C40, 0.0f);
    out->f[7] = func_002BB1D0(x, D_006D8C50, 0.0f);
    out->f[8] = func_002BB1D0(x, D_006D8C60, 0.0f);
    out->f[9] = func_002BB1D0(x, D_006D8C80, 0.0f);
    out->f[10] = func_002BB1D0(x, D_006D8C98, 0.0f);
    out->f[11] = func_002BB1D0(x, D_006D8CB0, 0.0f);
    out->f[12] = func_002BB1D0(x, D_006D8CC8, 0.0f);
    out->f[13] = func_002BB1D0(x, D_006D8CE0, 0.0f);
    out->f[14] = func_002BB1D0(x, D_006D8CF8, 0.0f);
    out->f[15] = func_002BB1D0(x, D_006D8D10, 0.0f);
    out->f[16] = func_002BB1D0(x, D_006D8D28, 0.0f);
    out->f[17] = func_002BB1D0(x, D_006D8D40, 0.0f);
    out->f[18] = func_002BB1D0(x, D_006D8D50, 0.0f);
}
