#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name n0, n20, n40;
    f32 f60, f64, f68, f6C, f70, f74, f78, f7C;
#ifndef VERSION_SCPS_15096
    f32 f80; /* "ttx_margin_adj": the Japanese version lacks it, and the fields after it are 4 bytes lower there */
#endif
    f32 f84, f88, f8C, f90, f94, f98, f9C;
    f32 fA0, fA4;
    s32 iA8, iAC;
};

extern "C" {
extern char D_006D91E8[];
extern char D_006D91F0[];
extern char D_006D91F8[];
extern char D_006D9200[];
extern char D_006D9210[];
extern char D_006D9218[];
extern char D_006D9228[];
extern char D_006D9238[];
extern char D_006D9250[];
extern char D_006D9268[];
extern char D_006D9278[];
extern char D_006D9280[];
extern char D_006D9288[];
extern char D_006D9298[];
extern char D_006D92A8[];
extern char D_006D92B8[];
extern char D_006D92C8[];
extern char D_006D92D0[];
extern char D_006D92D8[];
extern char D_006D92E8[];
extern char D_006D92F8[];
extern char D_006D9308[];
extern char D_006D9318[];
extern char D_006D9328[];
extern char D_006D9338[];
extern char D_006D9348[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills one text style: its name, two more names, sizes, scales, margins and offsets of the letters, and two whole
 * numbers for fading in. */
extern "C" void Exdbfont_desc_readRow(void *self, Out *out, void *x)
{
    out->n0 = exdb_getName(x, D_006D91F0, Octaword_fromText(D_006D91E8));
    out->n20 = exdb_getName(x, D_006D9200, Octaword_fromText(D_006D91F8));
    out->n40 = exdb_getName(x, D_006D9218, Octaword_fromText(D_006D9210));
    out->f60 = exdb_getFloat(x, D_006D9228, 0.0f);
    out->f64 = exdb_getFloat(x, D_006D9238, 1.0f);
    out->f68 = exdb_getFloat(x, D_006D9250, 0.0f);
    out->f6C = exdb_getFloat(x, D_006D9268, 8.0f);
    out->f70 = exdb_getFloat(x, D_006D9278, 32.0f);
    out->f74 = exdb_getFloat(x, D_006D9280, 0.7f);
    out->f78 = exdb_getFloat(x, D_006D9288, 1.0f);
    out->f7C = exdb_getFloat(x, D_006D9298, 5.0f);
#ifndef VERSION_SCPS_15096
    out->f80 = exdb_getFloat(x, D_006D92A8, 0.0f);
#endif
    out->f84 = exdb_getFloat(x, D_006D92B8, 0.0f);
    out->f88 = exdb_getFloat(x, D_006D92C8, 32.0f);
    out->f8C = exdb_getFloat(x, D_006D92D0, 0.7f);
    out->f90 = exdb_getFloat(x, D_006D92D8, 0.9f);
    out->f94 = exdb_getFloat(x, D_006D92E8, 0.0f);
    out->f98 = exdb_getFloat(x, D_006D92F8, 1.0f);
    out->f9C = exdb_getFloat(x, D_006D9308, 0.9f);
    out->fA0 = exdb_getFloat(x, D_006D9318, 0.0f);
    out->fA4 = exdb_getFloat(x, D_006D9328, 1.0f);
    out->iA8 = exdb_getInt(x, D_006D9338, 0);
    out->iAC = exdb_getInt(x, D_006D9348, 16);
}
