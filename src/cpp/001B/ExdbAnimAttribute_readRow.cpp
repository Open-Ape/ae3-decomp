#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a; f32 f; };

extern "C" {
extern char D_006D6B60[];
extern char D_006D6B68[];
extern char D_006D6B70[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 d) throw();
}

/* Fills the entry of one motion: its name and its speed as a factor, 1.0 if the cell is empty. */
extern "C" void ExdbAnimAttribute_readRow(void *self, Out *out, void *x)
{
    out->a = exdb_getName(x, D_006D6B68, Octaword_fromText(D_006D6B60));
    out->f = exdb_getFloat(x, D_006D6B70, 1.0f);
}
