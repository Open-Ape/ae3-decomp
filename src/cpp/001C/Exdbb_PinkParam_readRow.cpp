#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
};

extern "C" {
extern char D_006D73C8[];
extern char D_006D73D0[];
extern char D_006D73D8[];
extern char D_006D73F0[];
extern char D_006D7400[];
extern char D_006D7418[];
extern char D_006D7430[];
extern char D_006D7448[];
extern char D_006D7458[];
extern char D_006D7468[];
extern char D_006D7480[];
extern char D_006D7498[];
extern char D_006D74A8[];
extern char D_006D74B8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 12 decimal numbers, such
 * as Pink_hpMax, Object_gravity and pink_TraceSpeed. */
extern "C" void Exdbb_PinkParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D73D0, Octaword_fromText(D_006D73C8));
    out->f20 = exdb_getFloat(x, D_006D73D8, 20.0f);
    out->f24 = exdb_getFloat(x, D_006D73F0, 980.0f);
    out->f28 = exdb_getFloat(x, D_006D7400, 40.0f);
    out->f2C = exdb_getFloat(x, D_006D7418, 0.5f);
    out->f30 = exdb_getFloat(x, D_006D7430, 60.0f);
    out->f34 = exdb_getFloat(x, D_006D7448, 100.0f);
    out->f38 = exdb_getFloat(x, D_006D7458, 2.0f);
    out->f3C = exdb_getFloat(x, D_006D7468, 60.0f);
    out->f40 = exdb_getFloat(x, D_006D7480, 3.0f);
    out->f44 = exdb_getFloat(x, D_006D7498, 30.0f);
    out->f48 = exdb_getFloat(x, D_006D74A8, 2.0f);
    out->f4C = exdb_getFloat(x, D_006D74B8, 20.0f);
}
