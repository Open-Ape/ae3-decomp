#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name a;
    Name b;
    f32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64;
};

extern "C" {
extern char D_006DA140[];
extern char D_006DA148[];
extern char D_006DA150[];
extern char D_006DA160[];
extern char D_006DA168[];
extern char D_006DA178[];
extern char D_006DA180[];
extern char D_006DA190[];
extern char D_006DA198[];
extern char D_006DA1A8[];
extern char D_006DA1B0[];
extern char D_006DA1C0[];
extern char D_006DA1C8[];
extern char D_006DA1D8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one shadow setting from the file: form, height, opacity, start and end in x, y and z, and radius, with
 * defaults for missing values. */
extern "C" void Exdbtrap_slut_readRow(void *self, Param *out, void *x)
{
    out->a = exdb_getName(x, D_006DA148, Octaword_fromText(D_006DA140));
    out->b = exdb_getName(x, D_006DA160, Octaword_fromText(D_006DA150));
    out->f40 = exdb_getFloat(x, D_006DA168, 0.5f);
    out->f44 = exdb_getFloat(x, D_006DA178, 0.0f);
    out->f48 = exdb_getFloat(x, D_006DA180, 0.0f);
    out->f4C = exdb_getFloat(x, D_006DA190, 10.0f);
    out->f50 = exdb_getFloat(x, D_006DA198, -10.0f);
    out->f54 = exdb_getFloat(x, D_006DA1A8, 0.0f);
    out->f58 = exdb_getFloat(x, D_006DA1B0, 0.0f);
    out->f5C = exdb_getFloat(x, D_006DA1C0, 0.0f);
    out->f60 = exdb_getFloat(x, D_006DA1C8, 0.0f);
    out->f64 = exdb_getFloat(x, D_006DA1D8, 0.0f);
}
