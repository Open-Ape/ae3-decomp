#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n; s32 v; };

extern "C" {
extern char D_006D6F38[];
extern char D_006D6F40[];
extern char D_006D6F48[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills one area sound: its name and the offset that is added to an address of the sound system, 100000 if the cell is
 * empty. */
extern "C" void Exdbarea_se_table_readRow(void *self, Out *out, void *x)
{
    out->n = exdb_getName(x, D_006D6F40, Octaword_fromText(D_006D6F38));
    out->v = exdb_getInt(x, D_006D6F48, 100000);
}
