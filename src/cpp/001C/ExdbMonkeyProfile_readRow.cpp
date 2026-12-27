#include "common.h"

struct Name { u128 a, b; };

struct Params {
    Name n[26];
    f32 f[30];
    s32 i[1];
};

extern "C" {
extern char D_006D9A80[];
extern char D_006D9A88[];
extern char D_006D9A90[];
extern char D_006D9A98[];
extern char D_006D9AA8[];
extern char D_006D9AB8[];
extern char D_006D9AC8[];
extern char D_006D9AD0[];
extern char D_006D9AD8[];
extern char D_006D9AE8[];
extern char D_006D9AF8[];
extern char D_006D9B08[];
extern char D_006D9B18[];
extern char D_006D9B28[];
extern char D_006D9B38[];
extern char D_006D9B48[];
extern char D_006D9B58[];
extern char D_006D9B68[];
extern char D_006D9B78[];
extern char D_006D9B80[];
extern char D_006D9B88[];
extern char D_006D9B90[];
extern char D_006D9B98[];
extern char D_006D9BA0[];
extern char D_006D9BA8[];
extern char D_006D9BB0[];
extern char D_006D9BB8[];
extern char D_006D9BC8[];
extern char D_006D9BD8[];
extern char D_006D9BE8[];
extern char D_006D9BF8[];
extern char D_006D9C08[];
extern char D_006D9C18[];
extern char D_006D9C30[];
extern char D_006D9C48[];
extern char D_006D9C50[];
extern char D_006D9C60[];
extern char D_006D9C78[];
extern char D_006D9C88[];
extern char D_006D9C98[];
extern char D_006D9CA0[];
extern char D_006D9CA8[];
extern char D_006D9CB8[];
extern char D_006D9CC8[];
extern char D_006D9CD8[];
extern char D_006D9CE8[];
extern char D_006D9CF8[];
extern char D_006D9D08[];
extern char D_006D9D18[];
extern char D_006D9D28[];
extern char D_006D9D38[];
extern char D_006D9D48[];
extern char D_006D9D58[];
extern char D_006D9D68[];
extern char D_006D9D78[];
extern char D_006D9D88[];
extern char D_006D9D98[];
extern char D_006D9DB0[];
extern char D_006D9DC0[];
extern char D_006D9DD0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 d) throw();
s32 exdb_getInt(void *x, const char *s, s32 d) throw();
}

/* Fills the profile of one monkey: events, idle animations, body parts, speeds, stamina, temper, sight distances and
 * its index, with defaults for missing cells. */
extern "C" void ExdbMonkeyProfile_readRow(void *self, Params *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006D9A90, Octaword_fromText(D_006D9A80));
    out->n[1] = exdb_getName(x, D_006D9A98, Octaword_fromText(D_006D9A88));
    out->n[2] = exdb_getName(x, D_006D9AA8, Octaword_fromText(D_006D9A88));
    out->n[3] = exdb_getName(x, D_006D9AB8, Octaword_fromText(D_006D9A88));
    out->n[4] = exdb_getName(x, D_006D9AD0, Octaword_fromText(D_006D9AC8));
    out->n[5] = exdb_getName(x, D_006D9AD8, Octaword_fromText(D_006D9A88));
    out->n[6] = exdb_getName(x, D_006D9AE8, Octaword_fromText(D_006D9A88));
    out->n[7] = exdb_getName(x, D_006D9AF8, Octaword_fromText(D_006D9A88));
    out->n[8] = exdb_getName(x, D_006D9B08, Octaword_fromText(D_006D9A88));
    out->n[9] = exdb_getName(x, D_006D9B18, Octaword_fromText(D_006D9A88));
    out->n[10] = exdb_getName(x, D_006D9B28, Octaword_fromText(D_006D9A88));
    out->n[11] = exdb_getName(x, D_006D9B38, Octaword_fromText(D_006D9A88));
    out->n[12] = exdb_getName(x, D_006D9B48, Octaword_fromText(D_006D9A88));
    out->n[13] = exdb_getName(x, D_006D9B58, Octaword_fromText(D_006D9A88));
    out->n[14] = exdb_getName(x, D_006D9B68, Octaword_fromText(D_006D9A88));
    out->n[15] = exdb_getName(x, D_006D9B78, Octaword_fromText(D_006D9A88));
    out->n[16] = exdb_getName(x, D_006D9B80, Octaword_fromText(D_006D9A88));
    out->n[17] = exdb_getName(x, D_006D9B88, Octaword_fromText(D_006D9A88));
    out->n[18] = exdb_getName(x, D_006D9B90, Octaword_fromText(D_006D9A88));
    out->n[19] = exdb_getName(x, D_006D9B98, Octaword_fromText(D_006D9A88));
    out->n[20] = exdb_getName(x, D_006D9BA0, Octaword_fromText(D_006D9A88));
    out->n[21] = exdb_getName(x, D_006D9BA8, Octaword_fromText(D_006D9A88));
    out->n[22] = exdb_getName(x, D_006D9BB0, Octaword_fromText(D_006D9A88));
    out->n[23] = exdb_getName(x, D_006D9BB8, Octaword_fromText(D_006D9A88));
    out->n[24] = exdb_getName(x, D_006D9BC8, Octaword_fromText(D_006D9A88));
    out->n[25] = exdb_getName(x, D_006D9BD8, Octaword_fromText(D_006D9A88));
    out->f[0] = exdb_getFloat(x, D_006D9BE8, 1.0f);
    out->f[1] = exdb_getFloat(x, D_006D9BF8, 120.0f);
    out->f[2] = exdb_getFloat(x, D_006D9C08, 0.33f);
    out->f[3] = exdb_getFloat(x, D_006D9C18, 10.0f);
    out->f[4] = exdb_getFloat(x, D_006D9C30, 3.0f);
    out->f[5] = exdb_getFloat(x, D_006D9C48, 12.0f);
    out->f[6] = exdb_getFloat(x, D_006D9C50, 30.0f);
    out->f[7] = exdb_getFloat(x, D_006D9C60, 2.0f);
    out->f[8] = exdb_getFloat(x, D_006D9C78, 0.0f);
    out->f[9] = exdb_getFloat(x, D_006D9C88, 6.0f);
    out->f[10] = exdb_getFloat(x, D_006D9C98, 60.0f);
    out->f[11] = exdb_getFloat(x, D_006D9CA0, 10.0f);
    out->f[12] = exdb_getFloat(x, D_006D9CA8, 2.0f);
    out->f[13] = exdb_getFloat(x, D_006D9CB8, 30.0f);
    out->f[14] = exdb_getFloat(x, D_006D9CC8, 20.0f);
    out->f[15] = exdb_getFloat(x, D_006D9CD8, 120.0f);
    out->f[16] = exdb_getFloat(x, D_006D9CE8, 0.0f);
    out->f[17] = exdb_getFloat(x, D_006D9CF8, 20.0f);
    out->f[18] = exdb_getFloat(x, D_006D9D08, 40.0f);
    out->f[19] = exdb_getFloat(x, D_006D9D18, 60.0f);
    out->f[20] = exdb_getFloat(x, D_006D9D28, 80.0f);
    out->f[21] = exdb_getFloat(x, D_006D9D38, 100.0f);
    out->f[22] = exdb_getFloat(x, D_006D9D48, 120.0f);
    out->f[23] = exdb_getFloat(x, D_006D9D58, 140.0f);
    out->f[24] = exdb_getFloat(x, D_006D9D68, 150.0f);
    out->f[25] = exdb_getFloat(x, D_006D9D78, 160.0f);
    out->f[26] = exdb_getFloat(x, D_006D9D88, 170.0f);
    out->f[27] = exdb_getFloat(x, D_006D9D98, 3.0f);
    out->f[28] = exdb_getFloat(x, D_006D9DB0, 20.0f);
    out->f[29] = exdb_getFloat(x, D_006D9DC0, 12.0f);
    out->i[0] = exdb_getInt(x, D_006D9DD0, -1);
}
