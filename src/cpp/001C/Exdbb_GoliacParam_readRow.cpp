#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
};

extern "C" {
extern char D_006D72B0[];
extern char D_006D72B8[];
extern char D_006D72C0[];
extern char D_006D72D0[];
extern char D_006D72E0[];
extern char D_006D72F0[];
extern char D_006D7300[];
extern char D_006D7310[];
extern char D_006D7320[];
extern char D_006D7330[];
extern char D_006D7340[];
extern char D_006D7350[];
extern char D_006D7360[];
extern char D_006D7370[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 12 decimal numbers, such
 * as cannoninterval, findRadius1 and weakOpenTime. */
extern "C" void Exdbb_GoliacParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D72B8, Octaword_fromText(D_006D72B0));
    out->f20 = exdb_getFloat(x, D_006D72C0, 6.0f);
    out->f24 = exdb_getFloat(x, D_006D72D0, 0.05f);
    out->f28 = exdb_getFloat(x, D_006D72E0, 10.0f);
    out->f2C = exdb_getFloat(x, D_006D72F0, 4.0f);
    out->f30 = exdb_getFloat(x, D_006D7300, 20.0f);
    out->f34 = exdb_getFloat(x, D_006D7310, 1.0f);
    out->f38 = exdb_getFloat(x, D_006D7320, 8.0f);
    out->f3C = exdb_getFloat(x, D_006D7330, 0.2f);
    out->f40 = exdb_getFloat(x, D_006D7340, 0.01f);
    out->f44 = exdb_getFloat(x, D_006D7350, 4.0f);
    out->f48 = exdb_getFloat(x, D_006D7360, 5.0f);
    out->f4C = exdb_getFloat(x, D_006D7370, 4.0f);
}
