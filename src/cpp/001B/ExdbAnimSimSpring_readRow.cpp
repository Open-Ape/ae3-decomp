#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name name;
    f32 gravity;
    f32 length;
    f32 limit;
    f32 randVel;
    f32 reduceRetio;
    f32 reviseRatio;
};

extern "C" {
extern char D_006D6BF8[];
extern char D_006D6C00[];
extern char D_006D6C08[];
extern char D_006D6C10[];
extern char D_006D6C18[];
extern char D_006D6C20[];
extern char D_006D6C28[];
extern char D_006D6C38[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one swinging part: gravity, length, limit, random speed, reduction and correction factor, with
 * defaults for empty cells. */
extern "C" void ExdbAnimSimSpring_readRow(void *self, Param *out, void *x)
{
    out->name = exdb_getName(x, D_006D6C00, Octaword_fromText(D_006D6BF8));
    out->gravity = exdb_getFloat(x, D_006D6C08, 98.0f);
    out->length = exdb_getFloat(x, D_006D6C10, 1.0f);
    out->limit = exdb_getFloat(x, D_006D6C18, 0.5f);
    out->randVel = exdb_getFloat(x, D_006D6C20, 0.0f);
    out->reduceRetio = exdb_getFloat(x, D_006D6C28, 0.8f);
    out->reviseRatio = exdb_getFloat(x, D_006D6C38, 0.5f);
}
