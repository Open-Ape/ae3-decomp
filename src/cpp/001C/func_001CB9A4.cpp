#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name n0, n1, n2;
    f32 f60, f64, f68, f6C, f70, f74;
    s32 i78, i7C, i80, i84, i88, i8C, i90, i94, i98, i9C, iA0, iA4, iA8, iAC, iB0;
};

extern "C" {
extern char D_006D9390[];
extern char D_006D9398[];
extern char D_006D93A0[];
extern char D_006D93B0[];
extern char D_006D93C8[];
extern char D_006D93D0[];
extern char D_006D93E0[];
extern char D_006D93F0[];
extern char D_006D9400[];
extern char D_006D9418[];
extern char D_006D9428[];
extern char D_006D9438[];
extern char D_006D9448[];
extern char D_006D9458[];
extern char D_006D9468[];
extern char D_006D9478[];
extern char D_006D9490[];
extern char D_006D94A8[];
extern char D_006D94C0[];
extern char D_006D94D8[];
extern char D_006D94F0[];
extern char D_006D9508[];
extern char D_006D9520[];
extern char D_006D9538[];
extern char D_006D9550[];
extern char D_006D9568[];
extern char D_006D9580[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001CB9A4(void *self, Out *out, void *x)
{
    out->n0 = func_002BB3BC(x, D_006D9398, Octaword_fromText(D_006D9390));
    out->n1 = func_002BB3BC(x, D_006D93B0, Octaword_fromText(D_006D93A0));
    out->n2 = func_002BB3BC(x, D_006D93D0, Octaword_fromText(D_006D93C8));
    out->f60 = func_002BB1D0(x, D_006D93E0, 0.0f);
    out->f64 = func_002BB1D0(x, D_006D93F0, 0.0f);
    out->f68 = func_002BB1D0(x, D_006D9400, 1.0f);
    out->f6C = func_002BB1D0(x, D_006D9418, 0.0f);
    out->f70 = func_002BB1D0(x, D_006D9428, 0.0f);
    out->f74 = func_002BB1D0(x, D_006D9438, 10.0f);
    out->i78 = func_002BB2B0(x, D_006D9448, 0);
    out->i7C = func_002BB2B0(x, D_006D9458, 5);
    out->i80 = func_002BB2B0(x, D_006D9468, 0);
    out->i84 = func_002BB2B0(x, D_006D9478, 100);
    out->i88 = func_002BB2B0(x, D_006D9490, 100);
    out->i8C = func_002BB2B0(x, D_006D94A8, 0);
    out->i90 = func_002BB2B0(x, D_006D94C0, 0);
    out->i94 = func_002BB2B0(x, D_006D94D8, 0);
    out->i98 = func_002BB2B0(x, D_006D94F0, 0);
    out->i9C = func_002BB2B0(x, D_006D9508, 0);
    out->iA0 = func_002BB2B0(x, D_006D9520, 0);
    out->iA4 = func_002BB2B0(x, D_006D9538, 0);
    out->iA8 = func_002BB2B0(x, D_006D9550, 0);
    out->iAC = func_002BB2B0(x, D_006D9568, 0);
    out->iB0 = func_002BB2B0(x, D_006D9580, 0);
}
