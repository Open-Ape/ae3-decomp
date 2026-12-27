#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90;
    s32 count;
};

extern "C" {
extern char D_006D7A30[];
extern char D_006D7A38[];
extern char D_006D7A40[];
extern char D_006D7A58[];
extern char D_006D7A68[];
extern char D_006D7A78[];
extern char D_006D7A90[];
extern char D_006D7AA0[];
extern char D_006D7AB0[];
extern char D_006D7AC0[];
extern char D_006D7AD0[];
extern char D_006D7AE0[];
extern char D_006D7AF0[];
extern char D_006D7B00[];
extern char D_006D7B10[];
extern char D_006D7B20[];
extern char D_006D7B30[];
extern char D_006D7B40[];
extern char D_006D7B50[];
extern char D_006D7B60[];
extern char D_006D7B68[];
extern char D_006D7B70[];
extern char D_006D7B78[];
extern char D_006D7B88[];
extern char D_006D7B98[];
extern char D_006D7BA8[];
extern char D_006D7BB8[];
extern char D_006D7BC8[];
extern char D_006D7BE0[];
extern char D_006D7BF0[];
extern char D_006D7C00[];
extern char D_006D7C10[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(u8 *, const char *, s32);
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 29 decimal numbers and 1
 * whole number, such as yelHPMax, JanetJumpTime and emZakoMax. */
extern "C" void Exdbb_YellowParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D7A38, Octaword_fromText(D_006D7A30));
    out->f20 = exdb_getFloat(x, D_006D7A40, 0.0f);
    out->f24 = exdb_getFloat(x, D_006D7A58, 0.0f);
    out->f28 = exdb_getFloat(x, D_006D7A68, 0.0f);
    out->f2C = exdb_getFloat(x, D_006D7A78, 0.0f);
    out->f30 = exdb_getFloat(x, D_006D7A90, 2.0f);
    out->f34 = exdb_getFloat(x, D_006D7AA0, 2.0f);
    out->f38 = exdb_getFloat(x, D_006D7AB0, 25.0f);
    out->f3C = exdb_getFloat(x, D_006D7AC0, 5.0f);
    out->f40 = exdb_getFloat(x, D_006D7AD0, 0.0f);
    out->f44 = exdb_getFloat(x, D_006D7AE0, 0.0f);
    out->f48 = exdb_getFloat(x, D_006D7AF0, 0.0f);
    out->f4C = exdb_getFloat(x, D_006D7B00, 0.1f);
    out->f50 = exdb_getFloat(x, D_006D7B10, 20.0f);
    out->f54 = exdb_getFloat(x, D_006D7B20, 0.0f);
    out->f58 = exdb_getFloat(x, D_006D7B30, 0.0f);
    out->f5C = exdb_getFloat(x, D_006D7B40, 0.0f);
    out->f60 = exdb_getFloat(x, D_006D7B50, 2.0f);
    out->f64 = exdb_getFloat(x, D_006D7B60, 16.0f);
    out->f68 = exdb_getFloat(x, D_006D7B68, 0.5f);
    out->f6C = exdb_getFloat(x, D_006D7B70, 200.0f);
    out->f70 = exdb_getFloat(x, D_006D7B78, 0.0f);
    out->f74 = exdb_getFloat(x, D_006D7B88, 0.0f);
    out->f78 = exdb_getFloat(x, D_006D7B98, 0.0f);
    out->f7C = exdb_getFloat(x, D_006D7BA8, 2.0f);
    out->f80 = exdb_getFloat(x, D_006D7BB8, 2.0f);
    out->f84 = exdb_getFloat(x, D_006D7BC8, 50.0f);
    out->f88 = exdb_getFloat(x, D_006D7BE0, 0.0f);
    out->f8C = exdb_getFloat(x, D_006D7BF0, 0.0f);
    out->f90 = exdb_getFloat(x, D_006D7C00, 100.0f);
    out->count = exdb_getInt(x, D_006D7C10, 3);
}
