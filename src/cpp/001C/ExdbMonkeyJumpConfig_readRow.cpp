#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n20, n40; f32 f60, f64, f68, f6C, f70; };

extern "C" {
extern char D_006D9848[];
extern char D_006D9850[];
extern char D_006D9858[];
extern char D_006D9860[];
extern char D_006D9870[];
extern char D_006D9878[];
extern char D_006D9880[];
extern char D_006D9890[];
extern char D_006D9898[];
extern char D_006D98A8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one monkey jump: animation, options, gravity, length, height offset and speed limits, with
 * defaults for missing cells. */
extern "C" void ExdbMonkeyJumpConfig_readRow(void *self, Out *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D9858, Octaword_fromText(D_006D9848));
    out->n20 = exdb_getName(x, D_006D9860, Octaword_fromText(D_006D9850));
    out->n40 = exdb_getName(x, D_006D9870, Octaword_fromText(D_006D9850));
    out->f60 = exdb_getFloat(x, D_006D9878, 250.0f);
    out->f64 = exdb_getFloat(x, D_006D9880, 1.5f);
    out->f68 = exdb_getFloat(x, D_006D9890, 1.0f);
    out->f6C = exdb_getFloat(x, D_006D9898, 6.0f);
    out->f70 = exdb_getFloat(x, D_006D98A8, 100.0f);
}
