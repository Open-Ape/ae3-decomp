#include "common.h"

struct Name { u128 a, b; };
struct Params1C0C6C {
    Name names[1];
    f32 values[38];
    s32 flags[2];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(char *x, const char *s, Name def) throw();
f32 func_002BB1D0(u8 *self, const char *name, f32 def) throw();
s32 func_002BB2B0(u8 *self, const char *name, s32 def) throw();
extern char D_006D6F78[];
extern char D_006D6F80[];
extern char D_006D6F88[];
extern char D_006D6F98[];
extern char D_006D6FA8[];
extern char D_006D6FB8[];
extern char D_006D6FC8[];
extern char D_006D6FD8[];
extern char D_006D6FE8[];
extern char D_006D6FF8[];
extern char D_006D7000[];
extern char D_006D7008[];
extern char D_006D7010[];
extern char D_006D7020[];
extern char D_006D7030[];
extern char D_006D7040[];
extern char D_006D7050[];
extern char D_006D7060[];
extern char D_006D7070[];
extern char D_006D7080[];
extern char D_006D7090[];
extern char D_006D70A0[];
extern char D_006D70B0[];
extern char D_006D70C0[];
extern char D_006D70D0[];
extern char D_006D70E0[];
extern char D_006D70F0[];
extern char D_006D7100[];
extern char D_006D7110[];
extern char D_006D7120[];
extern char D_006D7138[];
extern char D_006D7150[];
extern char D_006D7160[];
extern char D_006D7178[];
extern char D_006D7190[];
extern char D_006D71A0[];
extern char D_006D71B0[];
extern char D_006D71C0[];
extern char D_006D71D8[];
extern char D_006D71F0[];
extern char D_006D7208[];
extern char D_006D7218[];
}

extern "C" void func_001C0C6C(void *self, Params1C0C6C *out, u8 *x)
{
    out->names[0] = func_002BB3BC((char *)x, D_006D6F80, Octaword_fromText(D_006D6F78));
    out->values[0] = func_002BB1D0(x, D_006D6F88, 0.8f);
    out->values[1] = func_002BB1D0(x, D_006D6F98, 2.0f);
    out->values[2] = func_002BB1D0(x, D_006D6FA8, 100.0f);
    out->values[3] = func_002BB1D0(x, D_006D6FB8, 2.0f);
    out->values[4] = func_002BB1D0(x, D_006D6FC8, 400.0f);
    out->values[5] = func_002BB1D0(x, D_006D6FD8, 2.5f);
    out->values[6] = func_002BB1D0(x, D_006D6FE8, 5.0f);
    out->values[7] = func_002BB1D0(x, D_006D6FF8, 0.8f);
    out->values[8] = func_002BB1D0(x, D_006D7000, 0.5f);
    out->values[9] = func_002BB1D0(x, D_006D7008, 0.2f);
    out->values[10] = func_002BB1D0(x, D_006D7010, 4.0f);
    out->values[11] = func_002BB1D0(x, D_006D7020, 3.0f);
    out->values[12] = func_002BB1D0(x, D_006D7030, 2.5f);
    out->values[13] = func_002BB1D0(x, D_006D7040, 30.0f);
    out->values[14] = func_002BB1D0(x, D_006D7050, 30.0f);
    out->values[15] = func_002BB1D0(x, D_006D7060, 0.5f);
    out->values[16] = func_002BB1D0(x, D_006D7070, 1.0f);
    out->values[17] = func_002BB1D0(x, D_006D7080, 0.15f);
    out->values[18] = func_002BB1D0(x, D_006D7090, 0.125f);
    out->values[19] = func_002BB1D0(x, D_006D70A0, 0.1f);
    out->values[20] = func_002BB1D0(x, D_006D70B0, 2.0f);
    out->values[21] = func_002BB1D0(x, D_006D70C0, 180.0f);
    out->values[22] = func_002BB1D0(x, D_006D70D0, 80.0f);
    out->values[23] = func_002BB1D0(x, D_006D70E0, 120.0f);
    out->values[24] = func_002BB1D0(x, D_006D70F0, 20.0f);
    out->values[25] = func_002BB1D0(x, D_006D7100, 4.0f);
    out->values[26] = func_002BB1D0(x, D_006D7110, 0.5f);
    out->values[27] = func_002BB1D0(x, D_006D7120, 400.0f);
    out->values[28] = func_002BB1D0(x, D_006D7138, 50.0f);
    out->values[29] = func_002BB1D0(x, D_006D7150, 0.5f);
    out->values[30] = func_002BB1D0(x, D_006D7160, 0.1f);
    out->values[31] = func_002BB1D0(x, D_006D7178, 25.0f);
    out->values[32] = func_002BB1D0(x, D_006D7190, 500.0f);
    out->values[33] = func_002BB1D0(x, D_006D71A0, 80.0f);
    out->values[34] = func_002BB1D0(x, D_006D71B0, 50.0f);
    out->values[35] = func_002BB1D0(x, D_006D71C0, 0.3f);
    out->values[36] = func_002BB1D0(x, D_006D71D8, 2.5f);
    out->values[37] = func_002BB1D0(x, D_006D71F0, 120.0f);
    out->flags[0] = func_002BB2B0(x, D_006D7208, 5);
    out->flags[1] = func_002BB2B0(x, D_006D7218, 9);
}
