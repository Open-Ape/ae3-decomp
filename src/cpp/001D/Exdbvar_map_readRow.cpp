#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a, b; f32 f40; s32 i44; };

extern "C" {
extern char D_006DA210[];
extern char D_006DA218[];
extern char D_006DA220[];
extern char D_006DA228[];
extern char D_006DA238[];
extern char D_006DA248[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills one named setting from the file, which can hold a text, a decimal number and a whole number; missing values
 * become empty or 0. */
extern "C" void Exdbvar_map_readRow(void *self, Out *out, void *x)
{
    out->a = exdb_getName(x, D_006DA218, Octaword_fromText(D_006DA210));
    out->b = exdb_getName(x, D_006DA228, Octaword_fromText(D_006DA220));
    out->f40 = exdb_getFloat(x, D_006DA238, 0.0f);
    out->i44 = exdb_getInt(x, D_006DA248, 0);
}
