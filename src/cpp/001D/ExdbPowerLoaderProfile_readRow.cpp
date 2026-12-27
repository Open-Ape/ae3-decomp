#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f20, f24, f28; };

extern "C" {
extern char D_006D9FF8[];
extern char D_006DA000[];
extern char D_006DA008[];
extern char D_006DA018[];
extern char D_006DA020[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one profile of a power loader from the file: name, hit stop time, life and the time in which it cannot be
 * broken; missing numbers become 0. */
extern "C" void ExdbPowerLoaderProfile_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006DA000, Octaword_fromText(D_006D9FF8));
    out->f20 = exdb_getFloat(x, D_006DA008, 0.0f);
    out->f24 = exdb_getFloat(x, D_006DA018, 0.0f);
    out->f28 = exdb_getFloat(x, D_006DA020, 0.0f);
}
