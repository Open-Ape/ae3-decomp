#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58;
    s32 i5C;
    s32 i60;
};

extern "C" {
extern char D_006D7518[];
extern char D_006D7520[];
extern char D_006D7528[];
extern char D_006D7540[];
extern char D_006D7550[];
extern char D_006D7568[];
extern char D_006D7580[];
extern char D_006D7590[];
extern char D_006D75A0[];
extern char D_006D75B0[];
extern char D_006D75C0[];
extern char D_006D75D0[];
extern char D_006D75E0[];
extern char D_006D75E8[];
extern char D_006D75F8[];
extern char D_006D7610[];
extern char D_006D7620[];
extern char D_006D7630[];
extern char D_006D7640[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(u8 *, const char *, s32);
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 15 decimal and 2 whole
 * numbers, such as hpMax, JumpMoveSpeed and emZakoMax. */
extern "C" void Exdbb_RedParam_readRow(void *self, Out *out, u8 *x)
{
    out->name = exdb_getName(x, D_006D7520, Octaword_fromText(D_006D7518));
    out->f20 = exdb_getFloat(x, D_006D7528, 80.0f);
    out->f24 = exdb_getFloat(x, D_006D7540, 50.0f);
    out->f28 = exdb_getFloat(x, D_006D7550, 30.0f);
    out->f2C = exdb_getFloat(x, D_006D7568, 45.0f);
    out->f30 = exdb_getFloat(x, D_006D7580, 2.0f);
    out->f34 = exdb_getFloat(x, D_006D7590, 0.0f);
    out->f38 = exdb_getFloat(x, D_006D75A0, 2.0f);
    out->f3C = exdb_getFloat(x, D_006D75B0, 0.3f);
    out->f40 = exdb_getFloat(x, D_006D75C0, 40.0f);
    out->f44 = exdb_getFloat(x, D_006D75D0, 0.0f);
    out->f48 = exdb_getFloat(x, D_006D75E0, 150.0f);
    out->f4C = exdb_getFloat(x, D_006D75E8, 0.0f);
    out->f50 = exdb_getFloat(x, D_006D75F8, 30.0f);
    out->f54 = exdb_getFloat(x, D_006D7610, 3.0f);
    out->f58 = exdb_getFloat(x, D_006D7620, 1.5f);
    out->i5C = exdb_getInt(x, D_006D7630, 0);
    out->i60 = exdb_getInt(x, D_006D7640, 0);
}
