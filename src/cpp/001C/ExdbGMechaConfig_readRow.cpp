#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; f32 x, y; };

extern "C" {
extern char D_006D95C0[];
extern char D_006D95C8[];
extern char D_006D95D0[];
extern char D_006D95D8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row with its name and the two damage values, which are 0 if their cells are missing. */
extern "C" void ExdbGMechaConfig_readRow(void *self, Out *out, void *x)
{
    out->n = exdb_getName(x, D_006D95C8, Octaword_fromText(D_006D95C0));
    out->x = exdb_getFloat(x, D_006D95D0, 0.0f);
    out->y = exdb_getFloat(x, D_006D95D8, 0.0f);
}
