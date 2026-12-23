#include "common.h"

struct Name { u128 a, b; };
struct Params1BF5EC {
    Name name;
    f32 values[33];
    s32 flags[1];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(char *x, const char *s, Name def) throw();
f32 func_002BB1D0(u8 *self, const char *name, f32 def) throw();
s32 func_002BB2B0(u8 *self, const char *name, s32 def) throw();
extern char D_006D6C80[];
extern char D_006D6C88[];
extern char D_006D6C90[];
extern char D_006D6C98[];
extern char D_006D6CA0[];
extern char D_006D6CA8[];
extern char D_006D6CB0[];
extern char D_006D6CB8[];
extern char D_006D6CC0[];
extern char D_006D6CD8[];
extern char D_006D6CE8[];
extern char D_006D6D00[];
extern char D_006D6D18[];
extern char D_006D6D28[];
extern char D_006D6D38[];
extern char D_006D6D40[];
extern char D_006D6D50[];
extern char D_006D6D60[];
extern char D_006D6D70[];
extern char D_006D6D78[];
extern char D_006D6D88[];
extern char D_006D6D98[];
extern char D_006D6DA8[];
extern char D_006D6DB8[];
extern char D_006D6DC8[];
extern char D_006D6DD8[];
extern char D_006D6DE0[];
extern char D_006D6DF0[];
extern char D_006D6E08[];
extern char D_006D6E20[];
extern char D_006D6E30[];
extern char D_006D6E40[];
extern char D_006D6E50[];
extern char D_006D6E68[];
extern char D_006D6E80[];
extern char D_006D6E90[];
}

extern "C" void func_001BF5EC(void *self, Params1BF5EC *out, u8 *x)
{
    out->name = func_002BB3BC((char *)x, D_006D6C88, Octaword_fromText(D_006D6C80));
    out->values[0] = func_002BB1D0(x, D_006D6C90, 0.0f);
    out->values[1] = func_002BB1D0(x, D_006D6C98, 0.0f);
    out->values[2] = func_002BB1D0(x, D_006D6CA0, 0.0f);
    out->values[3] = func_002BB1D0(x, D_006D6CA8, 0.0f);
    out->values[4] = func_002BB1D0(x, D_006D6CB0, 0.0f);
    out->values[5] = func_002BB1D0(x, D_006D6CB8, 0.0f);
    out->values[6] = func_002BB1D0(x, D_006D6CC0, 0.0f);
    out->values[7] = func_002BB1D0(x, D_006D6CD8, 0.0f);
    out->values[8] = func_002BB1D0(x, D_006D6CE8, 0.0f);
    out->values[9] = func_002BB1D0(x, D_006D6D00, 0.0f);
    out->values[10] = func_002BB1D0(x, D_006D6D18, 0.0f);
    out->values[11] = func_002BB1D0(x, D_006D6D28, 0.0f);
    out->values[12] = func_002BB1D0(x, D_006D6D38, 0.0f);
    out->values[13] = func_002BB1D0(x, D_006D6D40, 0.0f);
    out->values[14] = func_002BB1D0(x, D_006D6D50, 0.0f);
    out->values[15] = func_002BB1D0(x, D_006D6D60, 0.0f);
    out->values[16] = func_002BB1D0(x, D_006D6D70, 0.0f);
    out->values[17] = func_002BB1D0(x, D_006D6D78, 0.0f);
    out->values[18] = func_002BB1D0(x, D_006D6D88, 0.0f);
    out->values[19] = func_002BB1D0(x, D_006D6D98, 0.0f);
    out->values[20] = func_002BB1D0(x, D_006D6DA8, 0.0f);
    out->values[21] = func_002BB1D0(x, D_006D6DB8, 0.0f);
    out->values[22] = func_002BB1D0(x, D_006D6DC8, 0.0f);
    out->values[23] = func_002BB1D0(x, D_006D6DD8, 0.0f);
    out->values[24] = func_002BB1D0(x, D_006D6DE0, 0.0f);
    out->values[25] = func_002BB1D0(x, D_006D6DF0, 0.0f);
    out->values[26] = func_002BB1D0(x, D_006D6E08, 0.0f);
    out->values[27] = func_002BB1D0(x, D_006D6E20, 0.0f);
    out->values[28] = func_002BB1D0(x, D_006D6E30, 0.0f);
    out->values[29] = func_002BB1D0(x, D_006D6E40, 0.0f);
    out->values[30] = func_002BB1D0(x, D_006D6E50, 0.0f);
    out->values[31] = func_002BB1D0(x, D_006D6E68, 0.0f);
    out->values[32] = func_002BB1D0(x, D_006D6E80, 0.0f);
    out->flags[0] = func_002BB2B0(x, D_006D6E90, 0);
}
