#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name n0;
    Name n1;
    Name n2;
    Name n3;
    Name n4;
    f32 f;
};

extern "C" {
extern char D_006D64B0[];
extern char D_006D64B8[];
extern char D_006D64C0[];
extern char D_006D64C8[];
extern char D_006D64D0[];
extern char D_006D64D8[];
extern char D_006D64E0[];
extern char D_006D64E8[];
extern char D_006D64F0[];
extern char D_006D64F8[];
extern char D_006D6500[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one piece of music: its name, the names of the midi, bd and hd files, the reverb and the volume factor, with
 * defaults for empty cells. */
extern "C" void ExdbBgmDesc_readRow(void *self, Param *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D64B8, Octaword_fromText(D_006D64B0));
    out->n1 = exdb_getName(x, D_006D64C8, Octaword_fromText(D_006D64C0));
    out->n2 = exdb_getName(x, D_006D64D8, Octaword_fromText(D_006D64D0));
    out->n3 = exdb_getName(x, D_006D64E8, Octaword_fromText(D_006D64E0));
    out->n4 = exdb_getName(x, D_006D64F8, Octaword_fromText(D_006D64F0));
    out->f = exdb_getFloat(x, D_006D6500, 1.0f);
}
