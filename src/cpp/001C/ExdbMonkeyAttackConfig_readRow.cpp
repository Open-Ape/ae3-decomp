#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n0, n1, n2, n3; f32 f80, f84, f88, f8C, f90; };

extern "C" {
extern char D_006D9608[];
extern char D_006D9610[];
extern char D_006D9618[];
extern char D_006D9620[];
extern char D_006D9630[];
extern char D_006D9638[];
extern char D_006D9640[];
extern char D_006D9650[];
extern char D_006D9660[];
extern char D_006D9668[];
extern char D_006D9670[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one monkey attack: animation and its rate, attribute, mark, repeats, power, radius and
 * velocity, with defaults for missing cells. */
extern "C" void ExdbMonkeyAttackConfig_readRow(void *self, Out *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D9618, Octaword_fromText(D_006D9608));
    out->n1 = exdb_getName(x, D_006D9620, Octaword_fromText(D_006D9610));
    out->n2 = exdb_getName(x, D_006D9630, Octaword_fromText(D_006D9610));
    out->n3 = exdb_getName(x, D_006D9638, Octaword_fromText(D_006D9610));
    out->f80 = exdb_getFloat(x, D_006D9640, 1.0f);
    out->f84 = exdb_getFloat(x, D_006D9650, 1.0f);
    out->f88 = exdb_getFloat(x, D_006D9660, 10.0f);
    out->f8C = exdb_getFloat(x, D_006D9668, 8.0f);
    out->f90 = exdb_getFloat(x, D_006D9670, 20.0f);
}
