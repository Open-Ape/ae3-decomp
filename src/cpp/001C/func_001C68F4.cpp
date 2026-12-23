#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58, f5C;
};

extern "C" {
extern char D_006D80F8[];
extern char D_006D8100[];
extern char D_006D8108[];
extern char D_006D8118[];
extern char D_006D8120[];
extern char D_006D8128[];
extern char D_006D8138[];
extern char D_006D8148[];
extern char D_006D8158[];
extern char D_006D8168[];
extern char D_006D8178[];
extern char D_006D8188[];
extern char D_006D8198[];
extern char D_006D81A8[];
extern char D_006D81B8[];
extern char D_006D81C8[];
extern char D_006D81D8[];
extern char D_006D81E8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001C68F4(void *self, Out *out, u8 *x)
{
    out->name = func_002BB3BC(x, D_006D8100, Octaword_fromText(D_006D80F8));
    out->f20 = func_002BB1D0(x, D_006D8108, 55.0f);
    out->f24 = func_002BB1D0(x, D_006D8118, 17.0f);
    out->f28 = func_002BB1D0(x, D_006D8120, 26.0f);
    out->f2C = func_002BB1D0(x, D_006D8128, 60.0f);
    out->f30 = func_002BB1D0(x, D_006D8138, 40.0f);
    out->f34 = func_002BB1D0(x, D_006D8148, 10.0f);
    out->f38 = func_002BB1D0(x, D_006D8158, 20.0f);
    out->f3C = func_002BB1D0(x, D_006D8168, 1.0f);
    out->f40 = func_002BB1D0(x, D_006D8178, 0.33f);
    out->f44 = func_002BB1D0(x, D_006D8188, 15.0f);
    out->f48 = func_002BB1D0(x, D_006D8198, 15.0f);
    out->f4C = func_002BB1D0(x, D_006D81A8, 10.0f);
    out->f50 = func_002BB1D0(x, D_006D81B8, 20.0f);
    out->f54 = func_002BB1D0(x, D_006D81C8, 1.8f);
    out->f58 = func_002BB1D0(x, D_006D81D8, 0.33f);
    out->f5C = func_002BB1D0(x, D_006D81E8, 20.0f);
}
