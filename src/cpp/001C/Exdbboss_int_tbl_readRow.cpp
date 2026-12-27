#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    s32 values[10];
};

extern "C" {
extern char D_006D8070[];
extern char D_006D8078[];
extern char D_006D8080[];
extern char D_006D8088[];
extern char D_006D8090[];
extern char D_006D8098[];
extern char D_006D80A0[];
extern char D_006D80A8[];
extern char D_006D80B0[];
extern char D_006D80B8[];
extern char D_006D80C0[];
extern char D_006D80C8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
s32 exdb_getInt(u8 *, const char *, s32);
}

/* Fills one row: its name and ten whole numbers, 0 if a cell is empty; in the table of attacks these are the weights
 * of the draw. */
extern "C" void Exdbboss_int_tbl_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D8078, Octaword_fromText(D_006D8070));
    out->values[0] = exdb_getInt(x, D_006D8080, 0);
    out->values[1] = exdb_getInt(x, D_006D8088, 0);
    out->values[2] = exdb_getInt(x, D_006D8090, 0);
    out->values[3] = exdb_getInt(x, D_006D8098, 0);
    out->values[4] = exdb_getInt(x, D_006D80A0, 0);
    out->values[5] = exdb_getInt(x, D_006D80A8, 0);
    out->values[6] = exdb_getInt(x, D_006D80B0, 0);
    out->values[7] = exdb_getInt(x, D_006D80B8, 0);
    out->values[8] = exdb_getInt(x, D_006D80C0, 0);
    out->values[9] = exdb_getInt(x, D_006D80C8, 0);
}
