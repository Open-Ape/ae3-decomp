#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[25]; };

extern "C" {
extern char D_006D8978[];
extern char D_006D8980[];
extern char D_006D8988[];
extern char D_006D89A0[];
extern char D_006D89B0[];
extern char D_006D89C0[];
extern char D_006D89D0[];
extern char D_006D89E0[];
extern char D_006D89F8[];
extern char D_006D8A10[];
extern char D_006D8A28[];
extern char D_006D8A40[];
extern char D_006D8A58[];
extern char D_006D8A70[];
extern char D_006D8A88[];
extern char D_006D8AA0[];
extern char D_006D8AB0[];
extern char D_006D8AC8[];
extern char D_006D8AD8[];
extern char D_006D8AE0[];
extern char D_006D8AF8[];
extern char D_006D8B10[];
extern char D_006D8B20[];
extern char D_006D8B30[];
extern char D_006D8B48[];
extern char D_006D8B60[];
extern char D_006D8B70[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills one elephant profile: its name and 25 decimal numbers for anger, camera, gun pod, life, suction and trampling,
 * 0 if a cell is empty. */
extern "C" void ExdbElephantProfile_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006D8980, Octaword_fromText(D_006D8978));
    out->f[0] = exdb_getFloat(x, D_006D8988, 0.0f);
    out->f[1] = exdb_getFloat(x, D_006D89A0, 0.0f);
    out->f[2] = exdb_getFloat(x, D_006D89B0, 0.0f);
    out->f[3] = exdb_getFloat(x, D_006D89C0, 0.0f);
    out->f[4] = exdb_getFloat(x, D_006D89D0, 0.0f);
    out->f[5] = exdb_getFloat(x, D_006D89E0, 0.0f);
    out->f[6] = exdb_getFloat(x, D_006D89F8, 0.0f);
    out->f[7] = exdb_getFloat(x, D_006D8A10, 0.0f);
    out->f[8] = exdb_getFloat(x, D_006D8A28, 0.0f);
    out->f[9] = exdb_getFloat(x, D_006D8A40, 0.0f);
    out->f[10] = exdb_getFloat(x, D_006D8A58, 0.0f);
    out->f[11] = exdb_getFloat(x, D_006D8A70, 0.0f);
    out->f[12] = exdb_getFloat(x, D_006D8A88, 0.0f);
    out->f[13] = exdb_getFloat(x, D_006D8AA0, 0.0f);
    out->f[14] = exdb_getFloat(x, D_006D8AB0, 0.0f);
    out->f[15] = exdb_getFloat(x, D_006D8AC8, 0.0f);
    out->f[16] = exdb_getFloat(x, D_006D8AD8, 0.0f);
    out->f[17] = exdb_getFloat(x, D_006D8AE0, 0.0f);
    out->f[18] = exdb_getFloat(x, D_006D8AF8, 0.0f);
    out->f[19] = exdb_getFloat(x, D_006D8B10, 0.0f);
    out->f[20] = exdb_getFloat(x, D_006D8B20, 0.0f);
    out->f[21] = exdb_getFloat(x, D_006D8B30, 0.0f);
    out->f[22] = exdb_getFloat(x, D_006D8B48, 0.0f);
    out->f[23] = exdb_getFloat(x, D_006D8B60, 0.0f);
    out->f[24] = exdb_getFloat(x, D_006D8B70, 0.0f);
}
