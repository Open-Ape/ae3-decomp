#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n[8]; };

extern "C" {
extern char D_006DB078[];
extern char D_006DB080[];
extern char D_006DB088[];
extern char D_006DB090[];
extern char D_006DB098[];
extern char D_006DB0A8[];
extern char D_006DB0B8[];
extern char D_006DB0C8[];
extern char D_006DB0D8[];
extern char D_006DB0F0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
}

/* Reads one line of wallattr.exdb: flags, effects of steps and hits, hit sound and ending for sound names; missing or
 * empty values get a default. */
extern "C" void ExdbWallAttr_readRow(void *self, Out *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006DB088, Octaword_fromText(D_006DB078));
    out->n[1] = exdb_getName(x, D_006DB090, Octaword_fromText(D_006DB080));
    out->n[2] = exdb_getName(x, D_006DB098, Octaword_fromText(D_006DB080));
    out->n[3] = exdb_getName(x, D_006DB0A8, Octaword_fromText(D_006DB080));
    out->n[4] = exdb_getName(x, D_006DB0B8, Octaword_fromText(D_006DB080));
    out->n[5] = exdb_getName(x, D_006DB0C8, Octaword_fromText(D_006DB080));
    out->n[6] = exdb_getName(x, D_006DB0D8, Octaword_fromText(D_006DB080));
    out->n[7] = exdb_getName(x, D_006DB0F0, Octaword_fromText(D_006DB080));
}
