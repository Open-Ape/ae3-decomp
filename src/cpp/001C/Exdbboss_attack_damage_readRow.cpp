#include "common.h"

struct Name { u128 a, b; };
struct Out { Name a, b; f32 f40; };

extern "C" {
extern char D_006D7F78[];
extern char D_006D7F80[];
extern char D_006D7F88[];
extern char D_006D7F90[];
extern char D_006D7FA0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row from the file by column names, with defaults for missing cells: the name of the attack, its attribute
 * (the kind of the hit) and its damage. */
extern "C" void Exdbboss_attack_damage_readRow(void *self, Out *out, void *x)
{
    out->a = exdb_getName(x, D_006D7F80, Octaword_fromText(D_006D7F78));
    out->b = exdb_getName(x, D_006D7F90, Octaword_fromText(D_006D7F88));
    out->f40 = exdb_getFloat(x, D_006D7FA0, 0.0f);
}
