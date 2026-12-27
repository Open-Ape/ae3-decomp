#include "common.h"

struct Name { u128 a, b; };
struct Out {
    Name name;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 isRot;
    s32 isTrans;
};

extern "C" {
extern char D_006D65E0[];
extern char D_006D65E8[];
extern char D_006D65F0[];
extern char D_006D6600[];
extern char D_006D6608[];
extern char D_006D6610[];
extern char D_006D6618[];
extern char D_006D6620[];
extern char D_006D6628[];
extern char D_006D6630[];
extern char D_006D6638[];
extern char D_006D6640[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills the settings of one floating platform: altitude, spring values d, fm, g, k and m, distances of the edges, and
 * whether it turns and shifts. */
extern "C" void ExdbTrapFloat_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006D65E8, Octaword_fromText(D_006D65E0));
    out->f20 = exdb_getFloat(x, D_006D65F0, 0.0f);
    out->f24 = exdb_getFloat(x, D_006D6600, 1.0f);
    out->f28 = exdb_getFloat(x, D_006D6608, 1.0f);
    out->f2C = exdb_getFloat(x, D_006D6610, 9.8f);
    out->f30 = exdb_getFloat(x, D_006D6618, 1.0f);
    out->f34 = exdb_getFloat(x, D_006D6620, 1.0f);
    out->f38 = exdb_getFloat(x, D_006D6628, 1.0f);
    out->f3C = exdb_getFloat(x, D_006D6630, 1.0f);
    out->isRot = exdb_getInt(x, D_006D6638, 1);
    out->isTrans = exdb_getInt(x, D_006D6640, 0);
}
