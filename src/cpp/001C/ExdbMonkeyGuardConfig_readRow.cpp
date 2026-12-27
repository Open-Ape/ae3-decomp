#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n1, n2, n3, n4; f32 fA0, fA4; };

extern "C" {
extern char D_006D97A8[];
extern char D_006D97B0[];
extern char D_006D97B8[];
extern char D_006D97C0[];
extern char D_006D97D0[];
extern char D_006D97E0[];
extern char D_006D97F0[];
extern char D_006D9800[];
extern char D_006D9810[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one monkey guard: animations, the event that follows, the shield model, the animation rate and
 * the guard length, with defaults for missing cells. */
extern "C" void ExdbMonkeyGuardConfig_readRow(void *self, Out *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D97B8, Octaword_fromText(D_006D97A8));
    out->n1 = exdb_getName(x, D_006D97C0, Octaword_fromText(D_006D97B0));
    out->n2 = exdb_getName(x, D_006D97D0, Octaword_fromText(D_006D97B0));
    out->n3 = exdb_getName(x, D_006D97E0, Octaword_fromText(D_006D97B0));
    out->n4 = exdb_getName(x, D_006D97F0, Octaword_fromText(D_006D97B0));
    out->fA0 = exdb_getFloat(x, D_006D9800, 1.0f);
    out->fA4 = exdb_getFloat(x, D_006D9810, 1.0f);
}
