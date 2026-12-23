#include "common.h"

struct Name { u128 a, b; };
struct Params1C491C {
    Name names[2];
    f32 values[33];
    s32 flags[3];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(char *x, const char *s, Name def) throw();
f32 func_002BB1D0(u8 *self, const char *name, f32 def) throw();
s32 func_002BB2B0(u8 *self, const char *name, s32 def) throw();
extern char D_006D7C70[];
extern char D_006D7C78[];
extern char D_006D7C80[];
extern char D_006D7C88[];
extern char D_006D7C98[];
extern char D_006D7CB0[];
extern char D_006D7CC8[];
extern char D_006D7CD8[];
extern char D_006D7CE8[];
extern char D_006D7CF8[];
extern char D_006D7D08[];
extern char D_006D7D18[];
extern char D_006D7D28[];
extern char D_006D7D38[];
extern char D_006D7D48[];
extern char D_006D7D58[];
extern char D_006D7D68[];
extern char D_006D7D78[];
extern char D_006D7D88[];
extern char D_006D7D98[];
extern char D_006D7DA8[];
extern char D_006D7DB8[];
extern char D_006D7DC8[];
extern char D_006D7DD8[];
extern char D_006D7DE8[];
extern char D_006D7DF8[];
extern char D_006D7E10[];
extern char D_006D7E20[];
extern char D_006D7E30[];
extern char D_006D7E40[];
extern char D_006D7E50[];
extern char D_006D7E60[];
extern char D_006D7E70[];
extern char D_006D7E80[];
extern char D_006D7E90[];
extern char D_006D7EA0[];
extern char D_006D7EB0[];
extern char D_006D7EC0[];
extern char D_006D7ED0[];
extern char D_006D7EE0[];
}

extern "C" void func_001C491C(void *self, Params1C491C *out, u8 *x)
{
    out->names[0] = func_002BB3BC((char *)x, D_006D7C78, Octaword_fromText(D_006D7C70));
    out->names[1] = func_002BB3BC((char *)x, D_006D7C88, Octaword_fromText(D_006D7C80));
    out->values[0] = func_002BB1D0(x, D_006D7C98, 15.0f);
    out->values[1] = func_002BB1D0(x, D_006D7CB0, 1.0f);
    out->values[2] = func_002BB1D0(x, D_006D7CC8, 100.0f);
    out->values[3] = func_002BB1D0(x, D_006D7CD8, 551.0f);
    out->values[4] = func_002BB1D0(x, D_006D7CE8, 450.0f);
    out->values[5] = func_002BB1D0(x, D_006D7CF8, 0.2f);
    out->values[6] = func_002BB1D0(x, D_006D7D08, 12.0f);
    out->values[7] = func_002BB1D0(x, D_006D7D18, 0.2f);
    out->values[8] = func_002BB1D0(x, D_006D7D28, 0.8f);
    out->values[9] = func_002BB1D0(x, D_006D7D38, 0.05f);
    out->values[10] = func_002BB1D0(x, D_006D7D48, 20.0f);
    out->values[11] = func_002BB1D0(x, D_006D7D58, 300.0f);
    out->values[12] = func_002BB1D0(x, D_006D7D68, 3.0f);
    out->values[13] = func_002BB1D0(x, D_006D7D78, 300.0f);
    out->values[14] = func_002BB1D0(x, D_006D7D88, 200.0f);
    out->values[15] = func_002BB1D0(x, D_006D7D98, 180.0f);
    out->values[16] = func_002BB1D0(x, D_006D7DA8, 30.0f);
    out->values[17] = func_002BB1D0(x, D_006D7DB8, 40.0f);
    out->values[18] = func_002BB1D0(x, D_006D7DC8, 400.0f);
    out->values[19] = func_002BB1D0(x, D_006D7DD8, 2.0f);
    out->values[20] = func_002BB1D0(x, D_006D7DE8, 1.0f);
    out->values[21] = func_002BB1D0(x, D_006D7DF8, 640.0f);
    out->values[22] = func_002BB1D0(x, D_006D7E10, 1.3f);
    out->values[23] = func_002BB1D0(x, D_006D7E20, 2.0f);
    out->values[24] = func_002BB1D0(x, D_006D7E30, 50.0f);
    out->values[25] = func_002BB1D0(x, D_006D7E40, 50.0f);
    out->values[26] = func_002BB1D0(x, D_006D7E50, 10.0f);
    out->values[27] = func_002BB1D0(x, D_006D7E60, 20.0f);
    out->values[28] = func_002BB1D0(x, D_006D7E70, 300.0f);
    out->values[29] = func_002BB1D0(x, D_006D7E80, 10.0f);
    out->values[30] = func_002BB1D0(x, D_006D7E90, 1.5f);
    out->values[31] = func_002BB1D0(x, D_006D7EA0, 680.0f);
    out->values[32] = func_002BB1D0(x, D_006D7EB0, 3.2e+02f);
    out->flags[0] = func_002BB2B0(x, D_006D7EC0, 5);
    out->flags[1] = func_002BB2B0(x, D_006D7ED0, 1);
    out->flags[2] = func_002BB2B0(x, D_006D7EE0, 2);
}
