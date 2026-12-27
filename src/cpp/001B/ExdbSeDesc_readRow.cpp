#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name a;
    Name b;
    Name c;
    f32 f60;
    f32 f64;
    s32 i68;
    s32 i6C;
    s32 i70;
    s32 i74;
};

extern "C" {
extern char D_006D6538[];
extern char D_006D6540[];
extern char D_006D6548[];
extern char D_006D6550[];
extern char D_006D6558[];
extern char D_006D6560[];
extern char D_006D6568[];
extern char D_006D6578[];
extern char D_006D6588[];
extern char D_006D6598[];
extern char D_006D65A0[];
extern char D_006D65B0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills one sound effect: name, loop, reverb, nearest and farthest distance, volume curve, bank, priority and req,
 * with defaults for empty cells. */
extern "C" void ExdbSeDesc_readRow(void *self, Param *out, void *x)
{
    out->a = exdb_getName(x, D_006D6540, Octaword_fromText(D_006D6538));
    out->b = exdb_getName(x, D_006D6550, Octaword_fromText(D_006D6548));
    out->c = exdb_getName(x, D_006D6560, Octaword_fromText(D_006D6558));
    out->f60 = exdb_getFloat(x, D_006D6568, 500.0f);
    out->f64 = exdb_getFloat(x, D_006D6578, 20.0f);
    out->i68 = exdb_getInt(x, D_006D6588, 0);
    out->i6C = exdb_getInt(x, D_006D6598, 0);
    out->i70 = exdb_getInt(x, D_006D65A0, 10);
    out->i74 = exdb_getInt(x, D_006D65B0, 0);
}
