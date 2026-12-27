#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[19]; };

extern "C" {
extern char D_006D8BA8[];
extern char D_006D8BB0[];
extern char D_006D8BB8[];
extern char D_006D8BC8[];
extern char D_006D8BE0[];
extern char D_006D8BF8[];
extern char D_006D8C10[];
extern char D_006D8C28[];
extern char D_006D8C40[];
extern char D_006D8C50[];
extern char D_006D8C60[];
extern char D_006D8C80[];
extern char D_006D8C98[];
extern char D_006D8CB0[];
extern char D_006D8CC8[];
extern char D_006D8CE0[];
extern char D_006D8CF8[];
extern char D_006D8D10[];
extern char D_006D8D28[];
extern char D_006D8D40[];
extern char D_006D8D50[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row: its name and 19 decimal numbers for the scaling and thresholds of damage and for impacts, 0 if a cell
 * is empty. */
extern "C" void ExdbEnemyConfig_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006D8BB0, Octaword_fromText(D_006D8BA8));
    out->f[0] = exdb_getFloat(x, D_006D8BB8, 0.0f);
    out->f[1] = exdb_getFloat(x, D_006D8BC8, 0.0f);
    out->f[2] = exdb_getFloat(x, D_006D8BE0, 0.0f);
    out->f[3] = exdb_getFloat(x, D_006D8BF8, 0.0f);
    out->f[4] = exdb_getFloat(x, D_006D8C10, 0.0f);
    out->f[5] = exdb_getFloat(x, D_006D8C28, 0.0f);
    out->f[6] = exdb_getFloat(x, D_006D8C40, 0.0f);
    out->f[7] = exdb_getFloat(x, D_006D8C50, 0.0f);
    out->f[8] = exdb_getFloat(x, D_006D8C60, 0.0f);
    out->f[9] = exdb_getFloat(x, D_006D8C80, 0.0f);
    out->f[10] = exdb_getFloat(x, D_006D8C98, 0.0f);
    out->f[11] = exdb_getFloat(x, D_006D8CB0, 0.0f);
    out->f[12] = exdb_getFloat(x, D_006D8CC8, 0.0f);
    out->f[13] = exdb_getFloat(x, D_006D8CE0, 0.0f);
    out->f[14] = exdb_getFloat(x, D_006D8CF8, 0.0f);
    out->f[15] = exdb_getFloat(x, D_006D8D10, 0.0f);
    out->f[16] = exdb_getFloat(x, D_006D8D28, 0.0f);
    out->f[17] = exdb_getFloat(x, D_006D8D40, 0.0f);
    out->f[18] = exdb_getFloat(x, D_006D8D50, 0.0f);
}
