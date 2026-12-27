#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; f32 f20; s32 i24; };

extern "C" {
extern char D_006D8D80[];
extern char D_006D8D88[];
extern char D_006D8D90[];
extern char D_006D8D98[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 d) throw();
s32 exdb_getInt(void *x, const char *s, s32 d) throw();
}

/* Fills one impact: its name, its radius and its damage, 0 if a cell is empty. */
extern "C" void ExdbEnemyImpact_readRow(void *self, Out *out, void *x)
{
    out->n = exdb_getName(x, D_006D8D88, Octaword_fromText(D_006D8D80));
    out->f20 = exdb_getFloat(x, D_006D8D90, 0.0f);
    out->i24 = exdb_getInt(x, D_006D8D98, 0);
}
