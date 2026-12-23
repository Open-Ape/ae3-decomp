#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[25]; };

extern "C" {
extern char D_006D8978[];
extern char D_006D8980[];
extern char D_006D8988[];
extern char D_006D89A0[];
extern char D_006D89B0[];
extern char D_006D89C0[];
extern char D_006D89D0[];
extern char D_006D89E0[];
extern char D_006D89F8[];
extern char D_006D8A10[];
extern char D_006D8A28[];
extern char D_006D8A40[];
extern char D_006D8A58[];
extern char D_006D8A70[];
extern char D_006D8A88[];
extern char D_006D8AA0[];
extern char D_006D8AB0[];
extern char D_006D8AC8[];
extern char D_006D8AD8[];
extern char D_006D8AE0[];
extern char D_006D8AF8[];
extern char D_006D8B10[];
extern char D_006D8B20[];
extern char D_006D8B30[];
extern char D_006D8B48[];
extern char D_006D8B60[];
extern char D_006D8B70[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C86B4(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006D8980, Octaword_fromText(D_006D8978));
    out->f[0] = func_002BB1D0(x, D_006D8988, 0.0f);
    out->f[1] = func_002BB1D0(x, D_006D89A0, 0.0f);
    out->f[2] = func_002BB1D0(x, D_006D89B0, 0.0f);
    out->f[3] = func_002BB1D0(x, D_006D89C0, 0.0f);
    out->f[4] = func_002BB1D0(x, D_006D89D0, 0.0f);
    out->f[5] = func_002BB1D0(x, D_006D89E0, 0.0f);
    out->f[6] = func_002BB1D0(x, D_006D89F8, 0.0f);
    out->f[7] = func_002BB1D0(x, D_006D8A10, 0.0f);
    out->f[8] = func_002BB1D0(x, D_006D8A28, 0.0f);
    out->f[9] = func_002BB1D0(x, D_006D8A40, 0.0f);
    out->f[10] = func_002BB1D0(x, D_006D8A58, 0.0f);
    out->f[11] = func_002BB1D0(x, D_006D8A70, 0.0f);
    out->f[12] = func_002BB1D0(x, D_006D8A88, 0.0f);
    out->f[13] = func_002BB1D0(x, D_006D8AA0, 0.0f);
    out->f[14] = func_002BB1D0(x, D_006D8AB0, 0.0f);
    out->f[15] = func_002BB1D0(x, D_006D8AC8, 0.0f);
    out->f[16] = func_002BB1D0(x, D_006D8AD8, 0.0f);
    out->f[17] = func_002BB1D0(x, D_006D8AE0, 0.0f);
    out->f[18] = func_002BB1D0(x, D_006D8AF8, 0.0f);
    out->f[19] = func_002BB1D0(x, D_006D8B10, 0.0f);
    out->f[20] = func_002BB1D0(x, D_006D8B20, 0.0f);
    out->f[21] = func_002BB1D0(x, D_006D8B30, 0.0f);
    out->f[22] = func_002BB1D0(x, D_006D8B48, 0.0f);
    out->f[23] = func_002BB1D0(x, D_006D8B60, 0.0f);
    out->f[24] = func_002BB1D0(x, D_006D8B70, 0.0f);
}
