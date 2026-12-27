#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34;
    s32 i38;
};

extern "C" {
extern char D_006D6EC0[];
extern char D_006D6EC8[];
extern char D_006D6ED0[];
extern char D_006D6ED8[];
extern char D_006D6EE0[];
extern char D_006D6EE8[];
extern char D_006D6EF0[];
extern char D_006D6EF8[];
extern char D_006D6F00[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(u8 *, const char *, s32);
}

/* Fills one character: name, six decimal values without telling names, 50.0 if the cell is empty, and an index. */
extern "C" void ExdbApeThrowCharParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D6EC8, Octaword_fromText(D_006D6EC0));
    out->f20 = exdb_getFloat(x, D_006D6ED0, 50.0f);
    out->f24 = exdb_getFloat(x, D_006D6ED8, 50.0f);
    out->f28 = exdb_getFloat(x, D_006D6EE0, 50.0f);
    out->f2C = exdb_getFloat(x, D_006D6EE8, 50.0f);
    out->f30 = exdb_getFloat(x, D_006D6EF0, 50.0f);
    out->f34 = exdb_getFloat(x, D_006D6EF8, 50.0f);
    out->i38 = exdb_getInt(x, D_006D6F00, 0);
}
