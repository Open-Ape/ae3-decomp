#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[21]; s32 i74; };

extern "C" {
extern char D_006DA278[];
extern char D_006DA280[];
extern char D_006DA288[];
extern char D_006DA298[];
extern char D_006DA2A8[];
extern char D_006DA2B8[];
extern char D_006DA2C8[];
extern char D_006DA2D8[];
extern char D_006DA2E8[];
extern char D_006DA2F8[];
extern char D_006DA308[];
extern char D_006DA310[];
extern char D_006DA320[];
extern char D_006DA330[];
extern char D_006DA340[];
extern char D_006DA350[];
extern char D_006DA360[];
extern char D_006DA370[];
extern char D_006DA380[];
extern char D_006DA390[];
extern char D_006DA3A0[];
extern char D_006DA3B0[];
extern char D_006DA3C0[];
extern char D_006DA3D0[];

Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001D2C60(void *self, Out *out, void *x)
{
    f32 d = 1.0f;

    out->name = func_002BB3BC(x, D_006DA280, Octaword_fromText(D_006DA278));
    out->f[0] = func_002BB1D0(x, D_006DA288, d);
    out->f[1] = func_002BB1D0(x, D_006DA298, d);
    out->f[2] = func_002BB1D0(x, D_006DA2A8, d);
    out->f[3] = func_002BB1D0(x, D_006DA2B8, d);
    out->f[4] = func_002BB1D0(x, D_006DA2C8, d);
    out->f[5] = func_002BB1D0(x, D_006DA2D8, d);
    out->f[6] = func_002BB1D0(x, D_006DA2E8, d);
    out->f[7] = func_002BB1D0(x, D_006DA2F8, d);
    out->f[8] = func_002BB1D0(x, D_006DA308, d);
    out->f[9] = func_002BB1D0(x, D_006DA310, d);
    out->f[10] = func_002BB1D0(x, D_006DA320, d);
    out->f[11] = func_002BB1D0(x, D_006DA330, d);
    out->f[12] = func_002BB1D0(x, D_006DA340, d);
    out->f[13] = func_002BB1D0(x, D_006DA350, d);
    out->f[14] = func_002BB1D0(x, D_006DA360, d);
    out->f[15] = func_002BB1D0(x, D_006DA370, d);
    out->f[16] = func_002BB1D0(x, D_006DA380, d);
    out->f[17] = func_002BB1D0(x, D_006DA390, d);
    out->f[18] = func_002BB1D0(x, D_006DA3A0, d);
    out->f[19] = func_002BB1D0(x, D_006DA3B0, d);
    out->f[20] = func_002BB1D0(x, D_006DA3C0, d);
    out->i74 = func_002BB2B0(x, D_006DA3D0, 100);
}
