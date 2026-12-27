#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n1, n2, n3, n4, n5, n6; f32 f[7]; };

extern "C" {
extern char D_006D9EE0[];
extern char D_006D9EE8[];
extern char D_006D9EF0[];
extern char D_006D9EF8[];
extern char D_006D9F08[];
extern char D_006D9F18[];
extern char D_006D9F28[];
extern char D_006D9F38[];
extern char D_006D9F48[];
extern char D_006D9F58[];
extern char D_006D9F68[];
extern char D_006D9F78[];
extern char D_006D9F88[];
extern char D_006D9F98[];
extern char D_006D9FA8[];
extern char D_006D9FB8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one monkey weapon: animations, name and mark of the weapon, repeats, shot length and spread,
 * swing and trigger rate, with defaults for missing cells. */
extern "C" void ExdbMonkeyWeaponConfig_readRow(void *self, Out *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D9EF0, Octaword_fromText(D_006D9EE0));
    out->n1 = exdb_getName(x, D_006D9EF8, Octaword_fromText(D_006D9EE8));
    out->n2 = exdb_getName(x, D_006D9F08, Octaword_fromText(D_006D9EE8));
    out->n3 = exdb_getName(x, D_006D9F18, Octaword_fromText(D_006D9EE8));
    out->n4 = exdb_getName(x, D_006D9F28, Octaword_fromText(D_006D9EE8));
    out->n5 = exdb_getName(x, D_006D9F38, Octaword_fromText(D_006D9EE8));
    out->n6 = exdb_getName(x, D_006D9F48, Octaword_fromText(D_006D9EE8));
    out->f[0] = exdb_getFloat(x, D_006D9F58, 1.0f);
    out->f[1] = exdb_getFloat(x, D_006D9F68, 1.0f);
    out->f[2] = exdb_getFloat(x, D_006D9F78, 0.0f);
    out->f[3] = exdb_getFloat(x, D_006D9F88, 0.0f);
    out->f[4] = exdb_getFloat(x, D_006D9F98, 0.0f);
    out->f[5] = exdb_getFloat(x, D_006D9FA8, 0.0f);
    out->f[6] = exdb_getFloat(x, D_006D9FB8, 0.0f);
}
