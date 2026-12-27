#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f20, f24, f28; s32 i2C, i30, i34; };

extern "C" {
extern char D_006D9E48[];
extern char D_006D9E50[];
extern char D_006D9E58[];
extern char D_006D9E68[];
extern char D_006D9E70[];
extern char D_006D9E88[];
extern char D_006D9E98[];
extern char D_006D9EA8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills the settings of one monkey UFO: life, hit stop time, time without damage and three weapon numbers, 0 where a
 * cell is missing. */
extern "C" void ExdbMonkeyUfoProfile_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006D9E50, Octaword_fromText(D_006D9E48));
    out->f20 = exdb_getFloat(x, D_006D9E58, 0.0f);
    out->f24 = exdb_getFloat(x, D_006D9E68, 0.0f);
    out->f28 = exdb_getFloat(x, D_006D9E70, 0.0f);
    out->i2C = exdb_getInt(x, D_006D9E88, 0);
    out->i30 = exdb_getInt(x, D_006D9E98, 0);
    out->i34 = exdb_getInt(x, D_006D9EA8, 0);
}
