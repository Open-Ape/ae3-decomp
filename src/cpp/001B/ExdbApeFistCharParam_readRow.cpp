#include "common.h"

struct Name { u128 a, b; };
struct Params1BF5EC {
    Name name;
    f32 values[33];
    s32 flags[1];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(char *x, const char *s, Name def) throw();
f32 exdb_getFloat(u8 *self, const char *name, f32 def) throw();
s32 exdb_getInt(u8 *self, const char *name, s32 def) throw();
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

/* Fills one fighter: name, 33 decimal values for attack, counter, defence, escape, moving and waiting, 0 if the cell
 * is empty, and an index. */
extern "C" void ExdbApeFistCharParam_readRow(void *self, Params1BF5EC *out, u8 *x)
{
    out->name = exdb_getName((char *)x, D_006D6C88, Octaword_fromText(D_006D6C80));
    out->values[0] = exdb_getFloat(x, D_006D6C90, 0.0f);
    out->values[1] = exdb_getFloat(x, D_006D6C98, 0.0f);
    out->values[2] = exdb_getFloat(x, D_006D6CA0, 0.0f);
    out->values[3] = exdb_getFloat(x, D_006D6CA8, 0.0f);
    out->values[4] = exdb_getFloat(x, D_006D6CB0, 0.0f);
    out->values[5] = exdb_getFloat(x, D_006D6CB8, 0.0f);
    out->values[6] = exdb_getFloat(x, D_006D6CC0, 0.0f);
    out->values[7] = exdb_getFloat(x, D_006D6CD8, 0.0f);
    out->values[8] = exdb_getFloat(x, D_006D6CE8, 0.0f);
    out->values[9] = exdb_getFloat(x, D_006D6D00, 0.0f);
    out->values[10] = exdb_getFloat(x, D_006D6D18, 0.0f);
    out->values[11] = exdb_getFloat(x, D_006D6D28, 0.0f);
    out->values[12] = exdb_getFloat(x, D_006D6D38, 0.0f);
    out->values[13] = exdb_getFloat(x, D_006D6D40, 0.0f);
    out->values[14] = exdb_getFloat(x, D_006D6D50, 0.0f);
    out->values[15] = exdb_getFloat(x, D_006D6D60, 0.0f);
    out->values[16] = exdb_getFloat(x, D_006D6D70, 0.0f);
    out->values[17] = exdb_getFloat(x, D_006D6D78, 0.0f);
    out->values[18] = exdb_getFloat(x, D_006D6D88, 0.0f);
    out->values[19] = exdb_getFloat(x, D_006D6D98, 0.0f);
    out->values[20] = exdb_getFloat(x, D_006D6DA8, 0.0f);
    out->values[21] = exdb_getFloat(x, D_006D6DB8, 0.0f);
    out->values[22] = exdb_getFloat(x, D_006D6DC8, 0.0f);
    out->values[23] = exdb_getFloat(x, D_006D6DD8, 0.0f);
    out->values[24] = exdb_getFloat(x, D_006D6DE0, 0.0f);
    out->values[25] = exdb_getFloat(x, D_006D6DF0, 0.0f);
    out->values[26] = exdb_getFloat(x, D_006D6E08, 0.0f);
    out->values[27] = exdb_getFloat(x, D_006D6E20, 0.0f);
    out->values[28] = exdb_getFloat(x, D_006D6E30, 0.0f);
    out->values[29] = exdb_getFloat(x, D_006D6E40, 0.0f);
    out->values[30] = exdb_getFloat(x, D_006D6E50, 0.0f);
    out->values[31] = exdb_getFloat(x, D_006D6E68, 0.0f);
    out->values[32] = exdb_getFloat(x, D_006D6E80, 0.0f);
    out->flags[0] = exdb_getInt(x, D_006D6E90, 0);
}
