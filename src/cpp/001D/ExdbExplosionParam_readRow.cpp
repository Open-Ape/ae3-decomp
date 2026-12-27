#include "common.h"

struct Name { u128 a, b; };
struct Out { Name n[6]; f32 f[6]; s32 iD8; };

extern "C" {
extern char D_006DA820[];
extern char D_006DA828[];
extern char D_006DA830[];
extern char D_006DA838[];
extern char D_006DA848[];
extern char D_006DA850[];
extern char D_006DA860[];
extern char D_006DA868[];
extern char D_006DA878[];
extern char D_006DA880[];
extern char D_006DA888[];
extern char D_006DA898[];
extern char D_006DA8A8[];
extern char D_006DA8B8[];
extern char D_006DA8C8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills the settings of one explosion from the file: effects, sounds, angle, damage, life time, smallest and largest
 * radius and the wall check, with defaults for missing values. */
extern "C" void ExdbExplosionParam_readRow(void *self, Out *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006DA830, Octaword_fromText(D_006DA820));
    out->n[1] = exdb_getName(x, D_006DA838, Octaword_fromText(D_006DA828));
    out->n[2] = exdb_getName(x, D_006DA848, Octaword_fromText(D_006DA828));
    out->n[3] = exdb_getName(x, D_006DA850, Octaword_fromText(D_006DA828));
    out->n[4] = exdb_getName(x, D_006DA860, Octaword_fromText(D_006DA828));
    out->n[5] = exdb_getName(x, D_006DA868, Octaword_fromText(D_006DA828));
    out->f[0] = exdb_getFloat(x, D_006DA878, -1.0f);
    out->f[1] = exdb_getFloat(x, D_006DA880, 1.0f);
    out->f[2] = exdb_getFloat(x, D_006DA888, 1.0f);
    out->f[3] = exdb_getFloat(x, D_006DA898, 1.0f);
    out->f[4] = exdb_getFloat(x, D_006DA8A8, 1.0f);
    out->f[5] = exdb_getFloat(x, D_006DA8B8, 1.0f);
    out->iD8 = exdb_getInt(x, D_006DA8C8, 0);
}
