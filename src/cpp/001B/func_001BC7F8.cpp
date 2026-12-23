#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 isRot;
    s32 isTrans;
};

extern "C" {
extern char D_006D65E0[];
extern char D_006D65E8[];
extern char D_006D65F0[];
extern char D_006D6600[];
extern char D_006D6608[];
extern char D_006D6610[];
extern char D_006D6618[];
extern char D_006D6620[];
extern char D_006D6628[];
extern char D_006D6630[];
extern char D_006D6638[];
extern char D_006D6640[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001BC7F8(void *self, Out *out, void *x)
{
    out->name = func_002BB3BC(x, D_006D65E8, Octaword_fromText(D_006D65E0));
    out->f20 = func_002BB1D0(x, D_006D65F0, 0.0f);
    out->f24 = func_002BB1D0(x, D_006D6600, 1.0f);
    out->f28 = func_002BB1D0(x, D_006D6608, 1.0f);
    out->f2C = func_002BB1D0(x, D_006D6610, 9.8f);
    out->f30 = func_002BB1D0(x, D_006D6618, 1.0f);
    out->f34 = func_002BB1D0(x, D_006D6620, 1.0f);
    out->f38 = func_002BB1D0(x, D_006D6628, 1.0f);
    out->f3C = func_002BB1D0(x, D_006D6630, 1.0f);
    out->isRot = func_002BB2B0(x, D_006D6638, 1);
    out->isTrans = func_002BB2B0(x, D_006D6640, 0);
}
