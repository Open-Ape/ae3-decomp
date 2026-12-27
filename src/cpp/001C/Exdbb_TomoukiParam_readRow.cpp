#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40;
};

extern "C" {
extern char D_006D7930[];
extern char D_006D7938[];
extern char D_006D7940[];
extern char D_006D7950[];
extern char D_006D7960[];
extern char D_006D7970[];
extern char D_006D7978[];
extern char D_006D7990[];
extern char D_006D79A8[];
extern char D_006D79C0[];
extern char D_006D79D8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 9 decimal numbers, such
 * as hpMax, MoveSpeed and missileRiseGravity. */
extern "C" void Exdbb_TomoukiParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D7938, Octaword_fromText(D_006D7930));
    out->f20 = exdb_getFloat(x, D_006D7940, 200.0f);
    out->f24 = exdb_getFloat(x, D_006D7950, 100.0f);
    out->f28 = exdb_getFloat(x, D_006D7960, 2.0f);
    out->f2C = exdb_getFloat(x, D_006D7970, 300.0f);
    out->f30 = exdb_getFloat(x, D_006D7978, -200.0f);
    out->f34 = exdb_getFloat(x, D_006D7990, 98.0f);
    out->f38 = exdb_getFloat(x, D_006D79A8, 200.0f);
    out->f3C = exdb_getFloat(x, D_006D79C0, 500.0f);
    out->f40 = exdb_getFloat(x, D_006D79D8, 98.0f);
}
