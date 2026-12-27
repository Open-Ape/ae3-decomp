#include "common.h"

struct Name { u128 a, b; };
struct Params {
    Name n[20];
    f32 f;
};

extern "C" {
extern char D_006D98F8[];
extern char D_006D9900[];
extern char D_006D9908[];
extern char D_006D9910[];
extern char D_006D9920[];
extern char D_006D9930[];
extern char D_006D9940[];
extern char D_006D9950[];
extern char D_006D9960[];
extern char D_006D9970[];
extern char D_006D9980[];
extern char D_006D9990[];
extern char D_006D99A0[];
extern char D_006D99B0[];
extern char D_006D99C0[];
extern char D_006D99D0[];
extern char D_006D99E0[];
extern char D_006D99F0[];
extern char D_006D9A00[];
extern char D_006D9A10[];
extern char D_006D9A20[];
extern char D_006D9A30[];
extern char D_006D9A40[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 d) throw();
}

/* Fills one motion set of a monkey: names of the animations for walking, running, turning, damage and swimming, two
 * jump settings and the shadow radius. */
extern "C" void ExdbMonkeyMotionConfig_readRow(void *self, Params *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006D9908, Octaword_fromText(D_006D98F8));
    out->n[1] = exdb_getName(x, D_006D9910, Octaword_fromText(D_006D9900));
    out->n[2] = exdb_getName(x, D_006D9920, Octaword_fromText(D_006D9900));
    out->n[3] = exdb_getName(x, D_006D9930, Octaword_fromText(D_006D9900));
    out->n[4] = exdb_getName(x, D_006D9940, Octaword_fromText(D_006D9900));
    out->n[5] = exdb_getName(x, D_006D9950, Octaword_fromText(D_006D9900));
    out->n[6] = exdb_getName(x, D_006D9960, Octaword_fromText(D_006D9900));
    out->n[7] = exdb_getName(x, D_006D9970, Octaword_fromText(D_006D9900));
    out->n[8] = exdb_getName(x, D_006D9980, Octaword_fromText(D_006D9900));
    out->n[9] = exdb_getName(x, D_006D9990, Octaword_fromText(D_006D9900));
    out->n[10] = exdb_getName(x, D_006D99A0, Octaword_fromText(D_006D9900));
    out->n[11] = exdb_getName(x, D_006D99B0, Octaword_fromText(D_006D9900));
    out->n[12] = exdb_getName(x, D_006D99C0, Octaword_fromText(D_006D9900));
    out->n[13] = exdb_getName(x, D_006D99D0, Octaword_fromText(D_006D9900));
    out->n[14] = exdb_getName(x, D_006D99E0, Octaword_fromText(D_006D9900));
    out->n[15] = exdb_getName(x, D_006D99F0, Octaword_fromText(D_006D9900));
    out->n[16] = exdb_getName(x, D_006D9A00, Octaword_fromText(D_006D9900));
    out->n[17] = exdb_getName(x, D_006D9A10, Octaword_fromText(D_006D9900));
    out->n[18] = exdb_getName(x, D_006D9A20, Octaword_fromText(D_006D9900));
    out->n[19] = exdb_getName(x, D_006D9A30, Octaword_fromText(D_006D9900));
    out->f = exdb_getFloat(x, D_006D9A40, 10.0f);
}
