#include "common.h"

struct Name { u128 a, b; };

struct Params {
    Name n[14];
    f32 f[33];
    s32 i[6];
};

extern "C" {
extern char D_006D8DC8[];
extern char D_006D8DD0[];
extern char D_006D8DD8[];
extern char D_006D8DE0[];
extern char D_006D8DF0[];
extern char D_006D8E00[];
extern char D_006D8E18[];
extern char D_006D8E28[];
extern char D_006D8E38[];
extern char D_006D8E50[];
extern char D_006D8E60[];
extern char D_006D8E70[];
extern char D_006D8E80[];
extern char D_006D8E90[];
extern char D_006D8EA0[];
extern char D_006D8EB0[];
extern char D_006D8EC0[];
extern char D_006D8ED0[];
extern char D_006D8EE8[];
extern char D_006D8F00[];
extern char D_006D8F10[];
extern char D_006D8F20[];
extern char D_006D8F30[];
extern char D_006D8F48[];
extern char D_006D8F58[];
extern char D_006D8F68[];
extern char D_006D8F78[];
extern char D_006D8F88[];
extern char D_006D8F90[];
extern char D_006D8FA0[];
extern char D_006D8FB0[];
extern char D_006D8FC8[];
extern char D_006D8FE0[];
extern char D_006D8FF0[];
extern char D_006D9008[];
extern char D_006D9020[];
extern char D_006D9028[];
extern char D_006D9038[];
extern char D_006D9050[];
extern char D_006D9068[];
extern char D_006D9078[];
extern char D_006D9088[];
extern char D_006D90A0[];
extern char D_006D90B8[];
extern char D_006D90C8[];
extern char D_006D90D8[];
extern char D_006D90F0[];
extern char D_006D9108[];
extern char D_006D9118[];
extern char D_006D9120[];
extern char D_006D9138[];
extern char D_006D9148[];
extern char D_006D9150[];
extern char D_006D9158[];
extern char D_006D9168[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 d) throw();
s32 exdb_getInt(void *x, const char *s, s32 d) throw();
}

/* Fills one enemy profile: 14 names such as model and animations, 33 decimal numbers for moving, seeing and attacking,
 * and 6 whole numbers such as life. */
extern "C" void ExdbEnemyProfile_readRow(void *self, Params *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006D8DD8, Octaword_fromText(D_006D8DC8));
    out->n[1] = exdb_getName(x, D_006D8DE0, Octaword_fromText(D_006D8DD0));
    out->n[2] = exdb_getName(x, D_006D8DF0, Octaword_fromText(D_006D8DD0));
    out->n[3] = exdb_getName(x, D_006D8E00, Octaword_fromText(D_006D8DD0));
    out->n[4] = exdb_getName(x, D_006D8E18, Octaword_fromText(D_006D8DD0));
    out->n[5] = exdb_getName(x, D_006D8E28, Octaword_fromText(D_006D8DD0));
    out->n[6] = exdb_getName(x, D_006D8E38, Octaword_fromText(D_006D8DD0));
    out->n[7] = exdb_getName(x, D_006D8E50, Octaword_fromText(D_006D8DD0));
    out->n[8] = exdb_getName(x, D_006D8E60, Octaword_fromText(D_006D8DD0));
    out->n[9] = exdb_getName(x, D_006D8E70, Octaword_fromText(D_006D8DD0));
    out->n[10] = exdb_getName(x, D_006D8E80, Octaword_fromText(D_006D8DD0));
    out->n[11] = exdb_getName(x, D_006D8E90, Octaword_fromText(D_006D8DD0));
    out->n[12] = exdb_getName(x, D_006D8EA0, Octaword_fromText(D_006D8DD0));
    out->n[13] = exdb_getName(x, D_006D8EB0, Octaword_fromText(D_006D8DD0));
    out->f[0] = exdb_getFloat(x, D_006D8EC0, 0.0f);
    out->f[1] = exdb_getFloat(x, D_006D8ED0, 0.0f);
    out->f[2] = exdb_getFloat(x, D_006D8EE8, 0.0f);
    out->f[3] = exdb_getFloat(x, D_006D8F00, 0.0f);
    out->f[4] = exdb_getFloat(x, D_006D8F10, 0.0f);
    out->f[5] = exdb_getFloat(x, D_006D8F20, 0.0f);
    out->f[6] = exdb_getFloat(x, D_006D8F30, 0.0f);
    out->f[7] = exdb_getFloat(x, D_006D8F48, 0.0f);
    out->f[8] = exdb_getFloat(x, D_006D8F58, 0.0f);
    out->f[9] = exdb_getFloat(x, D_006D8F68, 0.0f);
    out->f[10] = exdb_getFloat(x, D_006D8F78, 0.0f);
    out->f[11] = exdb_getFloat(x, D_006D8F88, 0.0f);
    out->f[12] = exdb_getFloat(x, D_006D8F90, 0.0f);
    out->f[13] = exdb_getFloat(x, D_006D8FA0, 0.0f);
    out->f[14] = exdb_getFloat(x, D_006D8FB0, 0.0f);
    out->f[15] = exdb_getFloat(x, D_006D8FC8, 0.0f);
    out->f[16] = exdb_getFloat(x, D_006D8FE0, 0.0f);
    out->f[17] = exdb_getFloat(x, D_006D8FF0, 0.0f);
    out->f[18] = exdb_getFloat(x, D_006D9008, 0.0f);
    out->f[19] = exdb_getFloat(x, D_006D9020, 1.0f);
    out->f[20] = exdb_getFloat(x, D_006D9028, 0.0f);
    out->f[21] = exdb_getFloat(x, D_006D9038, 0.0f);
    out->f[22] = exdb_getFloat(x, D_006D9050, 0.0f);
    out->f[23] = exdb_getFloat(x, D_006D9068, 0.0f);
    out->f[24] = exdb_getFloat(x, D_006D9078, 0.0f);
    out->f[25] = exdb_getFloat(x, D_006D9088, 0.0f);
    out->f[26] = exdb_getFloat(x, D_006D90A0, 0.0f);
    out->f[27] = exdb_getFloat(x, D_006D90B8, 0.0f);
    out->f[28] = exdb_getFloat(x, D_006D90C8, 0.0f);
    out->f[29] = exdb_getFloat(x, D_006D90D8, 0.0f);
    out->f[30] = exdb_getFloat(x, D_006D90F0, 0.0f);
    out->f[31] = exdb_getFloat(x, D_006D9108, 0.0f);
    out->f[32] = exdb_getFloat(x, D_006D9118, 1.0f);
    out->i[0] = exdb_getInt(x, D_006D9120, 1);
    out->i[1] = exdb_getInt(x, D_006D9138, 1);
    out->i[2] = exdb_getInt(x, D_006D9148, 1);
    out->i[3] = exdb_getInt(x, D_006D9150, 0);
    out->i[4] = exdb_getInt(x, D_006D9158, 0);
    out->i[5] = exdb_getInt(x, D_006D9168, 0);
}
