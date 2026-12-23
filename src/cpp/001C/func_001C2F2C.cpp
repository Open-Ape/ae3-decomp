#include "common.h"

struct Name { u128 a, b; };
struct Params1C2F2C {
    Name name;
    f32 values[28];
    s32 flags[4];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(char *x, const char *s, Name def) throw();
f32 func_002BB1D0(u8 *self, const char *name, f32 def) throw();
s32 func_002BB2B0(u8 *self, const char *name, s32 def) throw();
extern char D_006D76A0[];
extern char D_006D76A8[];
extern char D_006D76B0[];
extern char D_006D76C8[];
extern char D_006D76E0[];
extern char D_006D76F0[];
extern char D_006D7708[];
extern char D_006D7720[];
extern char D_006D7730[];
extern char D_006D7740[];
extern char D_006D7750[];
extern char D_006D7758[];
extern char D_006D7770[];
extern char D_006D7788[];
extern char D_006D77A8[];
extern char D_006D77B8[];
extern char D_006D77C8[];
extern char D_006D77E0[];
extern char D_006D77F0[];
extern char D_006D7800[];
extern char D_006D7810[];
extern char D_006D7820[];
extern char D_006D7830[];
extern char D_006D7840[];
extern char D_006D7850[];
extern char D_006D7868[];
extern char D_006D7878[];
extern char D_006D7888[];
extern char D_006D7898[];
extern char D_006D78A8[];
extern char D_006D78B8[];
extern char D_006D78C8[];
extern char D_006D78E0[];
extern char D_006D78F0[];
}

extern "C" void func_001C2F2C(void *self, Params1C2F2C *out, u8 *x)
{
    out->name = func_002BB3BC((char *)x, D_006D76A8, Octaword_fromText(D_006D76A0));
    out->values[0] = func_002BB1D0(x, D_006D76B0, 0.0f);
    out->values[1] = func_002BB1D0(x, D_006D76C8, 0.0f);
    out->values[2] = func_002BB1D0(x, D_006D76E0, 0.0f);
    out->values[3] = func_002BB1D0(x, D_006D76F0, 0.0f);
    out->values[4] = func_002BB1D0(x, D_006D7708, 0.0f);
    out->values[5] = func_002BB1D0(x, D_006D7720, 0.0f);
    out->values[6] = func_002BB1D0(x, D_006D7730, 0.0f);
    out->values[7] = func_002BB1D0(x, D_006D7740, 0.0f);
    out->values[8] = func_002BB1D0(x, D_006D7750, 0.0f);
    out->values[9] = func_002BB1D0(x, D_006D7758, 0.0f);
    out->values[10] = func_002BB1D0(x, D_006D7770, 0.0f);
    out->values[11] = func_002BB1D0(x, D_006D7788, 0.0f);
    out->values[12] = func_002BB1D0(x, D_006D77A8, 0.0f);
    out->values[13] = func_002BB1D0(x, D_006D77B8, 0.0f);
    out->values[14] = func_002BB1D0(x, D_006D77C8, 0.0f);
    out->values[15] = func_002BB1D0(x, D_006D77E0, 0.0f);
    out->values[16] = func_002BB1D0(x, D_006D77F0, 0.0f);
    out->values[17] = func_002BB1D0(x, D_006D7800, 0.0f);
    out->values[18] = func_002BB1D0(x, D_006D7810, 0.0f);
    out->values[19] = func_002BB1D0(x, D_006D7820, 0.0f);
    out->values[20] = func_002BB1D0(x, D_006D7830, 0.0f);
    out->values[21] = func_002BB1D0(x, D_006D7840, 0.0f);
    out->values[22] = func_002BB1D0(x, D_006D7850, 0.0f);
    out->values[23] = func_002BB1D0(x, D_006D7868, 0.0f);
    out->values[24] = func_002BB1D0(x, D_006D7878, 0.0f);
    out->values[25] = func_002BB1D0(x, D_006D7888, 0.0f);
    out->values[26] = func_002BB1D0(x, D_006D7898, 0.0f);
    out->values[27] = func_002BB1D0(x, D_006D78A8, 0.0f);
    out->flags[0] = func_002BB2B0(x, D_006D78B8, 0);
    out->flags[1] = func_002BB2B0(x, D_006D78C8, 0);
    out->flags[2] = func_002BB2B0(x, D_006D78E0, 0);
    out->flags[3] = func_002BB2B0(x, D_006D78F0, 0);
}
