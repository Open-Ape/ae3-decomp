#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
};

extern "C" {
extern char D_006D7FD0[];
extern char D_006D7FD8[];
extern char D_006D7FE0[];
extern char D_006D7FE8[];
extern char D_006D7FF0[];
extern char D_006D7FF8[];
extern char D_006D8000[];
extern char D_006D8008[];
extern char D_006D8010[];
extern char D_006D8018[];
extern char D_006D8020[];
extern char D_006D8028[];
extern char D_006D8030[];
extern char D_006D8038[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and the decimal numbers RATE
 * and T_00 to T_10. */
extern "C" void Exdbboss_float_tbl_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D7FD8, Octaword_fromText(D_006D7FD0));
    out->f20 = exdb_getFloat(x, D_006D7FE0, 1.0f);
    out->f24 = exdb_getFloat(x, D_006D7FE8, 0.0f);
    out->f28 = exdb_getFloat(x, D_006D7FF0, 0.0f);
    out->f2C = exdb_getFloat(x, D_006D7FF8, 0.0f);
    out->f30 = exdb_getFloat(x, D_006D8000, 0.0f);
    out->f34 = exdb_getFloat(x, D_006D8008, 0.0f);
    out->f38 = exdb_getFloat(x, D_006D8010, 0.0f);
    out->f3C = exdb_getFloat(x, D_006D8018, 0.0f);
    out->f40 = exdb_getFloat(x, D_006D8020, 0.0f);
    out->f44 = exdb_getFloat(x, D_006D8028, 0.0f);
    out->f48 = exdb_getFloat(x, D_006D8030, 0.0f);
    out->f4C = exdb_getFloat(x, D_006D8038, 0.0f);
}
